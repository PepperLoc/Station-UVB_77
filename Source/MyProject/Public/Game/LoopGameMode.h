// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Game/LoopTypes.h"
#include "LoopGameMode.generated.h"

class UAnomalyConfig;
class AStationPlayerController;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnRoundResolved, ERoundOutcome, Outcome, ERoundAnswer, Answer);

/**
 * Runs one loop:
 *   1. Next tick after BeginPlay, asks UAnomalyManagerSubsystem to roll this loop's anomaly
 *      (or a clean loop).
 *   2. The player fuels the machine at AFuelPump (optional, see the fuel rules) and presses
 *      ANOMALY or NO ANOMALY on AAnswerMachine, which calls SubmitAnswer.
 *   3. Correct: score + 1, show result, fade, reload (next loop). At ScoreToWin: win text,
 *      fade, back to the main menu. Wrong: score to 0, show result, fade, reload (loop 0).
 *
 * BP_LoopGameMode is the Blueprint child that the level uses; all tuning is on it.
 */
UCLASS()
class MYPROJECT_API ALoopGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ALoopGameMode();

	/** Every anomaly the game can roll, including the "no anomaly" entry. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loop")
	TObjectPtr<UAnomalyConfig> AnomalyConfig;

	/** Loops to clear in a row to escape. 1 = a single-round demo. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loop", meta = (ClampMin = "1"))
	int32 ScoreToWin = 10;

	/** Never roll the same real anomaly two loops in a row (when another is possible). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loop")
	bool bAvoidRepeatingAnomaly = true;

	/** Pressing NO ANOMALY while the machine has no fuel. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loop|Fuel")
	EUnfueledAnswerRule NoAnomalyWithoutFuel = EUnfueledAnswerRule::Block;

	/** Pressing ANOMALY while the machine has no fuel. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loop|Fuel")
	EUnfueledAnswerRule AnomalyWithoutFuel = EUnfueledAnswerRule::Allow;

	/** Level opened after a win. None = the main menu from BP_MenuGameInstance. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loop")
	FName WinLevelName = NAME_None;

	/** Seconds the result text stays before the fade starts. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loop|Presentation", meta = (ClampMin = "0.0", Units = "s"))
	float ResultHoldSeconds = 2.0f;

	/** Fade-to-black length before the next loop loads. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loop|Presentation", meta = (ClampMin = "0.0", Units = "s"))
	float FadeSeconds = 1.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loop|Presentation")
	FText CorrectText = NSLOCTEXT("Station", "Correct", "Correct. The loop continues.");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loop|Presentation")
	FText WrongText = NSLOCTEXT("Station", "Wrong", "Wrong. Back to the beginning.");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loop|Presentation")
	FText WinText = NSLOCTEXT("Station", "Win", "You made it out.");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loop|Presentation")
	FText NoFuelText = NSLOCTEXT("Station", "NoFuel", "The machine has no fuel.");

	/** For sounds and effects. Fired once per loop when an answer is accepted. */
	UPROPERTY(BlueprintAssignable, Category = "Loop")
	FOnRoundResolved OnRoundResolved;

	/**
	 * Called by AAnswerMachine. Returns false if the press was refused (no fuel under a
	 * Block rule, or the loop is already resolved); nothing is scored then.
	 */
	UFUNCTION(BlueprintCallable, Category = "Loop")
	bool SubmitAnswer(ERoundAnswer Answer, AController* AnsweringController);

	UFUNCTION(BlueprintPure, Category = "Loop")
	static bool IsAnswerCorrect(ERoundAnswer Answer, bool bAnomalyActive)
	{
		return (Answer == ERoundAnswer::Anomaly) == bAnomalyActive;
	}

protected:
	virtual void BeginPlay() override;
	virtual void PostLogin(APlayerController* NewPlayer) override;

private:
	FTimerHandle FadeTimer;
	FTimerHandle TravelTimer;
	ERoundOutcome PendingOutcome = ERoundOutcome::Correct;

	void RollThisLoop();
	void ResolveRound(ERoundOutcome Outcome, ERoundAnswer Answer);
	void StartFade();
	void TravelAfterResult();
	const FText& GetOutcomeText(ERoundOutcome Outcome) const;
	EUnfueledAnswerRule GetUnfueledRule(ERoundAnswer Answer) const;
	void ForEachStationPlayer(TFunctionRef<void(AStationPlayerController&)> Fn) const;
};
