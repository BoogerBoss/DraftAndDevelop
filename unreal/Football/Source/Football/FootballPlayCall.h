#pragma once

// The play-call screen (3D roadmap step 4; the first slice of #148): over the field before the snap, a situation bar on
// top, filters (offense: all / run / quick / dropback / play-action / screen; defence: all / man / zone / blitz), the
// formation, and three cards across, each the play's name and its diagram drawn from the play data (FootballCallBook):
// routes with arrowheads, blocks, motion, the run's path; the defence's zones, man and blitzes.
// Pad: left / right a card, up / down the next formation, LB / RB the filter, A call it, B back (keep the call).
// Mouse: click a card to pick it, click it again to call it. Keyboard: arrows, Q / E, Enter, Esc.
// The play clock keeps running under it (the director isn't paused by it).

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "CommonUserWidget.h"

#include "FootballPlayCall.generated.h"

class UBorder;
class UHorizontalBox;
class UTextBlock;
class UOverlay;

// A diagram in yards: X downfield from the line of scrimmage (up the card), Y across (+ the offense's left).
struct FFootballDiagramLine
{
	TArray<FVector2D> Points;
	FLinearColor Colour = FLinearColor::White;
	float Thickness = 2.f;
	bool bArrow = false;   // an arrowhead at the end (a route, a run, a blitz)
	bool bDashed = false;  // motion, a fake, a man assignment
	bool bBlock = false;   // a "T" at the end (a block)
	bool bClosed = false;  // a zone (a loop)
};

struct FFootballDiagramDot
{
	FVector2D At = FVector2D::ZeroVector;
	FLinearColor Colour = FLinearColor::White;
	bool bSquare = false;  // the centre / a lineman
	bool bCross = false;   // a defender (X)
	FString Label;         // a receiver's button, the back
};

struct FFootballDiagram
{
	TArray<FFootballDiagramLine> Lines;
	TArray<FFootballDiagramDot> Dots;
	float Deep = 22.f;     // yards shown downfield of the line
	float Back = 8.f;      // and behind it
};

struct FFootballCallCard
{
	FString Name;
	FString Group;         // the formation (offense) or the shell (defence)
	FString Kind;          // the filter it falls under: Run, Quick, Dropback, PA, Screen / Man, Zone, Blitz
	FString Detail;        // a line under the name (the read, the call)
	int32 Choice = 0;      // what the director calls with it
	FFootballDiagram Diagram;
};

// A card's diagram, painted in Slate.
UCLASS()
class FOOTBALL_API UFootballDiagramWidget : public UCommonUserWidget
{
	GENERATED_BODY()
public:
	FFootballDiagram Diagram;
	void SetDiagram(const FFootballDiagram& D)
	{
		Diagram = D;
		Invalidate(EInvalidateWidgetReason::Paint);
	}
	FLinearColor Field = FLinearColor(0.05f, 0.19f, 0.09f, 1.f);

protected:
	virtual int32 NativePaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements,
							  int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

public:
	TFunction<void()> OnClicked;
};

UCLASS()
class FOOTBALL_API UFootballPlayCall : public UCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UFootballPlayCall(const FObjectInitializer& Init);
	virtual bool Initialize() override;
	// Cards in the book's order (grouped by formation); Filters the row of filter names ("All" first); Current the card
	// called now. Situation: the bar's text, asked each frame (the play clock runs). OnCall(card's Choice); OnBack: B.
	void Setup(const FString& Title, TArray<FFootballCallCard> InCards, const TArray<FString>& InFilters, int32 CurrentChoice, TFunction<FString()> InSituation,
			   TFunction<void(int32)> InOnCall, TFunction<void()> InOnBack);

protected:
	virtual void NativeOnInitialized() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
	virtual bool NativeOnHandleBackAction() override;
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;
	virtual FReply NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	void Rebuild();          // the visible list and the three cards
	void Move(int32 Dir);    // a card left / right
	void Jump(int32 Dir);    // the next / previous formation
	void Filter(int32 Dir);
	void Call();

	TArray<FFootballCallCard> Cards;
	TArray<FString> Filters;
	TArray<int32> Visible;   // indices into Cards under the filter
	int32 FilterIndex = 0;
	int32 Selected = 0;      // index into Visible
	TFunction<FString()> Situation;
	TFunction<void(int32)> OnCall;
	TFunction<void()> OnBack;

	UPROPERTY() TObjectPtr<UOverlay> RootOverlay;
	UPROPERTY() TObjectPtr<UTextBlock> TitleText;
	UPROPERTY() TObjectPtr<UTextBlock> SituationText;
	UPROPERTY() TObjectPtr<UHorizontalBox> FilterRow;
	UPROPERTY() TArray<TObjectPtr<UTextBlock>> FilterTexts;
	UPROPERTY() TObjectPtr<UTextBlock> GroupText;
	UPROPERTY() TArray<TObjectPtr<UBorder>> CardBoxes;
	UPROPERTY() TArray<TObjectPtr<UTextBlock>> CardNames;
	UPROPERTY() TArray<TObjectPtr<UTextBlock>> CardDetails;
	UPROPERTY() TArray<TObjectPtr<UFootballDiagramWidget>> CardDiagrams;
	UPROPERTY() TObjectPtr<UTextBlock> FooterText;
	UPROPERTY() TObjectPtr<UTextBlock> CountText;
};

namespace FootballUI
{
UFootballPlayCall* PushPlayCall(UWorld* World, TFunctionRef<void(UFootballPlayCall&)> Init);
bool PlayCallOpen(UWorld* World); // the call screen is the top screen (the game keeps running under it)
}
