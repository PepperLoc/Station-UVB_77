// Copyright Epic Games, Inc. All Rights Reserved.

#include "Anomaly/Types/Anomaly_ActorVisibility.h"
#include "Anomaly/Types/AnomalyTargetUtils.h"

void AAnomaly_ActorVisibility::SetTargetsPresent(bool bPresent)
{
	for (AActor* Target : AnomalyTargetUtils::Resolve(this, Targets))
	{
		Target->SetActorHiddenInGame(!bPresent);
		Target->SetActorEnableCollision(bPresent);
	}
}

void AAnomaly_ActorVisibility::NativeInitializeInactive()
{
	// "Extra" targets start hidden even if they were left visible in the level.
	if (Mode == EAnomalyVisibilityMode::ShowWhenActive)
	{
		SetTargetsPresent(false);
	}
}

void AAnomaly_ActorVisibility::NativeActivate()
{
	SetTargetsPresent(Mode == EAnomalyVisibilityMode::ShowWhenActive);
}

void AAnomaly_ActorVisibility::NativeDeactivate()
{
	SetTargetsPresent(Mode == EAnomalyVisibilityMode::HideWhenActive);
}
