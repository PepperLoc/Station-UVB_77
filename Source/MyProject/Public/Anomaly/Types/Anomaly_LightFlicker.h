// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Anomaly/AnomalyBase.h"
#include "Anomaly_LightFlicker.generated.h"

class ULightComponent;

/** Lights flicker, dim or go out. */
UCLASS(meta = (DisplayName = "Anomaly: Light Flicker"))
class MYPROJECT_API AAnomaly_LightFlicker : public AAnomalyBase
{
	GENERATED_BODY()

public:
	/** Any actors with light components (point, spot, rect lights, or a BP lamp). */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Anomaly")
	TArray<TSoftObjectPtr<AActor>> TargetLights;

	/** Intensity range while flickering, as a multiple of the light's normal intensity. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly", meta = (ClampMin = "0.0"))
	float MinIntensityScale = 0.05f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly", meta = (ClampMin = "0.0"))
	float MaxIntensityScale = 1.1f;

	/** Chance per step that the light cuts out completely. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float BlackoutChance = 0.2f;

	/** Seconds between flicker steps (random in this range). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly", meta = (ClampMin = "0.01", Units = "s"))
	float MinStepSeconds = 0.04f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly", meta = (ClampMin = "0.01", Units = "s"))
	float MaxStepSeconds = 0.35f;

protected:
	virtual void NativeActivate() override;
	virtual void NativeDeactivate() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	TMap<TWeakObjectPtr<ULightComponent>, float> OriginalIntensity;
	FTimerHandle StepTimer;

	void Step();
};
