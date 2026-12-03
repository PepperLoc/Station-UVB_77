// Copyright Epic Games, Inc. All Rights Reserved.

#include "Anomaly/Types/Anomaly_SwapMesh.h"
#include "Anomaly/Types/AnomalyTargetUtils.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "MyProject.h"

void AAnomaly_SwapMesh::NativeActivate()
{
	if (!AnomalyMesh)
	{
		UE_LOG(LogStation, Warning, TEXT("%s: AnomalyMesh is not set; this anomaly will show nothing."), *GetName());
		return;
	}

	Originals.Reset();
	for (AActor* Target : AnomalyTargetUtils::Resolve(this, Targets))
	{
		// SetStaticMesh is refused on Static components at runtime.
		AnomalyTargetUtils::MakeMovable(this, Target);
		Target->ForEachComponent<UStaticMeshComponent>(false, [this](UStaticMeshComponent* Mesh)
		{
			Originals.Add(Mesh, Mesh->GetStaticMesh());
			if (!Mesh->SetStaticMesh(AnomalyMesh))
			{
				UE_LOG(LogStation, Warning, TEXT("%s: could not set mesh on %s."), *GetName(), *GetNameSafe(Mesh->GetOwner()));
			}
		});
	}
}

void AAnomaly_SwapMesh::NativeDeactivate()
{
	for (const TPair<TWeakObjectPtr<UStaticMeshComponent>, TWeakObjectPtr<UStaticMesh>>& Entry : Originals)
	{
		if (UStaticMeshComponent* Mesh = Entry.Key.Get())
		{
			Mesh->SetStaticMesh(Entry.Value.Get());
		}
	}
	Originals.Reset();
}
