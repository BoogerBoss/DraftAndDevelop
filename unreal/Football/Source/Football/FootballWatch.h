#pragma once

// M2: the game-day page, watched. Your game was played by the sim (Front::watch_game); this plays its replay back -
// the scoreboard, the play-by-play, the booth and the drives - at the speed you pick, and can skip to the final.
// Watch only: nothing here changes the game.

#include <functional>
#include <memory>

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

#include "footballmgmt/watch.h"

class SBox;

class SFootballWatch : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SFootballWatch) {}
		SLATE_ARGUMENT(std::shared_ptr<const fmgmt::GameReplay>, Replay)
		SLATE_ARGUMENT(std::function<void()>, OnDone) // back to the league
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
	virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;

	// the keys: 1-4 the speed, S skip to the final, Escape / Enter done once it's over
	bool HandleKey(const FKey& Key);

	// for the automated checks: skip to the final
	void SkipToEnd();
	bool IsOver() const;

private:
	void Rebuild();
	double PlaySeconds(int Play) const; // how long a play stays up at 1x
	TSharedRef<SWidget> BuildScoreboard();
	TSharedRef<SWidget> BuildPlays();
	TSharedRef<SWidget> BuildScoring(); // at the final: every score in order
	TSharedRef<SWidget> BuildBooth();
	TSharedRef<SWidget> BuildDrives();
	TSharedRef<SWidget> BuildButtons();

	std::shared_ptr<const fmgmt::GameReplay> R;
	std::function<void()> OnDone;
	TSharedPtr<SBox> Root;
	int Speed = 1;        // 1, 2, 4, 16
	int Shown = -1;       // plays shown so far: [0, Shown]
	int LinesShown = 0;   // booth lines shown so far
	int Revealed = -1;    // the last play whose result is on show
	double PlayT = 0;     // seconds into the play on show (at 1x)
	bool bDirty = true;
};
