// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractorComponent.generated.h"

class UInteractableComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractFocusChanged, UInteractableComponent*, Focused);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnInteractHoldProgress, UInteractableComponent*, Target, float, Progress);

/**
 * Lives on the player controller. Every frame it traces from the camera along the
 * "Interaction" channel and focuses the UInteractableComponent under the crosshair.
 * BeginInteract / EndInteract are driven by the E key (see AStationPlayerController).
 *
 * A hit only counts if nothing on the Visibility channel sits between the camera and
 * the interactable, so you cannot use a button through a wall.
 */
UCLASS(ClassGroup = (Interaction), meta = (BlueprintSpawnableComponent))
class MYPROJECT_API UInteractorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInteractorComponent();

	/** How far from the camera the player can reach, in cm. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction", meta = (ClampMin = "10.0", Units = "cm"))
	float TraceDistance = 300.f;

	/** Fired when the crosshair moves onto or off an interactable. Null = nothing focused. */
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteractFocusChanged OnFocusChanged;

	/** Fired while holding E on a hold interaction (0..1), and with 0 when the hold stops. */
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteractHoldProgress OnHoldProgress;

	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void BeginInteract();

	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void EndInteract();

	/** Turn interaction off (e.g. while the round result is shown). Clears focus and any hold. */
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void SetInteractionEnabled(bool bEnabled);

	UFUNCTION(BlueprintPure, Category = "Interaction")
	UInteractableComponent* GetFocused() const { return CurrentFocus.Get(); }

protected:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	TWeakObjectPtr<UInteractableComponent> CurrentFocus;
	TWeakObjectPtr<UInteractableComponent> HoldTarget;
	float HoldElapsed = 0.f;
	bool bEnabled = true;

	APlayerController* GetOwningPlayerController() const;
	/** The actor passed to OnInteract: the possessed pawn, else the controller. */
	AActor* GetInteractorActor() const;
	UInteractableComponent* TraceForInteractable() const;
	void SetFocus(UInteractableComponent* NewFocus);
	void CancelHold();
	void Fire(UInteractableComponent* Target);
};
