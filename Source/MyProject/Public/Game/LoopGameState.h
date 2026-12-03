// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "LoopGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMachineFuelChanged, bool, bFuelled);

/**
 * State of the current loop only. Destroyed and rebuilt by the level reload between
 * loops, so every loop starts unfuelled and unanswered without any reset code.
 */
UCLASS()
class MYPROJECT_API ALoopGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "Loop")
	FOnMachineFuelChanged OnMachineFuelChanged;

	UFUNCTION(BlueprintPure, Category = "Loop")
	bool IsMachineFuelled() const { return bMachineFuelled; }

	/** Called by AFuelPump when the hold-to-fuel completes. */
	UFUNCTION(BlueprintCallable, Category = "Loop")
	void SetMachineFuelled(bool bFuelled);

	/** True once an answer was accepted this loop; further presses are ignored. */
	UFUNCTION(BlueprintPure, Category = "Loop")
	bool IsRoundResolved() const { return bRoundResolved; }

	void MarkRoundResolved() { bRoundResolved = true; }

private:
	bool bMachineFuelled = false;
	bool bRoundResolved = false;
};
