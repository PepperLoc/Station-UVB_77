// Copyright Epic Games, Inc. All Rights Reserved.

#include "Anomaly/AnomalyBase.h"
#include "Anomaly/AnomalyDefinition.h"
#include "Anomaly/AnomalyManagerSubsystem.h"
#include "Engine/World.h"

AAnomalyBase::AAnomalyBase()
{
	PrimaryActorTick.bCanEverTick = false;

#if WITH_EDITORONLY_DATA
	// Anomaly actors are tiny controllers; keep them loaded with the level instead of
	// streaming them by World Partition cell, so they are always there for the roll.
	bIsSpatiallyLoaded = false;
#endif
}

bool AAnomalyBase::Represents(const UAnomalyDefinition* InDefinition) const
{
	if (!InDefinition)
	{
		return false;
	}
	if (Definition)
	{
		return Definition == InDefinition;
	}
	return !AnomalyId.IsNone() && AnomalyId == InDefinition->AnomalyId;
}

void AAnomalyBase::BeginPlay()
{
	Super::BeginPlay();

	NativeInitializeInactive();

	if (UAnomalyManagerSubsystem* Manager = GetWorld() ? GetWorld()->GetSubsystem<UAnomalyManagerSubsystem>() : nullptr)
	{
		Manager->RegisterAnomalyActor(this);
	}
}

void AAnomalyBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UAnomalyManagerSubsystem* Manager = GetWorld() ? GetWorld()->GetSubsystem<UAnomalyManagerSubsystem>() : nullptr)
	{
		Manager->UnregisterAnomalyActor(this);
	}
	Super::EndPlay(EndPlayReason);
}

void AAnomalyBase::Activate()
{
	if (bActive)
	{
		return;
	}
	bActive = true;
	NativeActivate();
	OnAnomalyActivated();
}

void AAnomalyBase::Deactivate()
{
	if (!bActive)
	{
		return;
	}
	bActive = false;
	NativeDeactivate();
	OnAnomalyDeactivated();
}
