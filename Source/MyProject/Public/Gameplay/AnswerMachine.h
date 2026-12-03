// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Game/LoopTypes.h"
#include "AnswerMachine.generated.h"

class UStaticMeshComponent;
class UInteractableComponent;
class USoundBase;

/**
 * The machine with the ANOMALY and NO ANOMALY buttons (replaces BP_TimeMachine /
 * BP_MachineTypeShit). Each button is a mesh with an interactable sphere on it; the
 * player presses whichever is under the crosshair. The game mode decides the result.
 */
UCLASS(Blueprintable)
class MYPROJECT_API AAnswerMachine : public AActor
{
	GENERATED_BODY()

public:
	AAnswerMachine();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Answer Machine")
	TObjectPtr<UStaticMeshComponent> Body;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Answer Machine")
	TObjectPtr<UStaticMeshComponent> AnomalyButtonMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Answer Machine")
	TObjectPtr<UInteractableComponent> AnomalyButton;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Answer Machine")
	TObjectPtr<UStaticMeshComponent> NoAnomalyButtonMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Answer Machine")
	TObjectPtr<UInteractableComponent> NoAnomalyButton;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Answer Machine")
	FText AnomalyPrompt = NSLOCTEXT("Station", "AnomalyPrompt", "E: ANOMALY");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Answer Machine")
	FText NoAnomalyPrompt = NSLOCTEXT("Station", "NoAnomalyPrompt", "E: NO ANOMALY");

	/** Optional click when a button is pressed (accepted or refused). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Answer Machine")
	TObjectPtr<USoundBase> PressSound;

protected:
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;

	/** Blueprint hook: bAccepted is false when the press was refused (no fuel). */
	UFUNCTION(BlueprintImplementableEvent, Category = "Answer Machine")
	void OnButtonPressed(ERoundAnswer Answer, bool bAccepted);

private:
	UFUNCTION()
	void HandleAnomalyPressed(AActor* Interactor);

	UFUNCTION()
	void HandleNoAnomalyPressed(AActor* Interactor);

	void Submit(ERoundAnswer Answer, AActor* Interactor, UInteractableComponent* Button);
};
