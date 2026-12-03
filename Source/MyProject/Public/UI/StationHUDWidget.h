// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "StationHUDWidget.generated.h"

class UTextBlock;
class UProgressBar;
class UImage;

/**
 * In-game HUD. Works with no Blueprint at all: if the widget has no designer layout,
 * it builds a simple one in code (crosshair dot, prompt, hold bar, centre message,
 * loop counter).
 *
 * To restyle, make a WBP child of this class with widgets named Crosshair, PromptText,
 * HoldBar, MessageText and LoopText (all optional) and set it as HUDWidgetClass on
 * BP_FirstPersonPlayerController.
 */
UCLASS(Blueprintable)
class MYPROJECT_API UStationHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Empty text hides the prompt. */
	UFUNCTION(BlueprintCallable, Category = "Station|HUD")
	void SetPrompt(const FText& Prompt);

	/** 0 hides the bar. */
	UFUNCTION(BlueprintCallable, Category = "Station|HUD")
	void SetHoldProgress(float Progress);

	/** Empty text hides the message. */
	UFUNCTION(BlueprintCallable, Category = "Station|HUD")
	void SetMessage(const FText& Message);

	UFUNCTION(BlueprintCallable, Category = "Station|HUD")
	void SetLoopProgress(int32 Score, int32 ScoreToWin);

protected:
	virtual void NativeOnInitialized() override;

	UPROPERTY(BlueprintReadOnly, Category = "Station|HUD", meta = (BindWidgetOptional))
	TObjectPtr<UImage> Crosshair;

	UPROPERTY(BlueprintReadOnly, Category = "Station|HUD", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> PromptText;

	UPROPERTY(BlueprintReadOnly, Category = "Station|HUD", meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> HoldBar;

	UPROPERTY(BlueprintReadOnly, Category = "Station|HUD", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> MessageText;

	UPROPERTY(BlueprintReadOnly, Category = "Station|HUD", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> LoopText;

private:
	void BuildDefaultLayout();
};
