#pragma once

// The game's screens (3D roadmap step 2): Common UI widgets written in C++, no designer assets. Every widget builds its
// own tree in Initialize() (FootballUI.cpp). The look follows Rob's UI direction: dark tiles with thin lines, cobalt for
// focus and accents, stoplight colours only for good / average / bad, broadcast-style on the field.
//
// - UFootballMenu: a titled list of entries (a button, or an option you step with left / right); the main menu, the
//   team pick, settings and the pause menu are all one.
// - UFootballSummary: halftime and the final - the score by quarter and the box score.
// - UFootballHud: the score bug, the down-and-distance banner and play clock, the result banner, the commentary lower
//   third, the injury pop-up and a line of button prompts. The game director fills an FFootballHudState each frame.
// - UFootballUIRoot: the HUD under a stack of menus (UCommonActivatableWidgetStack), one per world.
// Settings (quarter length, volumes, the play clock, camera) live in FFootballSettings, saved in GameUserSettings.ini.

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "CommonButtonBase.h"
#include "CommonUserWidget.h"
#include "CommonInputBaseTypes.h"

#include "FootballUI.generated.h"

class UBorder;
class UCommonActivatableWidgetStack;
class UHorizontalBox;
class UImage;
class UTextBlock;
class UVerticalBox;
class UOverlay;
class UWidget;

namespace FootballStyle
{
extern const FLinearColor Backdrop;  // full-screen dim
extern const FLinearColor Tile;      // a panel
extern const FLinearColor TileHi;    // a raised row
extern const FLinearColor Line;      // the thin bevel
extern const FLinearColor Accent;    // cobalt: focus, selection, headers
extern const FLinearColor Text;
extern const FLinearColor TextDim;
extern const FLinearColor Good, Warn, Bad; // stoplight (only for good / average / bad)
FSlateFontInfo Font(int32 Size, bool bBold = false);
}

// What the player can set (Settings). Volumes 0..1.
struct FFootballSettings
{
	int32 QuarterMinutes = 2;   // games you play in 3D (Rob 2026-12-03: 2 minutes); the sim's own games keep 15
	float MasterVolume = 1.f;
	float EffectsVolume = 1.f;
	float CrowdVolume = 0.8f;
	float MusicVolume = 0.5f;
	bool bPlayClock = true;     // the play clock shows and runs pre-snap
	int32 Camera = 0;           // 0 behind the QB, 1 high, 2 broadcast (the sideline)

	static FFootballSettings& Get(); // loaded once
	void Save() const;
	static const TArray<int32>& QuarterChoices();
	static FText CameraName(int32 C);
};

// A menu button: a label and (for an option) its value on the right. Gamepad and keyboard focus show the cobalt edge.
UCLASS()
class FOOTBALL_API UFootballButtonStyle : public UCommonButtonStyle
{
	GENERATED_BODY()
public:
	UFootballButtonStyle();
};

UCLASS()
class FOOTBALL_API UFootballButton : public UCommonButtonBase
{
	GENERATED_BODY()
public:
	virtual bool Initialize() override;
	void SetLabel(const FText& Label, const FText& Value = FText::GetEmpty(), const FLinearColor& ValueColour = FootballStyle::Text);
	TFunction<void()> OnPress;
	bool bOption = false; // left / right step it (the menu sends them)

protected:
	virtual void NativeOnClicked() override;
	virtual void NativeOnHovered() override;
	virtual void NativeOnUnhovered() override;
	virtual void NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent) override;
	virtual void NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent) override;
	void ShowFocus(bool bOn);

	UPROPERTY() TObjectPtr<UTextBlock> LabelText;
	UPROPERTY() TObjectPtr<UTextBlock> ValueText;
	UPROPERTY() TObjectPtr<UBorder> Edge;
	UPROPERTY() TObjectPtr<UTextBlock> LeftArrow;
	UPROPERTY() TObjectPtr<UTextBlock> RightArrow;
};

struct FFootballMenuEntry
{
	FText Label;
	TFunction<void()> OnPress;            // A / click
	TFunction<void(int32)> OnStep;        // left / right (-1 / +1): an option
	TFunction<FText()> Value;             // an option's value
	TFunction<FLinearColor()> ValueColour;
};

