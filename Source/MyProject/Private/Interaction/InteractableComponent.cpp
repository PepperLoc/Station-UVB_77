// Copyright Epic Games, Inc. All Rights Reserved.

#include "Interaction/InteractableComponent.h"
#include "Interaction/StationCollision.h"

UInteractableComponent::UInteractableComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	// Button-sized by default; scale per instance.
	InitSphereRadius(20.f);

	// Query-only, and only the Interaction trace channel. It never blocks movement,
	// the camera, Visibility traces or projectiles, and generates no overlaps.
	SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	SetCollisionObjectType(ECC_WorldDynamic);
	SetCollisionResponseToAllChannels(ECR_Ignore);
	SetCollisionResponseToChannel(StationCollision::Interaction, ECR_Block);
	SetGenerateOverlapEvents(false);
	SetCanEverAffectNavigation(false);
	CanCharacterStepUpOn = ECB_No;
	bHiddenInGame = true;
	ShapeColor = FColor(80, 200, 255);
}

void UInteractableComponent::BeginPlay()
{
	Super::BeginPlay();
	bAvailable = bStartAvailable;
}

void UInteractableComponent::SetAvailable(bool bInAvailable)
{
	bAvailable = bInAvailable;
}

bool UInteractableComponent::TryInteract(AActor* Interactor)
{
	if (!bAvailable)
	{
		return false;
	}
	OnInteract.Broadcast(Interactor);
	return true;
}
