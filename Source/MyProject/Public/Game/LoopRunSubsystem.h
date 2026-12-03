// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "LoopRunSubsystem.generated.h"

class UAnomalyDefinition;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnScoreChanged, int32, NewScore);

/**
 * State for one run (main menu -> escape or quit). Lives in the GameInstance, so it
 * survives the level reload between loops. In memory only, never saved.
 *
 * Score = loops cleared in a row. The win threshold is owned by ALoopGameMode::ScoreToWin
 * (editable in BP_LoopGameMode; subsystems have no editable defaults) and copied here
 * so existing UI can keep calling GetScoreToWin.
 */
UCLASS()
class MYPROJECT_API ULoopRunSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "Loop")
	FOnScoreChanged OnScoreChanged;

	UFUNCTION(BlueprintPure, Category = "Loop")
	int32 GetScore() const { return Score; }

	/** Mirrors ALoopGameMode::ScoreToWin (set by the game mode each loop) for UI such as WBP_Score. */
	UFUNCTION(BlueprintPure, Category = "Loop")
	int32 GetScoreToWin() const { return ScoreToWin; }

	void SetScoreToWin(int32 InScoreToWin) { ScoreToWin = FMath::Max(1, InScoreToWin); }

	UFUNCTION(BlueprintCallable, Category = "Loop")
	void IncrementScore();

	/** Score back to 0 (wrong answer). Keeps the anomaly history. */
	UFUNCTION(BlueprintCallable, Category = "Loop")
	void ResetScore();

	/** Everything back to a fresh run. Called when a run starts or ends. */
	UFUNCTION(BlueprintCallable, Category = "Loop")
	void ResetRun();

	/** The real anomaly shown last loop (null if last loop was clean), used to avoid repeats. */
	UFUNCTION(BlueprintPure, Category = "Loop")
	UAnomalyDefinition* GetLastAnomaly() const { return LastAnomaly; }

	void SetLastAnomaly(UAnomalyDefinition* Definition) { LastAnomaly = Definition; }

private:
	int32 Score = 0;
	int32 ScoreToWin = 10;

	UPROPERTY()
	TObjectPtr<UAnomalyDefinition> LastAnomaly;
};
