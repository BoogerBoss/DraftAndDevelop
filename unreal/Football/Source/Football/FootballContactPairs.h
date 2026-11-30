#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Math/RandomStream.h"
#include "FootballContactPairs.generated.h"

class UAnimSequence;

// Paired contact animations (docs/handoffs/animation-review.md, "Paired contact"): one row per recorded pair, the
// attacker's half (_A) and the victim's half (_V) of the same moment. Rob adds a pair by importing the two clips and
// adding a row to DT_ContactPairs (Content/Animation/Contact); no code. Presentation only: the sim has already decided
// who goes down, where and how; the table only picks which recording shows it.

UENUM(BlueprintType)
enum class EFootballPairKind : uint8
{
	Tackle,
	Shove,
	WrapUp,
	ArmTackle,
	Block,
};

// Where the attacker comes from, seen by the victim (the victim's clip name: F = hit from the front).
UENUM(BlueprintType)
enum class EFootballPairDirection : uint8
{
	Front,
	Back,
	Left,
	Right,
	Any,
};

// How the sim says the tackle went (its ContactStats for the play, at the moment he went down).
UENUM(BlueprintType)
enum class EFootballPairResult : uint8
{
	Any,
	Wrap,      // a solid wrap brought him down
	ArmTackle, // only arm tackles: a weak grip, dragged down
	BigHit,    // a big hit (high closing speed on a wrap)
	Gang,      // two or more holding him as he went down
	AfterBreak // he tore out of a grip earlier in the play
};

// The carrier's move at the time (fsim::CarrierMove), or any.
UENUM(BlueprintType)
enum class EFootballPairMove : uint8
{
	Any,
	None,
	Juke,
	Spin,
	StiffArm,
	Truck,
	Dive,
};

// The attacker's weight against the victim's (the sim's body masses; within 10%: even).
UENUM(BlueprintType)
enum class EFootballPairSize : uint8
{
	Any,
	AttackerBigger,
	Even,
	VictimBigger,
};

USTRUCT(BlueprintType)
struct FFootballContactPair : public FTableRowBase
{
	GENERATED_BODY()

	// The attacker's half (the tackler, the man shoving), e.g. Tackle_WrapUp_Front_01_A.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pair")
	TObjectPtr<UAnimSequence> Attacker = nullptr;
	// The victim's half (the ball carrier, the man knocked over), e.g. Tackle_WrapUp_Front_01_V.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pair")
	TObjectPtr<UAnimSequence> Victim = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pair")
	EFootballPairKind Kind = EFootballPairKind::Tackle;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pair")
	EFootballPairDirection Direction = EFootballPairDirection::Front;
	// Seconds into the clips where the hit lands (both clips share the timeline). Find it by scrubbing the _V clip to
	// the frame the victim is first knocked back.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pair", meta = (ClampMin = "0"))
	float ContactTime = 0.8f;
	// Seconds into the clips where the victim is past saving (the ragdoll takes over from here). 0: ContactTime + 0.55.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pair", meta = (ClampMin = "0"))
	float EndTime = 0.f;
	// Whether the attacker goes down with him (a tackle: yes; a shove: no, he only plays it to the hit and back out).
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pair")
	bool bAttackerGoesDown = true;

	// Picking (the sim's facts). Leave at Any / 0 to fit everything.
	// The victim's speed at contact, m/s (0 max: no limit).
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Picking", meta = (ClampMin = "0"))
	float MinSpeed = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Picking", meta = (ClampMin = "0"))
	float MaxSpeed = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Picking")
	EFootballPairResult Result = EFootballPairResult::Any;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Picking")
	EFootballPairMove Move = EFootballPairMove::Any;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Picking")
	EFootballPairSize Size = EFootballPairSize::Any;

	// Lining up (filled in automatically from the clips when left at zero): where the attacker's root stands from the
	// victim's at ContactTime, in the victim's frame (cm; X his front, Y his right), and which way he faces (degrees,
	// relative to the victim's facing).
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lining up")
	FVector Offset = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lining up")
	float OffsetYaw = 0.f;
};

// What the sim says about one contact (read only, at the moment it happens).
struct FFootballPairFacts
{
	EFootballPairKind Kind = EFootballPairKind::Tackle;
	EFootballPairDirection Direction = EFootballPairDirection::Front;
	float Speed = 0.f; // m/s, the victim
	EFootballPairResult Result = EFootballPairResult::Any;
	EFootballPairMove Move = EFootballPairMove::None;
	EFootballPairSize Size = EFootballPairSize::Even;
};

// Picks the row that fits the sim's facts best: rows whose stated facts disagree are out; each stated fact that agrees
// scores. Chance only breaks a tie among equal best fits, and passes over the last few picks while it can. The stream is
// seeded per game, so a replay picks the same pairs.
class FFootballPairPicker
{
public:
	void Load(const UDataTable* Table);
	void Seed(int32 InSeed) { Stream.Initialize(InSeed); }
	bool IsEmpty() const { return Rows.IsEmpty(); }
	// The chosen pair, or null (nothing fits: the unpaired clips play). Offset / OffsetYaw: the row's lining up (from
	// the clips when the row leaves it at zero).
	// bCommit false: a look only (the chance and the recent picks untouched; the same call committed picks the same row).
	// Fits (optional): only rows whose line-up (Offset, OffsetYaw) passes it are considered - a mirrored tackle puts
	// the tackler on the other shoulder, so of a row and its mirror only the one on his side can be lined up.
	const FFootballContactPair* Pick(const FFootballPairFacts& Facts, FVector& Offset, float& OffsetYaw, bool bCommit = true,
									 TFunction<bool(const FVector&, float)> Fits = nullptr);
	// The attacker's root from the victim's at ContactTime in the recording (victim's frame; X front, Y right).
	static void RecordedOffset(const FFootballContactPair& Row, FVector& Offset, float& Yaw);
	// The game's table (Content/Animation/Contact/DT_ContactPairs), loaded once.
	static FFootballPairPicker& Get();
	static int32 Score(const FFootballContactPair& Row, const FFootballPairFacts& Facts); // -1: doesn't fit

private:
	TArray<const FFootballContactPair*> Rows;
	TArray<FVector> Offsets;
	TArray<float> Yaws;
	TArray<const FFootballContactPair*> Recent; // the last few picks, newest last
	FRandomStream Stream{12345};
};
