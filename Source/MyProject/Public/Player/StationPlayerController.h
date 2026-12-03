// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "StationPlayerController.generated.h"

class UInteractorComponent;
class UInteractableComponent;
class UStationHUDWidget;
class UInputAction;
class UInputMappingContext;

/**
 * Player controller for the gas station level. Owns everything the player does besides
 * moving and looking:
 *   - the E key: creates its own Interact input action and mapping in code, so it works
 *     even if no Input Mapping Context asset maps Interact;
 *   - UInteractorComponent: look-at interaction with the pump and the answer buttons;
 *   - the HUD: crosshair, prompt, fuel hold bar, result text, loop counter.
 *
 * BP_FirstPersonPlayerController should be reparented to this class; its existing
 * graph (pause menu, mapping contexts) keeps working.
 */
UCLASS()
class MYPROJECT_API AStationPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AStationPlayerController();

	/** Optional. Leave empty to have one created in code; set it to IA_Interact to share that asset. */
	UPROPERTY(EditDefaultsOnly, Category = "Station|Input")
	TObjectPtr<UInputAction> InteractAction;

	/** Keys mapped to Interact by the controller's own mapping context. */
	UPROPERTY(EditDefaultsOnly, Category = "Station|Input")
	TArray<FKey> InteractKeys;

	/** Priority of the controller's mapping context. Higher wins over IMC_Default for the same key. */
	UPROPERTY(EditDefaultsOnly, Category = "Station|Input")
	int32 InteractMappingPriority = 10;

	/** HUD class. The C++ class builds its own layout; a WBP child with matching widget names can restyle it. */
	UPROPERTY(EditDefaultsOnly, Category = "Station|UI")
	TSubclassOf<UStationHUDWidget> HUDWidgetClass;

	UFUNCTION(BlueprintPure, Category = "Station")
	UInteractorComponent* GetInteractor() const { return Interactor; }

	UFUNCTION(BlueprintPure, Category = "Station|UI")
	UStationHUDWidget* GetHUDWidget() const { return HUDWidget; }

	/** Centre-screen message. Duration <= 0 keeps it until cleared. */
	UFUNCTION(BlueprintCallable, Category = "Station|UI")
	void ShowMessage(const FText& Message, float Duration);

	UFUNCTION(BlueprintCallable, Category = "Station|UI")
	void ClearMessage();

	UFUNCTION(BlueprintCallable, Category = "Station|UI")
	void SetLoopProgress(int32 Score, int32 ScoreToWin);

	/** Round over: freeze movement, look and interaction, show the result. */
	UFUNCTION(BlueprintCallable, Category = "Station")
	void EnterResultState(const FText& ResultText);

	UFUNCTION(BlueprintCallable, Category = "Station")
	void FadeToBlack(float Seconds);

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:
	UPROPERTY(VisibleAnywhere, Category = "Station")
	TObjectPtr<UInteractorComponent> Interactor;

	UPROPERTY(Transient)
	TObjectPtr<UInputMappingContext> InteractMappingContext;

	UPROPERTY(Transient)
	TObjectPtr<UStationHUDWidget> HUDWidget;

	FTimerHandle MessageTimer;
	bool bInResultState = false;

	void EnsureInputObjects();
	void AddInteractMappingContext();
	void CreateHUD();

	void OnInteractStarted();
	void OnInteractStopped();

	UFUNCTION()
	void HandleFocusChanged(UInteractableComponent* Focused);

	UFUNCTION()
	void HandleHoldProgress(UInteractableComponent* Target, float Progress);

	UFUNCTION()
	void HandleScoreChanged(int32 NewScore);
};
