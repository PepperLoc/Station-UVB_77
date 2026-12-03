// Copyright Epic Games, Inc. All Rights Reserved.

#include "Anomaly/AnomalyManagerSubsystem.h"
#include "Anomaly/AnomalyConfig.h"
#include "Anomaly/AnomalyDefinition.h"
#include "Anomaly/AnomalyBase.h"
#include "MyProject.h"

bool UAnomalyManagerSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

bool UAnomalyManagerSubsystem::IsAnomalyActive() const
{
	return ActiveDefinition && !ActiveDefinition->bIsNullAnomaly;
}

bool UAnomalyManagerSubsystem::HasActorFor(const UAnomalyDefinition* Definition) const
{
	for (const AAnomalyBase* Actor : RegisteredActors)
	{
		if (Actor && Actor->Represents(Definition))
		{
			return true;
		}
	}
	return false;
}

void UAnomalyManagerSubsystem::RegisterAnomalyActor(AAnomalyBase* Actor)
{
	if (!Actor || RegisteredActors.Contains(Actor))
	{
		return;
	}
	RegisteredActors.Add(Actor);

	if (bRolled && IsAnomalyActive() && Actor->Represents(ActiveDefinition))
	{
		Actor->Activate();
	}
}

void UAnomalyManagerSubsystem::UnregisterAnomalyActor(AAnomalyBase* Actor)
{
	RegisteredActors.RemoveSingleSwap(Actor);
}

UAnomalyDefinition* UAnomalyManagerSubsystem::RollAnomaly(UAnomalyConfig* Config, UAnomalyDefinition* Exclude)
{
	ActiveDefinition = nullptr;
	bRolled = true;

	if (!Config)
	{
		OnAnomalyChosen.Broadcast(nullptr);
		return nullptr;
	}

	// Candidates: positive weight, and either the null entry or something placed in the level.
	TArray<UAnomalyDefinition*> Candidates;
	for (UAnomalyDefinition* Def : Config->Definitions)
	{
		if (!Def || Def->Weight <= 0.f)
		{
			continue;
		}
		if (!Def->bIsNullAnomaly && !HasActorFor(Def))
		{
			UE_LOG(LogStation, Warning, TEXT("Anomaly %s has no actor in this level; it can't be rolled."), *Def->GetName());
			continue;
		}
		Candidates.Add(Def);
	}

	if (Exclude && Candidates.Num() > 1)
	{
		Candidates.Remove(Exclude);
	}

	float Total = 0.f;
	for (const UAnomalyDefinition* Def : Candidates)
	{
		Total += Def->Weight;
	}

	if (Candidates.Num() == 0 || Total <= 0.f)
	{
		UE_LOG(LogStation, Warning, TEXT("No anomaly could be rolled from %s; this loop is clean."), *Config->GetName());
		OnAnomalyChosen.Broadcast(nullptr);
		return nullptr;
	}

	// Pick in [0, Total) and take the first entry whose cumulative weight exceeds it.
	// Every candidate has weight > 0, so a zero-weight entry can never be chosen.
	const float Pick = FMath::FRand() * Total;
	UAnomalyDefinition* Chosen = Candidates.Last();
	float Accumulated = 0.f;
	for (UAnomalyDefinition* Def : Candidates)
	{
		Accumulated += Def->Weight;
		if (Pick < Accumulated)
		{
			Chosen = Def;
			break;
		}
	}

	ActiveDefinition = Chosen;
	UE_LOG(LogStation, Log, TEXT("Rolled anomaly: %s"), *Chosen->GetName());

	if (!Chosen->bIsNullAnomaly)
	{
		// Copy: Activate may run Blueprint code that spawns or destroys anomaly actors.
		const TArray<TObjectPtr<AAnomalyBase>> Actors = RegisteredActors;
		for (AAnomalyBase* Actor : Actors)
		{
			if (Actor && Actor->Represents(Chosen))
			{
				Actor->Activate();
			}
		}
	}

	OnAnomalyChosen.Broadcast(ActiveDefinition);
	return ActiveDefinition;
}
