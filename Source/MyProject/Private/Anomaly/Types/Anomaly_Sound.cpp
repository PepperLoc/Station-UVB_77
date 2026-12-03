// Copyright Epic Games, Inc. All Rights Reserved.

#include "Anomaly/Types/Anomaly_Sound.h"
#include "Anomaly/Types/AnomalyTargetUtils.h"
#include "Components/AudioComponent.h"
#include "Components/SceneComponent.h"
#include "Sound/SoundBase.h"
#include "MyProject.h"
#include "TimerManager.h"

AAnomaly_Sound::AAnomaly_Sound()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
	Audio = CreateDefaultSubobject<UAudioComponent>(TEXT("Audio"));
	Audio->SetupAttachment(GetRootComponent());
	Audio->SetAutoActivate(false);
}

void AAnomaly_Sound::NativeActivate()
{
	if (!AnomalySound)
	{
		UE_LOG(LogStation, Warning, TEXT("%s: AnomalySound is not set; this anomaly will be silent."), *GetName());
		return;
	}

	Swapped.Reset();
	if (TargetAudioActors.Num() > 0)
	{
		for (AActor* Target : AnomalyTargetUtils::Resolve(this, TargetAudioActors))
		{
			Target->ForEachComponent<UAudioComponent>(false, [this](UAudioComponent* Comp)
			{
				FAnomalySwappedAudio& Entry = Swapped.AddDefaulted_GetRef();
				Entry.Component = Comp;
				Entry.OriginalSound = Comp->Sound;
				Entry.bWasPlaying = Comp->IsPlaying();
				Comp->SetSound(AnomalySound);
				Comp->Play();
			});
		}
		if (Swapped.Num() == 0)
		{
			UE_LOG(LogStation, Warning, TEXT("%s: target actors have no audio components."), *GetName());
		}
		return;
	}

	PlayOwn();
	if (RepeatEverySeconds > 0.f)
	{
		GetWorldTimerManager().SetTimer(RepeatTimer, this, &AAnomaly_Sound::PlayOwn, RepeatEverySeconds, true);
	}
}

void AAnomaly_Sound::PlayOwn()
{
	Audio->SetSound(AnomalySound);
	Audio->Play();
}

void AAnomaly_Sound::NativeDeactivate()
{
	GetWorldTimerManager().ClearTimer(RepeatTimer);
	Audio->Stop();
	for (FAnomalySwappedAudio& Entry : Swapped)
	{
		if (UAudioComponent* Comp = Entry.Component.Get())
		{
			Comp->SetSound(Entry.OriginalSound);
			if (Entry.bWasPlaying)
			{
				Comp->Play();
			}
			else
			{
				Comp->Stop();
			}
		}
	}
	Swapped.Reset();
}

void AAnomaly_Sound::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(RepeatTimer);
	Super::EndPlay(EndPlayReason);
}