// A titled menu: Setup() then push it on the root's stack.
UCLASS()
class FOOTBALL_API UFootballMenu : public UCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UFootballMenu(const FObjectInitializer& Init);
	virtual bool Initialize() override;
	// OnBack: B / Esc (null: B does nothing - the main menu). bOverGame: a lighter dim, the panel at the centre.
	void Setup(const FText& Title, const FText& Subtitle, TArray<FFootballMenuEntry> Entries, TFunction<void()> OnBack, bool bOverGame);
	void Refresh(); // the options' values again
	void SetFooter(const FText& Text);

protected:
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
	virtual bool NativeOnHandleBackAction() override;
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;
	virtual FReply NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
	virtual void NativeOnActivated() override;

	TArray<FFootballMenuEntry> Entries;
	TFunction<void()> OnBack;
	UPROPERTY() TArray<TObjectPtr<UFootballButton>> Buttons;
	UPROPERTY() TObjectPtr<UBorder> Dim;
	UPROPERTY() TObjectPtr<UBorder> Panel;
	UPROPERTY() TObjectPtr<UTextBlock> TitleText;
	UPROPERTY() TObjectPtr<UTextBlock> SubtitleText;
	UPROPERTY() TObjectPtr<UTextBlock> FooterText;
	UPROPERTY() TObjectPtr<UVerticalBox> List;
	UPROPERTY() TObjectPtr<UOverlay> RootOverlay;
	int32 LastFocus = 0;
	bool bCentre = false;
};

// Halftime and the final: the score by quarter, the team box and the leading players.
struct FFootballSummaryData
{
	FText Title;                 // "HALFTIME" / "FINAL"
	FString Abbrev[2], Name[2];  // [0] home, [1] away
	FLinearColor Colour[2];
	int32 Quarters[2][5] = {};   // [side][q], [4] overtime
	int32 Score[2] = {};
	bool bOvertime = false;
	TArray<TPair<FString, TPair<FString, FString>>> TeamRows; // label, home, away
	TArray<FString> Leaders;     // "PASSING  NY  J. Smith 12/18, 164 yds, 1 TD"
	FText ButtonText;            // "Continue" / "Main menu" / "Back to the season"
	TFunction<void()> OnContinue;
	FText SecondButtonText;      // optional: "Play again"
	TFunction<void()> OnSecond;
};

UCLASS()
class FOOTBALL_API UFootballSummary : public UCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UFootballSummary(const FObjectInitializer& Init);
	virtual bool Initialize() override;
	void Setup(const FFootballSummaryData& Data);

protected:
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
	virtual bool NativeOnHandleBackAction() override;
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

	FFootballSummaryData Data;
	UPROPERTY() TObjectPtr<UVerticalBox> Body;
	UPROPERTY() TObjectPtr<UFootballButton> Continue;
	UPROPERTY() TObjectPtr<UFootballButton> Second;
};

// What the HUD shows this frame (the game director fills it).
struct FFootballHudState
{
	bool bVisible = true;
	// The score bug
	FString Abbrev[2];           // [0] home, [1] away
	FLinearColor Colour[2];
	int32 Score[2] = {};
	int32 Timeouts[2] = {};
	int32 Possession = -1;       // the side with the ball (-1 none: a kick in the air)
	FString Period;              // "1ST", "2ND", "OT"
	FString Clock;               // "1:47"
	// The down and distance ("3RD & 4", "1ST & GOAL") and where ("OPP 23"); empty hides the banner
	FString Down, Spot;
	int32 PlayClock = -1;        // seconds, -1 hidden
	bool bClockRunning = false;
	// A flag from the result: big text and a line under it, coloured by meaning (good / bad / neutral)
	FString Banner, BannerSub;
	FLinearColor BannerColour = FLinearColor::White;
	// The situation line over the field (the call, the job); the button prompts along the bottom
	FString Situation;
	FString Prompts;
	// The commentary lower third (newest last) and the injury pop-up
	TArray<FString> Ticker;
	FString Injury;
	// #90 momentum: -5..5 (+ home), 0 even
	int32 Momentum = 0;
	FString MomentumWord;
	// The stadium's video boards (stadium v2 step 3): a big moment's card ("TOUCHDOWN", "FIELD GOAL", "INTERCEPTION", "SACK",
	// "FIRST DOWN"; empty: the scoreboard), the side it's for (0 home: the boards celebrate; 1 away: a plain card, and only a
	// score), and the replay card (with the line it shows: the moment or the gain).
	FString BoardMoment;
	int32 BoardTeam = -1;
	bool bBoardReplay = false;
	FString BoardLine;
};

