#include "FootballContactPairs.h"

#include "Animation/AnimSequence.h"
#include "UObject/UObjectGlobals.h"

namespace
{
constexpr int32 RecentKept = 3; // picks passed over in a tie while another fits as well

bool IsTackleKind(EFootballPairKind K)
{
	return K == EFootballPairKind::Tackle || K == EFootballPairKind::WrapUp || K == EFootballPairKind::ArmTackle;
}
} // namespace

void FFootballPairPicker::Load(const UDataTable* Table)
{
	Rows.Reset();
	Recent.Reset();
	if (!Table) return;
	TArray<FFootballContactPair*> All;
	Table->GetAllRows<FFootballContactPair>(TEXT("FFootballPairPicker"), All);
	// (The table's row order: stable, so picks are repeatable.)
	Offsets.Reset();
	Yaws.Reset();
	for (const FFootballContactPair* R : All)
	{
		if (!R || !R->Attacker || !R->Victim) continue;
		Rows.Add(R);
		FVector O = R->Offset;
		float Y = R->OffsetYaw;
		if (O.IsNearlyZero()) RecordedOffset(*R, O, Y);
		Offsets.Add(O);
		Yaws.Add(Y);
	}
}

void FFootballPairPicker::RecordedOffset(const FFootballContactPair& Row, FVector& Offset, float& Yaw)
{
	Offset = FVector::ZeroVector;
	Yaw = 0.f;
	if (!Row.Attacker || !Row.Victim) return;
	auto RootAt = [&](const UAnimSequence* Clip) {
		FTransform T;
		Clip->GetBoneTransform(T, FSkeletonPoseBoneIndex(0), double(FMath::Min(Row.ContactTime, Clip->GetPlayLength())), false);
		return T;
	};
	const FTransform A = RootAt(Row.Attacker), V = RootAt(Row.Victim);
	// The mannequin faces its +Y: the victim's front is +Y in his root's frame, his right -X... (UE mesh space). Turn it
	// into the actor's frame (X front, Y right): actor = (mesh Y, -mesh X).
	const FTransform Rel = A.GetRelativeTransform(V);
	const FVector M = Rel.GetLocation();
	Offset = FVector(M.Y, -M.X, 0.0);
	Yaw = float(Rel.Rotator().Yaw);
}

FFootballPairPicker& FFootballPairPicker::Get()
{
	static FFootballPairPicker Picker;
	static bool bLoaded = false;
	if (!bLoaded)
	{
		bLoaded = true;
		if (UDataTable* T = LoadObject<UDataTable>(nullptr, TEXT("/Game/Animation/Contact/DT_ContactPairs.DT_ContactPairs")))
		{
			T->AddToRoot(); // the rows are read for the whole run
			Picker.Load(T);
		}
		UE_LOG(LogTemp, Log, TEXT("Football pairs: %d rows"), Picker.Rows.Num());
	}
	return Picker;
}

int32 FFootballPairPicker::Score(const FFootballContactPair& Row, const FFootballPairFacts& F)
{
	int32 S = 0;
	// The kind: a tackle takes any tackle row (a wrap-up row asks for a wrap, an arm-tackle row for an arm tackle).
	if (IsTackleKind(F.Kind))
	{
		if (!IsTackleKind(Row.Kind)) return -1;
		const bool bWrapped = F.Result == EFootballPairResult::Wrap || F.Result == EFootballPairResult::BigHit || F.Result == EFootballPairResult::Gang;
		if (Row.Kind == EFootballPairKind::WrapUp) { if (!bWrapped) return -1; S += 2; }
		if (Row.Kind == EFootballPairKind::ArmTackle) { if (F.Result != EFootballPairResult::ArmTackle) return -1; S += 2; }
	}
	else if (Row.Kind != F.Kind)
	{
		return -1;
	}
	// Where the attacker comes from: must agree (a row may say any).
	if (Row.Direction != EFootballPairDirection::Any)
	{
		if (Row.Direction != F.Direction) return -1;
		S += 4;
	}
	if (Row.MinSpeed > 0.f || Row.MaxSpeed > 0.f)
	{
		if (F.Speed < Row.MinSpeed || (Row.MaxSpeed > 0.f && F.Speed > Row.MaxSpeed)) return -1;
		S += 1;
	}
	if (Row.Result != EFootballPairResult::Any)
	{
		if (Row.Result != F.Result) return -1;
		S += 2;
	}
	if (Row.Move != EFootballPairMove::Any)
	{
		if (Row.Move != F.Move) return -1;
		S += 2;
	}
	if (Row.Size != EFootballPairSize::Any)
	{
		if (Row.Size != F.Size) return -1;
		S += 1;
	}
	return S;
}

const FFootballContactPair* FFootballPairPicker::Pick(const FFootballPairFacts& Facts, FVector& Offset, float& OffsetYaw, bool bCommit,
													   TFunction<bool(const FVector&, float)> Fits)
{
	// (Review) -FootballPairOnly=<text>: tackles play only the rows whose victim clip's name holds the text (e.g. BigHit,
	// _Mirror_, relaxed for the originals), to film each version on its own.
	static const FString Only = [] { FString O; FParse::Value(FCommandLine::Get(), TEXT("FootballPairOnly="), O); return O; }();
	int32 Best = -1;
	TArray<const FFootballContactPair*, TInlineAllocator<16>> Tied;
	for (int32 i = 0; i < Rows.Num(); ++i)
	{
		const FFootballContactPair* R = Rows[i];
		if (!Only.IsEmpty() && IsTackleKind(R->Kind) && !R->Victim->GetName().Contains(Only)) continue;
		int32 S = Score(*R, Facts);
		if (!Only.IsEmpty() && S < 0 && IsTackleKind(R->Kind) && IsTackleKind(Facts.Kind))
		{
			// (forced: whatever the result, so long as the side agrees)
			FFootballPairFacts Any = Facts;
			Any.Result = R->Result == EFootballPairResult::Any ? Facts.Result : R->Result;
			S = Score(*R, Any);
		}
		if (S < 0 || S < Best) continue;
		if (Fits && !Fits(Offsets[i], Yaws[i])) continue;
		if (S > Best)
		{
			Best = S;
			Tied.Reset();
		}
		Tied.Add(R);
	}
	if (Tied.IsEmpty()) return nullptr;
	// A tie: chance decides, passing over the last few picks while another fits as well.
	TArray<const FFootballContactPair*, TInlineAllocator<16>> Fresh;
	for (const FFootballContactPair* R : Tied)
		if (!Recent.Contains(R)) Fresh.Add(R);
	const auto& From = Fresh.IsEmpty() ? Tied : Fresh;
	FRandomStream Look = Stream;
	FRandomStream& S = bCommit ? Stream : Look;
	const FFootballContactPair* Chosen = From[From.Num() > 1 ? S.RandRange(0, From.Num() - 1) : 0];
	if (bCommit)
	{
		Recent.Remove(Chosen);
		Recent.Add(Chosen);
		if (Recent.Num() > RecentKept) Recent.RemoveAt(0);
	}
	const int32 I = Rows.IndexOfByKey(Chosen);
	Offset = Offsets[I];
	OffsetYaw = Yaws[I];
	return Chosen;
}
