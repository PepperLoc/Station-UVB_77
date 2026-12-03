// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/StationHUDWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Components/Image.h"

namespace
{
	UTextBlock* MakeText(UWidgetTree& Tree, FName Name, int32 FontSize)
	{
		UTextBlock* Text = Tree.ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), Name);
		FSlateFontInfo Font = Text->GetFont();
		Font.Size = FontSize;
		Text->SetFont(Font);
		Text->SetJustification(ETextJustify::Center);
		Text->SetColorAndOpacity(FSlateColor(FLinearColor(0.95f, 0.92f, 0.85f)));
		Text->SetShadowOffset(FVector2D(1.f, 1.f));
		Text->SetShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.8f));
		return Text;
	}

	UCanvasPanelSlot* Place(UCanvasPanel& Canvas, UWidget* Widget, FVector2D Anchor, FVector2D Alignment, FVector2D Offset = FVector2D::ZeroVector)
	{
		UCanvasPanelSlot* Slot = Canvas.AddChildToCanvas(Widget);
		Slot->SetAnchors(FAnchors(Anchor.X, Anchor.Y));
		Slot->SetAlignment(Alignment);
		Slot->SetPosition(Offset);
		Slot->SetAutoSize(true);
		return Slot;
	}
}

void UStationHUDWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	// A WBP child with its own designer layout keeps it; the plain C++ class builds one.
	if (WidgetTree && !WidgetTree->RootWidget)
	{
		BuildDefaultLayout();
	}

	SetPrompt(FText::GetEmpty());
	SetHoldProgress(0.f);
	SetMessage(FText::GetEmpty());
}

void UStationHUDWidget::BuildDefaultLayout()
{
	UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("Root"));
	WidgetTree->RootWidget = Canvas;

	Crosshair = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass(), TEXT("Crosshair"));
	Crosshair->SetColorAndOpacity(FLinearColor(1.f, 1.f, 1.f, 0.7f));
	Crosshair->SetDesiredSizeOverride(FVector2D(4.f, 4.f));
	Place(*Canvas, Crosshair, FVector2D(0.5f, 0.5f), FVector2D(0.5f, 0.5f));

	PromptText = MakeText(*WidgetTree, TEXT("PromptText"), 18);
	Place(*Canvas, PromptText, FVector2D(0.5f, 0.5f), FVector2D(0.5f, 0.f), FVector2D(0.f, 40.f));

	HoldBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("HoldBar"));
	HoldBar->SetFillColorAndOpacity(FLinearColor(0.85f, 0.55f, 0.15f));
	UCanvasPanelSlot* BarSlot = Place(*Canvas, HoldBar, FVector2D(0.5f, 0.5f), FVector2D(0.5f, 0.f), FVector2D(0.f, 75.f));
	BarSlot->SetAutoSize(false);
	BarSlot->SetSize(FVector2D(240.f, 10.f));

	MessageText = MakeText(*WidgetTree, TEXT("MessageText"), 34);
	Place(*Canvas, MessageText, FVector2D(0.5f, 0.35f), FVector2D(0.5f, 0.5f));

	LoopText = MakeText(*WidgetTree, TEXT("LoopText"), 16);
	LoopText->SetJustification(ETextJustify::Left);
	Place(*Canvas, LoopText, FVector2D(0.f, 0.f), FVector2D(0.f, 0.f), FVector2D(32.f, 24.f));
}

void UStationHUDWidget::SetPrompt(const FText& Prompt)
{
	if (PromptText)
	{
		PromptText->SetText(Prompt);
		PromptText->SetVisibility(Prompt.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	}
}

void UStationHUDWidget::SetHoldProgress(float Progress)
{
	if (HoldBar)
	{
		HoldBar->SetPercent(FMath::Clamp(Progress, 0.f, 1.f));
		HoldBar->SetVisibility(Progress > 0.f ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}
}

void UStationHUDWidget::SetMessage(const FText& Message)
{
	if (MessageText)
	{
		MessageText->SetText(Message);
		MessageText->SetVisibility(Message.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	}
}

void UStationHUDWidget::SetLoopProgress(int32 Score, int32 ScoreToWin)
{
	if (LoopText)
	{
		LoopText->SetText(ScoreToWin > 0
			? FText::Format(NSLOCTEXT("Station", "LoopOf", "Loop {0} / {1}"), Score, ScoreToWin)
			: FText::Format(NSLOCTEXT("Station", "Loop", "Loop {0}"), Score));
	}
}
