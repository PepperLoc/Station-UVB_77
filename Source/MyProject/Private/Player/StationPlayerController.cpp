// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/StationPlayerController.h"
#include "Interaction/InteractorComponent.h"
#include "Interaction/InteractableComponent.h"
#include "UI/StationHUDWidget.h"
#include "Game/LoopRunSubsystem.h"
#include "Game/LoopGameMode.h"
#include "MyProject.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "Engine/LocalPlayer.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Camera/PlayerCameraManager.h"
#include "TimerManager.h"

AStationPlayerController::AStationPlayerController()
{
	Interactor = CreateDefaultSubobject<UInteractorComponent>(TEXT("Interactor"));
	HUDWidgetClass = UStationHUDWidget::StaticClass();
	InteractKeys = { EKeys::E, EKeys::Gamepad_FaceButton_Left };
}

void AStationPlayerController::EnsureInputObjects()
{
	if (!InteractAction)
	{
		UInputAction* Action = NewObject<UInputAction>(this, TEXT("IA_Interact_Runtime"));
		Action->ValueType = EInputActionValueType::Boolean;
		InteractAction = Action;
	}

	if (!InteractMappingContext)
	{
		InteractMappingContext = NewObject<UInputMappingContext>(this, TEXT("IMC_Interact_Runtime"));
		for (const FKey& Key : InteractKeys)
		{
			if (Key.IsValid())
			{
				InteractMappingContext->MapKey(InteractAction, Key);
			}
		}
	}
}

void AStationPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	EnsureInputObjects();

	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent);
	if (!EIC)
	{
		UE_LOG(LogStation, Error, TEXT("StationPlayerController: InputComponent is not an EnhancedInputComponent; E will not work. Check DefaultInputComponentClass in DefaultInput.ini."));
		return;
	}

	EIC->BindAction(InteractAction, ETriggerEvent::Started, this, &AStationPlayerController::OnInteractStarted);
	EIC->BindAction(InteractAction, ETriggerEvent::Completed, this, &AStationPlayerController::OnInteractStopped);
	EIC->BindAction(InteractAction, ETriggerEvent::Canceled, this, &AStationPlayerController::OnInteractStopped);
}

void AStationPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController())
	{
		return;
	}

	EnsureInputObjects();
	AddInteractMappingContext();
	CreateHUD();

	Interactor->OnFocusChanged.AddDynamic(this, &AStationPlayerController::HandleFocusChanged);
	Interactor->OnHoldProgress.AddDynamic(this, &AStationPlayerController::HandleHoldProgress);

	if (UGameInstance* GI = GetGameInstance())
	{
		if (ULoopRunSubsystem* Run = GI->GetSubsystem<ULoopRunSubsystem>())
		{
			Run->OnScoreChanged.AddDynamic(this, &AStationPlayerController::HandleScoreChanged);
			HandleScoreChanged(Run->GetScore());
		}
	}
}

void AStationPlayerController::AddInteractMappingContext()
{
	ULocalPlayer* LP = GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* Subsystem = LP ? LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>() : nullptr;
	if (!Subsystem)
	{
		UE_LOG(LogStation, Error, TEXT("StationPlayerController: no EnhancedInputLocalPlayerSubsystem; E will not work."));
		return;
	}
	Subsystem->AddMappingContext(InteractMappingContext, InteractMappingPriority);
}

void AStationPlayerController::CreateHUD()
{
	if (HUDWidget || !HUDWidgetClass)
	{
		return;
	}
	HUDWidget = CreateWidget<UStationHUDWidget>(this, HUDWidgetClass);
	if (HUDWidget)
	{
		HUDWidget->AddToViewport(/*ZOrder*/ 0);
	}
}

void AStationPlayerController::OnInteractStarted()
{
	if (!bInResultState)
	{
		Interactor->BeginInteract();
	}
}

void AStationPlayerController::OnInteractStopped()
{
	Interactor->EndInteract();
}

void AStationPlayerController::HandleFocusChanged(UInteractableComponent* Focused)
{
	if (HUDWidget)
	{
		HUDWidget->SetPrompt(Focused ? Focused->PromptText : FText::GetEmpty());
	}
}

void AStationPlayerController::HandleHoldProgress(UInteractableComponent* Target, float Progress)
{
	if (HUDWidget)
	{
		HUDWidget->SetHoldProgress(Target ? Progress : 0.f);
	}
}

void AStationPlayerController::HandleScoreChanged(int32 NewScore)
{
	int32 ToWin = 0;
	if (const ALoopGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<ALoopGameMode>() : nullptr)
	{
		ToWin = GM->ScoreToWin;
	}
	SetLoopProgress(NewScore, ToWin);
}

void AStationPlayerController::SetLoopProgress(int32 Score, int32 ScoreToWin)
{
	if (HUDWidget)
	{
		HUDWidget->SetLoopProgress(Score, ScoreToWin);
	}
}

void AStationPlayerController::ShowMessage(const FText& Message, float Duration)
{
	GetWorldTimerManager().ClearTimer(MessageTimer);
	if (HUDWidget)
	{
		HUDWidget->SetMessage(Message);
	}
	if (Duration > 0.f)
	{
		GetWorldTimerManager().SetTimer(MessageTimer, this, &AStationPlayerController::ClearMessage, Duration, false);
	}
}

void AStationPlayerController::ClearMessage()
{
	GetWorldTimerManager().ClearTimer(MessageTimer);
	if (HUDWidget)
	{
		HUDWidget->SetMessage(FText::GetEmpty());
	}
}

void AStationPlayerController::EnterResultState(const FText& ResultText)
{
	bInResultState = true;
	Interactor->SetInteractionEnabled(false);
	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	ShowMessage(ResultText, 0.f);
}

void AStationPlayerController::FadeToBlack(float Seconds)
{
	if (PlayerCameraManager)
	{
		PlayerCameraManager->StartCameraFade(0.f, 1.f, Seconds, FLinearColor::Black, /*bShouldFadeAudio*/ true, /*bHoldWhenFinished*/ true);
	}
}
