// Copyright Epic Games, Inc. All Rights Reserved.

#include "Anomaly/Types/Anomaly_LightFlicker.h"
#include "Anomaly/Types/AnomalyTargetUtils.h"
#include "Components/LightComponent.h"
#include "MyProject.h"
#include "TimerManager.h"

void AAnomaly_LightFlicker::NativeActivate()
{
	OriginalIntensity.Reset();
	for (AActor* Target : AnomalyTargetUtils::Resolve(this, TargetLights))
	{
		Target->ForEachComponent<ULightComponent>(false, [this, Target](ULightComponent* Light)
		{
			if (Light->Mobility == EComponentMobility::Static)
			{
				// Static lights are baked and cannot change at runtime.
				UE_LOG(LogStation, Warning, TEXT("%s: light %s on %s is Static and can't flicker. Set it to Movable or Stationary."),
					*GetName(), *Light->GetName(), *GetNameSafe(Target));
				return;
			}
			OriginalIntensity.Add(Light, Light->Intensity);
		});
	}

	if (OriginalIntensity.Num() > 0)
	{
		Step();
	}
}

void AAnomaly_LightFlicker::Step()
{
	for (const TPair<TWeakObjectPtr<ULightComponent>, float>& Entry : OriginalIntensity)
	{
		if (ULightComponent* Light = Entry.Key.Get())
		{
			const bool bBlackout = FMath::FRand() < BlackoutChance;
			const float Lo = FMath::Min(MinIntensityScale, MaxIntensityScale);
			const float Hi = FMath::Max(MinIntensityScale, MaxIntensityScale);
			const float Scale = bBlackout ? 0.f : FMath::FRandRange(Lo, Hi);
			Light->SetIntensity(Entry.Value * Scale);
		}
	}

	const float Lo = FMath::Min(MinStepSeconds, MaxStepSeconds);
	const float Hi = FMath::Max(MinStepSeconds, MaxStepSeconds);
	GetWorldTimerManager().SetTimer(StepTimer, this, &AAnomaly_LightFlicker::Step, FMath::FRandRange(Lo, Hi), false);
}

void AAnomaly_LightFlicker::NativeDeactivate()
{
	GetWorldTimerManager().ClearTimer(StepTimer);
	for (const TPair<TWeakObjectPtr<ULightComponent>, float>& Entry : OriginalIntensity)
	{
		if (ULightComponent* Light = Entry.Key.Get())
		{
			Light->SetIntensity(Entry.Value);
		}
	}
	OriginalIntensity.Reset();
}

void AAnomaly_LightFlicker::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(StepTimer);
	Super::EndPlay(EndPlayReason);
}
