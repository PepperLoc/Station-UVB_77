// Copyright Epic Games, Inc. All Rights Reserved.

#include "Game/LoopRunSubsystem.h"
#include "Anomaly/AnomalyDefinition.h"

void ULoopRunSubsystem::IncrementScore()
{
	++Score;
	OnScoreChanged.Broadcast(Score);
}

void ULoopRunSubsystem::ResetScore()
{
	Score = 0;
	OnScoreChanged.Broadcast(Score);
}

void ULoopRunSubsystem::ResetRun()
{
	LastAnomaly = nullptr;
	ResetScore();
}
