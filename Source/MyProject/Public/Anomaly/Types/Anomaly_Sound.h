// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Anomaly/AnomalyBase.h"
#include "Anomaly_Sound.generated.h"

class UAudioComponent;
class USoundBase;

/** An audio component whose sound was swapped, and what to restore. */
USTRUCT()
struct FAnomalySwappedAudio
{
	GENERATED_BODY()

	UPROPERTY()
	TWeakObjectPtr<UAudioComponent> Component;

	UPROPERTY()
	TObjectPtr<USoundBase> OriginalSound;

	UPROPERTY()
	bool bWasPlaying = false;
};

/**
 * Something sounds wrong: the radio plays a different song, or a noise comes from
 * somewhere it shouldn't.
 *
 * With TargetAudioActors set, every audio component on them switches to AnomalySound
 * (e.g. BP_Radio). With none set, this actor plays AnomalySound from where it stands.
 */
UCLASS(meta = (DisplayName = "Anomaly: Sound"))
class MYPROJECT_API AAnomaly_Sound : public AAnomalyBase
{
	GENERATED_BODY()

public:
	AAnomaly_Sound();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly")
	TObjectPtr<USoundBase> AnomalySound;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Anomaly")
	TArray<TSoftObjectPtr<AActor>> TargetAudioActors;

	/** For one-shot sounds played from this actor: replay every N seconds. 0 = play once. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly", meta = (ClampMin = "0.0", Units = "s"))
	float RepeatEverySeconds = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Anomaly")
	TObjectPtr<UAudioComponent> Audio;

protected:
	virtual void NativeActivate() override;
	virtual void NativeDeactivate() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UPROPERTY(Transient)
	TArray<FAnomalySwappedAudio> Swapped;
	FTimerHandle RepeatTimer;

	void PlayOwn();
};
