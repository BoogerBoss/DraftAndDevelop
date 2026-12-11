#pragma once

// The snap report (contact design step 1): every drawn body against the sim's man, every frame. A snap is the drawn body
// moving or turning in one frame far more than the sim moved him (over 1 ft or 45 degrees beyond it, at 60 fps); a whip
// is a fast turn (120 degrees inside 0.15 s, faster than any man turns on his own). Each is put down to what was going on:
// contact, the whistle, a fall's start, a get-up's start, the slide, the huddle break, a pose-only swap (the clip jumped,
// the mesh didn't), or other - and the new snap's teleport, the one jump allowed, counted apart. A line per event
// ("Football snap at"), a line per play ("Football snap play"), running totals in it. -FootballSnapOverlay draws each sim
// capsule (green; red when the drawn body is more than 2 ft off it) and a line to the drawn pelvis.

#include "CoreMinimal.h"
#include "DrawDebugHelpers.h"
#include "FootballPlayerVisual.h"

struct FFootballSnapReport
{
	enum EKind : uint8 { Contact, Whistle, FallStart, GetUp, Slide, Huddle, Pose, Other, NewPlay, NumKinds };
	static const TCHAR* Name(int32 K)
	{
		static const TCHAR* N[] = {TEXT("contact"), TEXT("whistle"), TEXT("fall"), TEXT("getup"), TEXT("slide"), TEXT("huddle"),
								   TEXT("pose"), TEXT("other"), TEXT("newplay")};
		return N[K];
	}
	// What the director knows about the frame being drawn.
	struct FFrame
	{
		bool bLive = false, bWhistle = false, bBreak = false;
	};

	static bool Overlay()
	{
		static const bool b = FParse::Param(FCommandLine::Get(), TEXT("FootballSnapOverlay"));
		return b;
	}

	int32 Num() const { return Bodies.Num(); }
	void Reset(int32 Num)
	{
		Bodies.SetNum(Num);
		for (FBody& B : Bodies) B = FBody();
	}

	// Before the frame's placing: what the last frame drew, against what the sim had him doing over it.
	void Measure(int32 i, const AFootballPlayerVisual* V, const FFrame& F, bool bLinked, float Dt)
	{
		if (!Bodies.IsValidIndex(i) || !V || Dt <= 0.f) return;
		FBody& B = Bodies[i];
		FVector At;
		float Yaw;
		if (!V->DrawnBody(At, Yaw)) return;
		const FVector MeshAt = V->DrawnMesh();
		const uint8 Kind = V->ActionKind();
		const bool bRag = V->IsRagdolled();
		const bool bContact = bLinked || V->InPair() || V->ContactShow() > 0.5f;
		// The frame's own flags, kept a few frames: a snap's cause can land a frame before its picture.
		B.Recent[0] = (B.Recent[0] << 1) | uint8(bRag && !B.bRagWas);
		B.Recent[1] = (B.Recent[1] << 1) | uint8(Kind == GetUpKind && B.KindWas != GetUpKind);
		B.Recent[2] = (B.Recent[2] << 1) | uint8(Kind == SlideKind || B.KindWas == SlideKind);
		B.Recent[3] = (B.Recent[3] << 1) | uint8(F.bWhistle && !B.bWhistleWas);
		B.Recent[4] = (B.Recent[4] << 1) | uint8(F.bBreak);
		B.Recent[5] = (B.Recent[5] << 1) | uint8(bContact);
		if (B.bHas && B.bSimHas2)
		{
			const FVector SimMove = B.Sim - B.Sim2;
			const float SimTurn = FRotator::NormalizeAxis(B.SimYaw - B.SimYaw2);
			const FVector Move = At - B.At;
			const float Turn = FRotator::NormalizeAxis(Yaw - B.Yaw);
			const float Off = float(FVector::Dist2D(Move, SimMove));
			const float Spin = FMath::Abs(FRotator::NormalizeAxis(Turn - SimTurn));
			const float Scale = Dt * 60.f;
			const bool bNewPlay = SimMove.Size2D() > 300.f;
			if (Off > 30.f * Scale || Spin > 45.f * Scale)
			{
				// Pose-only: the mesh followed the sim (or barely moved) while the clip's pelvis jumped.
				const bool bPose = FVector::Dist2D(MeshAt - B.MeshAt, SimMove) < 10.f * Scale && !bRag && !B.bRagWas;
				const int32 K = bNewPlay ? NewPlay : Classify(B, bPose);
				++Snaps[K];
				++PlaySnaps[K];
				UE_LOG(LogTemp, Display, TEXT("Football snap at %llu P%d: %s %.0f in, %.0f deg (sim %.0f in, %.0f deg)"), uint64(GFrameCounter), i,
					   Name(K), Off / 2.54f, Spin, SimMove.Size2D() / 2.54f, FMath::Abs(SimTurn));
			}
			// The whip: unwrapped turn over the last 0.15 s.
			B.TurnSum += Turn;
			B.SimSum += SimTurn;
			B.Hist.Add({B.Time, B.TurnSum, B.SimSum});
			B.Time += Dt;
			while (B.Hist.Num() > 1 && B.Time - B.Hist[0].T > 0.15f + 1e-3f) B.Hist.RemoveAt(0);
			if (!bNewPlay && B.WhipLeft <= 0.f && B.Hist.Num() > 1 && FMath::Abs(B.TurnSum - B.Hist[0].Sum) >= 120.f)
			{
				const int32 K = Classify(B, false);
				const float Drawn = FMath::Abs(B.TurnSum - B.Hist[0].Sum), Sim = FMath::Abs(B.SimSum - B.Hist[0].Sim);
				++Whips[K];
				++PlayWhips[K];
				if (Sim < 0.5f * Drawn) { ++DrawnOnly; ++PlayDrawnOnly; } // the sim didn't turn him that fast: the picture did
				B.WhipLeft = 0.4f; // one whip per turn
				UE_LOG(LogTemp, Display, TEXT("Football whip at %llu P%d: %s %.0f deg in %.2f s (sim %.0f deg)"), uint64(GFrameCounter), i, Name(K),
					   Drawn, B.Time - B.Hist[0].T, Sim);
			}
			B.WhipLeft -= Dt;
			if (bNewPlay) { B.Hist.Reset(); B.TurnSum = B.SimSum = 0.f; }
			// How far the drawn body is off the sim's man, outside contact, falls and the ground (the follower's budget).
			const float Away = float(FVector::Dist2D(At, B.Sim));
			if (!bRag && Kind == 0 && !bContact && !bNewPlay && F.bLive) PlayFarOff = FMath::Max(PlayFarOff, Away);
			if (Overlay() && GWorld)
			{
				const FVector Foot(B.Sim.X, B.Sim.Y, B.Sim.Z + 95.f);
				DrawDebugCapsule(V->GetWorld(), Foot, 95.f, 30.f, FQuat::Identity, Away > 61.f ? FColor::Red : FColor::Green, false, -1.f, 0, 1.5f);
				DrawDebugLine(V->GetWorld(), Foot, At, FColor::Yellow, false, -1.f, 0, 1.f);
			}
		}
		B.At = At;
		B.Yaw = Yaw;
		B.MeshAt = MeshAt;
		B.bHas = true;
		B.bRagWas = bRag;
		B.KindWas = Kind;
		B.bWhistleWas = F.bWhistle;
	}

