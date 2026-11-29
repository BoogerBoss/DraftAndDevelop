#pragma once

// The management front end's screen (bare first version): top bar with the date, your team and record, where you
// are, the next-stop line and Continue; below it your last game and the week's scores, the to-do list with the
// staff's recommendation (Accept / Delegate), your division and the staff log. Before that: pick a league, then your
// team. Built in C++ Slate so it needs no widget assets; everything it shows comes from fmgmt::Front snapshots.

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

#include "footballmgmt/front.h"

class SBox;

class SFootballFront : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SFootballFront) {}
		SLATE_ARGUMENT(fmgmt::Front*, Front)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
	virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;
	virtual bool SupportsKeyboardFocus() const override { return true; }

	const fmgmt::FrontView& View() const { return V; }

private:
	void Rebuild();
	TSharedRef<SWidget> BuildStart();
	TSharedRef<SWidget> BuildPick();
	TSharedRef<SWidget> BuildSeason();

	fmgmt::Front* Front = nullptr;
	fmgmt::FrontView V;
	int Shown = -1;
	TSharedPtr<SBox> Body;
};
