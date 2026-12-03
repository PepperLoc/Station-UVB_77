// Copyright Epic Games, Inc. All Rights Reserved.

#include "Anomaly/Types/Anomaly_MoveActors.h"
#include "Anomaly/Types/AnomalyTargetUtils.h"

void AAnomaly_MoveActors::NativeActivate()
{
	Originals.Reset();
	for (AActor* Target : AnomalyTargetUtils::Resolve(this, Targets))
	{
		AnomalyTargetUtils::MakeMovable(this, Target);
		Originals.Add(Target, Target->GetActorTransform());
		Target->SetActorLocationAndRotation(
			Target->GetActorLocation() + LocationOffset,
			(RotationOffset.Quaternion() * Target->GetActorQuat()),
			/*bSweep*/ false, nullptr, ETeleportType::TeleportPhysics);
	}
}

void AAnomaly_MoveActors::NativeDeactivate()
{
	for (const TPair<TWeakObjectPtr<AActor>, FTransform>& Entry : Originals)
	{
		if (AActor* Target = Entry.Key.Get())
		{
			Target->SetActorTransform(Entry.Value, false, nullptr, ETeleportType::TeleportPhysics);
		}
	}
	Originals.Reset();
}
