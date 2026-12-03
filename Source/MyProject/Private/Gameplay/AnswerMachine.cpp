// Copyright Epic Games, Inc. All Rights Reserved.

#include "Gameplay/AnswerMachine.h"
#include "Interaction/InteractableComponent.h"
#include "Game/LoopGameMode.h"
#include "MyProject.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/Controller.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

AAnswerMachine::AAnswerMachine()
{
	PrimaryActorTick.bCanEverTick = false;

	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	SetRootComponent(Body);

	AnomalyButtonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AnomalyButtonMesh"));
	AnomalyButtonMesh->SetupAttachment(Body);
	AnomalyButtonMesh->SetRelativeLocation(FVector(30.f, -15.f, 100.f));

	AnomalyButton = CreateDefaultSubobject<UInteractableComponent>(TEXT("AnomalyButton"));
	AnomalyButton->SetupAttachment(AnomalyButtonMesh);
	AnomalyButton->InitSphereRadius(8.f);

	NoAnomalyButtonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("NoAnomalyButtonMesh"));
	NoAnomalyButtonMesh->SetupAttachment(Body);
	NoAnomalyButtonMesh->SetRelativeLocation(FVector(30.f, 15.f, 100.f));

	NoAnomalyButton = CreateDefaultSubobject<UInteractableComponent>(TEXT("NoAnomalyButton"));
	NoAnomalyButton->SetupAttachment(NoAnomalyButtonMesh);
	NoAnomalyButton->InitSphereRadius(8.f);
}

void AAnswerMachine::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	AnomalyButton->PromptText = AnomalyPrompt;
	NoAnomalyButton->PromptText = NoAnomalyPrompt;
}

void AAnswerMachine::BeginPlay()
{
	Super::BeginPlay();
	AnomalyButton->PromptText = AnomalyPrompt;
	NoAnomalyButton->PromptText = NoAnomalyPrompt;
	AnomalyButton->OnInteract.AddDynamic(this, &AAnswerMachine::HandleAnomalyPressed);
	NoAnomalyButton->OnInteract.AddDynamic(this, &AAnswerMachine::HandleNoAnomalyPressed);
}

void AAnswerMachine::HandleAnomalyPressed(AActor* Interactor)
{
	Submit(ERoundAnswer::Anomaly, Interactor, AnomalyButton);
}

void AAnswerMachine::HandleNoAnomalyPressed(AActor* Interactor)
{
	Submit(ERoundAnswer::NoAnomaly, Interactor, NoAnomalyButton);
}

void AAnswerMachine::Submit(ERoundAnswer Answer, AActor* Interactor, UInteractableComponent* Button)
{
	ALoopGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<ALoopGameMode>() : nullptr;
	if (!GM)
	{
		UE_LOG(LogStation, Error, TEXT("AnswerMachine: the level's GameMode is not a LoopGameMode; set the level's GameMode Override to BP_LoopGameMode."));
		return;
	}

	AController* Controller = Cast<AController>(Interactor);
	if (!Controller)
	{
		if (const APawn* Pawn = Cast<APawn>(Interactor))
		{
			Controller = Pawn->GetController();
		}
	}

	const bool bAccepted = GM->SubmitAnswer(Answer, Controller);

	if (PressSound && Button)
	{
		UGameplayStatics::PlaySoundAtLocation(this, PressSound, Button->GetComponentLocation());
	}
	OnButtonPressed(Answer, bAccepted);
}
