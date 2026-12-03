// Copyright Epic Games, Inc. All Rights Reserved.

#include "Anomaly/Types/AnomalyTargetUtils.h"
#include "Components/SceneComponent.h"
#include "MyProject.h"

namespace AnomalyTargetUtils
{
	TArray<AActor*> Resolve(const AActor* Owner, const TArray<TSoftObjectPtr<AActor>>& Targets)
	{
		TArray<AActor*> Result;
		Result.Reserve(Targets.Num());
		for (const TSoftObjectPtr<AActor>& Ref : Targets)
		{
			if (Ref.IsNull())
			{
				continue;
			}
			if (AActor* Actor = Ref.Get())
			{
				Result.Add(Actor);
			}
			else
			{
				UE_LOG(LogStation, Warning, TEXT("%s: target %s is not loaded. If the level uses World Partition, untick 'Is Spatially Loaded' on it."),
					*GetNameSafe(Owner), *Ref.ToString());
			}
		}
		if (Result.Num() == 0)
		{
			UE_LOG(LogStation, Warning, TEXT("%s: no targets set or loaded; this anomaly will show nothing."), *GetNameSafe(Owner));
		}
		return Result;
	}

	void MakeMovable(const AActor* Owner, AActor* Target)
	{
		if (!Target)
		{
			return;
		}
		bool bChanged = false;
		Target->ForEachComponent<USceneComponent>(false, [&bChanged](USceneComponent* Comp)
		{
			if (Comp->Mobility != EComponentMobility::Movable)
			{
				Comp->SetMobility(EComponentMobility::Movable);
				bChanged = true;
			}
		});
		if (bChanged)
		{
			UE_LOG(LogStation, Log, TEXT("%s: made %s Movable at runtime. Set its Mobility to Movable in the level to avoid this."),
				*GetNameSafe(Owner), *GetNameSafe(Target));
		}
	}
}
