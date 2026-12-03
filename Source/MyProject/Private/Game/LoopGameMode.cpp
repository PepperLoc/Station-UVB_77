// Copyright Epic Games, Inc. All Rights Reserved.

#include "Game/LoopGameMode.h"
#include "Game/LoopGameState.h"
#include "Game/LoopRunSubsystem.h"
#include "Anomaly/AnomalyManagerSubsystem.h"
#include "Player/StationPlayerController.h"
#include "MenuGameInstance.h"
#include "MyProject.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"

ALoopGameMode::ALoopGameMode()
{
	GameStateClass = ALoopGameState::StaticClass();
	PlayerControllerClass = AStationPlayerController::StaticClass();
}

void ALoopGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (UGameInstance* GI = GetGameInstance())
	{
		if (ULoopRunSubsystem* Run = GI->GetSubsystem<ULoopRunSubsystem>())
		{
			Run->SetScoreToWin(ScoreToWin);
		}
	}

	// Roll one tick later, not now: actor BeginPlay order is not defined, and anomaly actors
	// register themselves with the manager in their own BeginPlay. Waiting a tick means every
	// actor loaded with the level has registered, so we only roll anomalies that can be seen.
	GetWorldTimerManager().SetTimerForNextTick(this, &ALoopGameMode::RollThisLoop);
}

void ALoopGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	if (NewPlayer && !NewPlayer->IsA<AStationPlayerController>())
	{
		const FString Msg = FString::Printf(
			TEXT("Player controller %s is not a StationPlayerController, so E/interaction and the HUD will not work. ")
			TEXT("Reparent it to StationPlayerController (Class Settings > Parent Class)."),
			*GetNameSafe(NewPlayer->GetClass()));
		UE_LOG(LogStation, Error, TEXT("%s"), *Msg);
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 30.f, FColor::Red, Msg);
		}
	}
}

void ALoopGameMode::RollThisLoop()
{
	UAnomalyManagerSubsystem* Manager = GetWorld() ? GetWorld()->GetSubsystem<UAnomalyManagerSubsystem>() : nullptr;
	UGameInstance* GI = GetGameInstance();
	ULoopRunSubsystem* Run = GI ? GI->GetSubsystem<ULoopRunSubsystem>() : nullptr;
	if (!Manager || !Run)
	{
		UE_LOG(LogStation, Error, TEXT("LoopGameMode: anomaly manager or run subsystem missing, nothing rolled."));
		return;
	}

	if (!AnomalyConfig)
	{
		UE_LOG(LogStation, Error, TEXT("LoopGameMode: AnomalyConfig is not set on %s. Every loop will be clean."), *GetNameSafe(GetClass()));
	}

	UAnomalyDefinition* Exclude = bAvoidRepeatingAnomaly ? Run->GetLastAnomaly() : nullptr;
	Manager->RollAnomaly(AnomalyConfig, Exclude);
	Run->SetLastAnomaly(Manager->IsAnomalyActive() ? Manager->GetActiveDefinition() : nullptr);

	ForEachStationPlayer([Run, this](AStationPlayerController& PC)
	{
		PC.SetLoopProgress(Run->GetScore(), ScoreToWin);
	});
}

EUnfueledAnswerRule ALoopGameMode::GetUnfueledRule(ERoundAnswer Answer) const
{
	return Answer == ERoundAnswer::NoAnomaly ? NoAnomalyWithoutFuel : AnomalyWithoutFuel;
}