	// After the frame's sim pose is known (what this frame will draw).
	void NoteSim(int32 i, const FVector& Location, float Yaw)
	{
		if (!Bodies.IsValidIndex(i)) return;
		FBody& B = Bodies[i];
		B.Sim2 = B.Sim;
		B.SimYaw2 = B.SimYaw;
		B.bSimHas2 = B.bSimHas;
		B.Sim = Location;
		B.SimYaw = Yaw;
		B.bSimHas = true;
	}

	void NoteContact() { ++Contacts; ++PlayContacts; }

	// A play's end: its counts, and the game's so far.
	void PlayDone(int32 Play)
	{
		auto Line = [](const int32 (&N)[NumKinds]) {
			FString S;
			for (int32 K = 0; K < NumKinds; ++K) S += FString::Printf(TEXT(" %s %d"), Name(K), N[K]);
			return S;
		};
		UE_LOG(LogTemp, Display, TEXT("Football snap play %d: contacts %d, farthest off the sim outside contact %.0f in; snaps%s; whips%s (drawn-only %d)"), Play,
			   PlayContacts, PlayFarOff / 2.54f, *Line(PlaySnaps), *Line(PlayWhips), PlayDrawnOnly);
		UE_LOG(LogTemp, Display, TEXT("Football snap game: contacts %d; snaps%s; whips%s (drawn-only %d)"), Contacts, *Line(Snaps), *Line(Whips), DrawnOnly);
		PlayDrawnOnly = 0;
		FMemory::Memzero(PlaySnaps);
		FMemory::Memzero(PlayWhips);
		PlayContacts = 0;
		PlayFarOff = 0.f;
	}

private:
	static constexpr uint8 GetUpKind = 2, SlideKind = 3; // AFootballPlayerVisual::EAction (None, Fall, GetUp, Slide...)
	struct FTurn { float T, Sum, Sim; };
	struct FBody
	{
		FVector At = FVector::ZeroVector, MeshAt = FVector::ZeroVector, Sim = FVector::ZeroVector, Sim2 = FVector::ZeroVector;
		float Yaw = 0.f, SimYaw = 0.f, SimYaw2 = 0.f;
		bool bHas = false, bSimHas = false, bSimHas2 = false, bRagWas = false, bWhistleWas = false;
		uint8 KindWas = 0;
		uint8 Recent[6] = {};
		TArray<FTurn> Hist;
		float Time = 0.f, TurnSum = 0.f, SimSum = 0.f, WhipLeft = 0.f;
	};
	static int32 Classify(const FBody& B, bool bPose)
	{
		constexpr uint8 W = 0x7; // the last three frames
		if (B.Recent[0] & W) return FallStart;
		if (B.Recent[1] & W) return GetUp;
		if (B.Recent[2] & W) return Slide;
		if (B.Recent[3] & W) return Whistle;
		if (B.Recent[4] & 1) return Huddle;
		if (B.Recent[5] & W) return Contact;
		return bPose ? Pose : Other;
	}
	TArray<FBody> Bodies;
	int32 Snaps[NumKinds] = {}, Whips[NumKinds] = {}, PlaySnaps[NumKinds] = {}, PlayWhips[NumKinds] = {};
	int32 Contacts = 0, PlayContacts = 0, DrawnOnly = 0, PlayDrawnOnly = 0;
	float PlayFarOff = 0.f;
};