UCLASS()
class FOOTBALL_API UFootballHud : public UCommonUserWidget
{
	GENERATED_BODY()
public:
	virtual bool Initialize() override;
	void Show(const FFootballHudState& S);

protected:
	UPROPERTY() TObjectPtr<UOverlay> RootOverlay;
	UPROPERTY() TObjectPtr<UBorder> Bug;
	UPROPERTY() TObjectPtr<UTextBlock> AbbrevText[2];
	UPROPERTY() TObjectPtr<UTextBlock> ScoreText[2];
	UPROPERTY() TObjectPtr<UBorder> TeamChip[2];
	UPROPERTY() TObjectPtr<UTextBlock> TimeoutText[2];
	UPROPERTY() TObjectPtr<UTextBlock> BallText[2];
	UPROPERTY() TObjectPtr<UTextBlock> PeriodText;
	UPROPERTY() TObjectPtr<UTextBlock> ClockText;
	UPROPERTY() TObjectPtr<UBorder> DownBox;
	UPROPERTY() TObjectPtr<UTextBlock> DownText;
	UPROPERTY() TObjectPtr<UTextBlock> SpotText;
	UPROPERTY() TObjectPtr<UBorder> PlayClockBox;
	UPROPERTY() TObjectPtr<UTextBlock> PlayClockText;
	UPROPERTY() TObjectPtr<UBorder> BannerBox;
	UPROPERTY() TObjectPtr<UTextBlock> BannerText;
	UPROPERTY() TObjectPtr<UTextBlock> BannerSubText;
	UPROPERTY() TObjectPtr<UBorder> SituationBox;
	UPROPERTY() TObjectPtr<UTextBlock> SituationText;
	UPROPERTY() TObjectPtr<UTextBlock> PromptText;
	UPROPERTY() TObjectPtr<UBorder> TickerBox;
	UPROPERTY() TObjectPtr<UTextBlock> TickerText;
	UPROPERTY() TObjectPtr<UBorder> InjuryBox;
	UPROPERTY() TObjectPtr<UTextBlock> InjuryText;
	UPROPERTY() TObjectPtr<UTextBlock> MomentumText;
	FString LastBanner;
	double BannerSince = 0.0;
};

// The HUD and a stack of menus over it; one per world (FootballUI::Root).
UCLASS()
class FOOTBALL_API UFootballUIRoot : public UCommonUserWidget
{
	GENERATED_BODY()
public:
	virtual bool Initialize() override;
	UFootballHud* Hud() const { return HudWidget; }
	UCommonActivatableWidgetStack* Stack() const { return MenuStack; }
	bool MenuOpen() const;

protected:
	UPROPERTY() TObjectPtr<UFootballHud> HudWidget;
	UPROPERTY() TObjectPtr<UCommonActivatableWidgetStack> MenuStack;
};

// Common UI's default click and back (A / Enter, B / Esc): the rows of /Game/UI/DT_FootballInputActions (made by
// Scripts/make_ui_assets.py). Named in DefaultGame.ini's CommonInputSettings.
UCLASS()
class FOOTBALL_API UFootballUIInputData : public UCommonUIInputData
{
	GENERATED_BODY()
public:
	UFootballUIInputData();
};

namespace FootballUI
{
// The world's UI root (made and put on the viewport on first use; gone with the world).
UFootballUIRoot* Root(UWorld* World);
// Push a menu / summary on the stack; Init sets it up before it activates (and takes focus).
UFootballMenu* PushMenu(UWorld* World, TFunctionRef<void(UFootballMenu&)> Init);
UFootballSummary* PushSummary(UWorld* World, TFunctionRef<void(UFootballSummary&)> Init);
void Pop(UCommonActivatableWidget* W);
void PopAll(UWorld* World);
bool MenuOpen(UWorld* World);
// "-FootballDebugHud": the plain debug text instead of the HUD (captures).
bool DebugHud();
// A sound cue by name (step 5's sound table; nothing until it's built), and the menu music on / off.
void Sound(UWorld* World, const TCHAR* Cue);
void PlayMusic(UWorld* World, bool bOn);
// The settings menu (quarter length, volumes, the play clock, camera); saved as they change. OnClose after B.
UFootballMenu* PushSettings(UWorld* World, TFunction<void()> OnClose = nullptr);
}
