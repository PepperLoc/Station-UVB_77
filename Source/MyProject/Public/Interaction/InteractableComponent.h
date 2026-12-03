// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/SphereComponent.h"
#include "InteractableComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractSignature, AActor*, Interactor);

/**
 * Put one of these on anything the player can use with E (a pump nozzle, a button).
 *
 * It is a small invisible sphere that blocks only the "Interaction" trace channel, so the
 * player's look-at trace hits exactly this component and nothing else. Size and place it
 * over the thing the player should look at. Two of them side by side (ANOMALY / NO ANOMALY)
 * are told apart by where the crosshair is, not by distance.
 *
 * HoldDuration > 0 makes it a hold-to-use interaction (the HUD shows a progress bar).
 */
UCLASS(ClassGroup = (Interaction), meta = (BlueprintSpawnableComponent))
class MYPROJECT_API UInteractableComponent : public USphereComponent
{
	GENERATED_BODY()

public:
	UInteractableComponent();

	/** Shown under the crosshair while the player looks at this, e.g. "Hold E to fuel the machine". */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
	FText PromptText = NSLOCTEXT("Station", "DefaultPrompt", "Press E");

	/** Seconds E must be held. 0 = fires on press. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction", meta = (ClampMin = "0.0", Units = "s"))
	float HoldDuration = 0.f;

	/** Whether the interaction is usable when the round starts. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
	bool bStartAvailable = true;

	/** Fired when the interaction completes. Interactor is the player's pawn (or controller if it has none). */
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteractSignature OnInteract;

	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void SetAvailable(bool bInAvailable);

	UFUNCTION(BlueprintPure, Category = "Interaction")
	bool IsAvailable() const { return bAvailable; }

	/** Called by UInteractorComponent. Returns true if OnInteract was broadcast. */
	bool TryInteract(AActor* Interactor);

protected:
	virtual void BeginPlay() override;

private:
	bool bAvailable = true;
};
