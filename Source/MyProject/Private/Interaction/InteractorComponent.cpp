// Copyright Epic Games, Inc. All Rights Reserved.

#include "Interaction/InteractorComponent.h"
#include "Interaction/InteractableComponent.h"
#include "Interaction/StationCollision.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"

UInteractorComponent::UInteractorComponent()
{
	// Every frame: focus must follow the crosshair and hold progress needs DeltaTime.
	// One short line trace per frame is negligible.
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickGroup = TG_PostUpdateWork;
}

APlayerController* UInteractorComponent::GetOwningPlayerController() const
{
	return Cast<APlayerController>(GetOwner());
}

AActor* UInteractorComponent::GetInteractorActor() const
{
	APlayerController* PC = GetOwningPlayerController();
	if (PC && PC->GetPawn())
	{
		return PC->GetPawn();
	}
	return GetOwner();
}

UInteractableComponent* UInteractorComponent::TraceForInteractable() const
{
	APlayerController* PC = GetOwningPlayerController();
	UWorld* World = GetWorld();
	if (!PC || !World || !PC->GetPawn())
	{
		return nullptr;
	}

	FVector ViewLocation;
	FRotator ViewRotation;
	PC->GetPlayerViewPoint(ViewLocation, ViewRotation);
	const FVector TraceEnd = ViewLocation + ViewRotation.Vector() * TraceDistance;

	FCollisionQueryParams Params(SCENE_QUERY_STAT(StationInteractTrace), /*bTraceComplex*/ false);
	Params.AddIgnoredActor(PC->GetPawn());

	FHitResult Hit;
	if (!World->LineTraceSingleByChannel(Hit, ViewLocation, TraceEnd, StationCollision::Interaction, Params))
	{
		return nullptr;
	}

	UInteractableComponent* Interactable = Cast<UInteractableComponent>(Hit.GetComponent());
	if (!Interactable || !Interactable->IsAvailable())
	{
		return nullptr;
	}

	// Occlusion: the Interaction channel ignores walls, so check line of sight on Visibility.
	// The interactable's own actor is ignored so a machine's body does not hide its own buttons.
	FCollisionQueryParams OcclusionParams(SCENE_QUERY_STAT(StationInteractOcclusion), false);
	OcclusionParams.AddIgnoredActor(PC->GetPawn());
	OcclusionParams.AddIgnoredActor(Interactable->GetOwner());
	if (World->LineTraceTestByChannel(ViewLocation, Hit.ImpactPoint, ECC_Visibility, OcclusionParams))
	{
		return nullptr;
	}

	return Interactable;
}

void UInteractorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	SetFocus(bEnabled ? TraceForInteractable() : nullptr);

	UInteractableComponent* Target = HoldTarget.Get();
	if (!Target)
	{
		return;
	}

	// The hold breaks if the player looks away or the target becomes unavailable.
	if (Target != CurrentFocus.Get() || !Target->IsAvailable())
	{
		CancelHold();
		return;
	}

	HoldElapsed += DeltaTime;
	const float Progress = FMath::Clamp(HoldElapsed / FMath::Max(Target->HoldDuration, KINDA_SMALL_NUMBER), 0.f, 1.f);
	OnHoldProgress.Broadcast(Target, Progress);

	if (Progress >= 1.f)
	{
		HoldTarget = nullptr;
		HoldElapsed = 0.f;
		Fire(Target);
		OnHoldProgress.Broadcast(nullptr, 0.f);
	}
}

void UInteractorComponent::BeginInteract()
{
	if (!bEnabled)
	{
		return;
	}

	UInteractableComponent* Target = CurrentFocus.Get();
	if (!Target || !Target->IsAvailable())
	{
		return;
	}

	// Already holding this one: ignore a repeated press event so the hold is not restarted.
	// (UE 5.7 can re-fire input events for a held key when a mapping context is added mid-hold.)
	if (HoldTarget.Get() == Target)
	{
		return;
	}

	if (Target->HoldDuration <= 0.f)
	{
		Fire(Target);
		return;
	}

	HoldTarget = Target;
	HoldElapsed = 0.f;
	OnHoldProgress.Broadcast(Target, 0.f);
}

void UInteractorComponent::EndInteract()
{
	CancelHold();
}

void UInteractorComponent::SetInteractionEnabled(bool bInEnabled)
{
	bEnabled = bInEnabled;
	if (!bEnabled)
	{
		CancelHold();
		SetFocus(nullptr);
	}
}

void UInteractorComponent::SetFocus(UInteractableComponent* NewFocus)
{
	if (NewFocus != CurrentFocus.Get())
	{
		CurrentFocus = NewFocus;
		OnFocusChanged.Broadcast(NewFocus);
	}
}

void UInteractorComponent::CancelHold()
{
	if (HoldTarget.IsValid() || HoldElapsed > 0.f)
	{
		HoldTarget = nullptr;
		HoldElapsed = 0.f;
		OnHoldProgress.Broadcast(nullptr, 0.f);
	}
}

void UInteractorComponent::Fire(UInteractableComponent* Target)
{
	if (Target)
	{
		Target->TryInteract(GetInteractorActor());
	}
}

void UInteractorComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	HoldTarget = nullptr;
	CurrentFocus = nullptr;
	Super::EndPlay(EndPlayReason);
}
