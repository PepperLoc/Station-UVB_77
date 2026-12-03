// Copyright Epic Games, Inc. All Rights Reserved.

#include "Anomaly/Types/Anomaly_SwapMaterial.h"
#include "Anomaly/Types/AnomalyTargetUtils.h"
#include "Components/MeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "MyProject.h"

void AAnomaly_SwapMaterial::NativeActivate()
{
	if (!AnomalyMaterial)
	{
		UE_LOG(LogStation, Warning, TEXT("%s: AnomalyMaterial is not set; this anomaly will show nothing."), *GetName());
		return;
	}

	Originals.Reset();
	for (AActor* Target : AnomalyTargetUtils::Resolve(this, Targets))
	{
		Target->ForEachComponent<UMeshComponent>(false, [this](UMeshComponent* Mesh)
		{
			const int32 NumSlots = Mesh->GetNumMaterials();
			TArray<TWeakObjectPtr<UMaterialInterface>>& Saved = Originals.Add(Mesh);
			Saved.SetNum(NumSlots);
			for (int32 Slot = 0; Slot < NumSlots; ++Slot)
			{
				Saved[Slot] = Mesh->GetMaterial(Slot);
				if (MaterialSlot < 0 || MaterialSlot == Slot)
				{
					Mesh->SetMaterial(Slot, AnomalyMaterial);
				}
			}
		});
	}
}

void AAnomaly_SwapMaterial::NativeDeactivate()
{
	for (const TPair<TWeakObjectPtr<UMeshComponent>, TArray<TWeakObjectPtr<UMaterialInterface>>>& Entry : Originals)
	{
		if (UMeshComponent* Mesh = Entry.Key.Get())
		{
			for (int32 Slot = 0; Slot < Entry.Value.Num(); ++Slot)
			{
				Mesh->SetMaterial(Slot, Entry.Value[Slot].Get());
			}
		}
	}
	Originals.Reset();
}
