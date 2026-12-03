// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FuelPump.generated.h"

class UStaticMeshComponent;
class UInteractableComponent;
class USoundBase;

/**
 * The fuel pump. Hold E on the nozzle for FillSeconds to fuel the machine for this loop.
 * The HUD shows the hold bar; letting go or looking away cancels.
 *
 * Use it directly (assign Body mesh) or reparent BP_FuelPump to it.
 */
UCLASS(Blueprintable)
class MYPROJECT_API AFuelPump : public AActor
{
	GENERATED_BODY()

public:
	AFuelPump();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Fuel Pump")
	TObjectPtr<UStaticMeshComponent> Body;

	/** Place this over the nozzle or handle the player should look at. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Fuel Pump")
	TObjectPtr<UInteractableComponent> Nozzle;

	/** Seconds of holding E to fill. The old demo filled 0.02 every 0.05 s, which is 2.5 s. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fuel Pump", meta = (ClampMin = "0.0", Units = "s"))
	float FillSeconds = 2.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fuel Pump")
	FText FillPrompt = NSLOCTEXT("Station", "FillPrompt", "Hold E to fuel the machine");

	/** Optional sound when the fill completes. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fuel Pump")
	TObjectPtr<USoundBase> FilledSound;

protected:
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;

	/** Blueprint hook for effects after fuelling. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Fuel Pump")
	void OnFuelled();

private:
	UFUNCTION()
	void HandleNozzleUsed(AActor* Interactor);
};
