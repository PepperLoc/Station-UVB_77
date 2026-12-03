// Copyright Epic Games, Inc. All Rights Reserved.

#include "Gameplay/FuelPump.h"
#include "Interaction/InteractableComponent.h"
#include "Game/LoopGameState.h"
#include "MyProject.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

AFuelPump::AFuelPump()
{
	PrimaryActorTick.bCanEverTick = false;

	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	SetRootComponent(Body);

	Nozzle = CreateDefaultSubobject<UInteractableComponent>(TEXT("Nozzle"));
	Nozzle->SetupAttachment(Body);
	Nozzle->SetRelativeLocation(FVector(0.f, 0.f, 100.f));
	Nozzle->InitSphereRadius(30.f);
}

void AFuelPump::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	Nozzle->HoldDuration = FillSeconds;
	Nozzle->PromptText = FillPrompt;
}

void AFuelPump::BeginPlay()
{
	Super::BeginPlay();
	Nozzle->HoldDuration = FillSeconds;
	Nozzle->PromptText = FillPrompt;
	Nozzle->OnInteract.AddDynamic(this, &AFuelPump::HandleNozzleUsed);
}

void AFuelPump::HandleNozzleUsed(AActor* Interactor)
{
	ALoopGameState* GS = GetWorld() ? GetWorld()->GetGameState<ALoopGameState>() : nullptr;
	if (!GS)
	{
		UE_LOG(LogStation, Error, TEXT("FuelPump: the level's GameState is not a LoopGameState; is the level using BP_LoopGameMode?"));
		return;
	}
	if (GS->IsRoundResolved())
	{
		return;
	}

	GS->SetMachineFuelled(true);
	Nozzle->SetAvailable(false);

	if (FilledSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, FilledSound, Nozzle->GetComponentLocation());
	}
	OnFuelled();
}