bool ALoopGameMode::SubmitAnswer(ERoundAnswer Answer, AController* AnsweringController)
{
	ALoopGameState* GS = GetGameState<ALoopGameState>();
	UAnomalyManagerSubsystem* Manager = GetWorld() ? GetWorld()->GetSubsystem<UAnomalyManagerSubsystem>() : nullptr;
	if (!GS || !Manager)
	{
		UE_LOG(LogStation, Error, TEXT("LoopGameMode: SubmitAnswer without a LoopGameState or anomaly manager."));
		return false;
	}
	if (GS->IsRoundResolved())
	{
		return false;
	}

	bool bForcedWrong = false;
	if (!GS->IsMachineFuelled())
	{
		switch (GetUnfueledRule(Answer))
		{
		case EUnfueledAnswerRule::Block:
			if (AStationPlayerController* PC = Cast<AStationPlayerController>(AnsweringController))
			{
				PC->ShowMessage(NoFuelText, 2.0f);
			}
			return false;
		case EUnfueledAnswerRule::CountAsWrong:
			bForcedWrong = true;
			break;
		case EUnfueledAnswerRule::Allow:
			break;
		}
	}

	const bool bCorrect = !bForcedWrong && IsAnswerCorrect(Answer, Manager->IsAnomalyActive());

	ERoundOutcome Outcome = ERoundOutcome::Wrong;
	if (bCorrect)
	{
		UGameInstance* GI = GetGameInstance();
		ULoopRunSubsystem* Run = GI ? GI->GetSubsystem<ULoopRunSubsystem>() : nullptr;
		const int32 NewScore = Run ? Run->GetScore() + 1 : 1;
		Outcome = NewScore >= ScoreToWin ? ERoundOutcome::Won : ERoundOutcome::Correct;
	}

	UE_LOG(LogStation, Log, TEXT("Answer %s, anomaly %s, fuelled %d -> %s"),
		*UEnum::GetValueAsString(Answer),
		*GetNameSafe(Manager->GetActiveDefinition()),
		GS->IsMachineFuelled() ? 1 : 0,
		*UEnum::GetValueAsString(Outcome));

	ResolveRound(Outcome, Answer);
	return true;
}

void ALoopGameMode::ResolveRound(ERoundOutcome Outcome, ERoundAnswer Answer)
{
	ALoopGameState* GS = GetGameState<ALoopGameState>();
	UGameInstance* GI = GetGameInstance();
	ULoopRunSubsystem* Run = GI ? GI->GetSubsystem<ULoopRunSubsystem>() : nullptr;
	check(GS);

	GS->MarkRoundResolved();
	PendingOutcome = Outcome;

	if (Run)
	{
		switch (Outcome)
		{
		case ERoundOutcome::Correct: Run->IncrementScore(); break;
		case ERoundOutcome::Won:     Run->IncrementScore(); break; // shown on the HUD; reset before travel
		case ERoundOutcome::Wrong:   Run->ResetScore();     break;
		}
	}

	const FText& Text = GetOutcomeText(Outcome);
	ForEachStationPlayer([&Text](AStationPlayerController& PC)
	{
		PC.EnterResultState(Text);
	});

	OnRoundResolved.Broadcast(Outcome, Answer);

	GetWorldTimerManager().SetTimer(FadeTimer, this, &ALoopGameMode::StartFade, FMath::Max(ResultHoldSeconds, 0.01f), false);
}

void ALoopGameMode::StartFade()
{
	ForEachStationPlayer([this](AStationPlayerController& PC)
	{
		PC.FadeToBlack(FadeSeconds);
	});
	GetWorldTimerManager().SetTimer(TravelTimer, this, &ALoopGameMode::TravelAfterResult, FMath::Max(FadeSeconds, 0.01f), false);
}

void ALoopGameMode::TravelAfterResult()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	if (PendingOutcome == ERoundOutcome::Won)
	{
		if (UGameInstance* GI = GetGameInstance())
		{
			if (ULoopRunSubsystem* Run = GI->GetSubsystem<ULoopRunSubsystem>())
			{
				Run->ResetRun();
			}
		}

		if (!WinLevelName.IsNone())
		{
			UGameplayStatics::OpenLevel(World, WinLevelName);
		}
		else if (UMenuGameInstance* MenuGI = GetGameInstance<UMenuGameInstance>())
		{
			MenuGI->OpenMainMenuLevel();
		}
		else
		{
			UE_LOG(LogStation, Error, TEXT("LoopGameMode: won, but WinLevelName is None and the GameInstance is not a MenuGameInstance."));
		}
		return;
	}

	// Next loop (correct) or loop 0 (wrong): reload this level. Strip the PIE prefix so it works in the editor.
	const FName Current(*UGameplayStatics::GetCurrentLevelName(World, /*bRemovePrefixString*/ true));
	UGameplayStatics::OpenLevel(World, Current);
}

const FText& ALoopGameMode::GetOutcomeText(ERoundOutcome Outcome) const
{
	switch (Outcome)
	{
	case ERoundOutcome::Won:     return WinText;
	case ERoundOutcome::Correct: return CorrectText;
	default:                     return WrongText;
	}
}

void ALoopGameMode::ForEachStationPlayer(TFunctionRef<void(AStationPlayerController&)> Fn) const
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}
	for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
	{
		if (AStationPlayerController* PC = Cast<AStationPlayerController>(It->Get()))
		{
			Fn(*PC);
		}
	}
}
