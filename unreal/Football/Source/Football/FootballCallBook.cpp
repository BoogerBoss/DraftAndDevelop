#include "FootballCallBook.h"

#include "footballsim/playbook.h"

namespace
{
const FLinearColor RouteColour(1.f, 0.86f, 0.25f);   // routes: gold
const FLinearColor RunColour(1.f, 0.45f, 0.2f);      // the run's path
const FLinearColor BlockColour(0.85f, 0.88f, 0.95f); // blocks
const FLinearColor OffColour(0.92f, 0.94f, 1.f);
const FLinearColor DimOff(0.7f, 0.74f, 0.8f, 0.55f);
const FLinearColor DefColour(1.f, 0.42f, 0.38f);
const FLinearColor DeepZone(0.35f, 0.65f, 1.f);
const FLinearColor UnderZone(1.f, 0.85f, 0.3f);
const FLinearColor ManColour(0.95f, 0.95f, 0.95f, 0.85f);
const FLinearColor BlitzColour(1.f, 0.3f, 0.25f);
const TCHAR* const Buttons[5] = {TEXT("A"), TEXT("B"), TEXT("X"), TEXT("Y"), TEXT("RB")};

constexpr double kYdPerM = 1.0936;

// The five linemen across (yards; + left) - the sim's spots in metres.
double OlY(int32 i) { return double(fsim::Scalar(2.8) - fsim::Scalar(1.4) * i) * kYdPerM; }

void AddLine(FFootballDiagram& D, TArray<FVector2D> P, const FLinearColor& C, float W, bool bArrow, bool bDashed = false, bool bBlock = false, bool bClosed = false)
{
	FFootballDiagramLine L;
	L.Points = MoveTemp(P);
	L.Colour = C;
	L.Thickness = W;
	L.bArrow = bArrow;
	L.bDashed = bDashed;
	L.bBlock = bBlock;
	L.bClosed = bClosed;
	D.Lines.Add(MoveTemp(L));
}

void AddDot(FFootballDiagram& D, FVector2D At, const FLinearColor& C, bool bSquare, const FString& Label = FString(), bool bCross = false)
{
	FFootballDiagramDot Dot;
	Dot.At = At;
	Dot.Colour = C;
	Dot.bSquare = bSquare;
	Dot.bCross = bCross;
	Dot.Label = Label;
	D.Dots.Add(Dot);
}

void AddZone(FFootballDiagram& D, FVector2D From, FVector2D Centre, double Rx, double Ry, const FLinearColor& C)
{
	AddLine(D, {From, Centre}, C * FLinearColor(1, 1, 1, 0.7f), 1.5f, false);
	TArray<FVector2D> Ring;
	for (int32 k = 0; k < 20; ++k)
	{
		const double A = 2.0 * PI * k / 20.0;
		Ring.Add(Centre + FVector2D(FMath::Sin(A) * Ry, FMath::Cos(A) * Rx));
	}
	AddLine(D, MoveTemp(Ring), C, 1.5f, false, false, false, true);
}

// The line and the QB (shotgun, 5 yards deep).
void AddLine5(FFootballDiagram& D, double QbDepth)
{
	for (int32 i = 0; i < 5; ++i) AddDot(D, FVector2D(-0.4, OlY(i)), OffColour, i == 2);
	AddDot(D, FVector2D(QbDepth, 0.0), OffColour, false); // the QB (unlabelled: the back stands beside him)
}

// Which way is "outward" for a slot (route shapes are in (downfield, outward)).
double Outward(int32 Slot, const FVector2D& Spot)
{
	if (Slot <= 1) return 1.0;
	if (Slot <= 3) return -1.0;
	return Spot.Y >= 0.0 ? 1.0 : -1.0;
}

TArray<FVector2D> RouteFrom(const FVector2D& Spot, fsim::Route R, double Out, double Depth)
{
	TArray<FVector2D> P{Spot};
	for (const fsim::Vec2& V : fsim::route_path(R, fsim::Scalar(Depth))) // the play's depth (Routes Bible: the card draws it)
	{
		// (Kept on the field: a deep route stops at the card's top, a wide one at the sideline.)
		const FVector2D Q(Spot.X + double(V.x), FMath::Clamp(Spot.Y + double(V.y) * Out, -26.0, 26.0));
		P.Add(FVector2D(FMath::Min(Q.X, 21.0), Q.Y));
	}
	return P;
}

FString Shorten(const FString& S, int32 N)
{
	return S.Len() <= N ? S : S.Left(N - 3) + TEXT("...");
}

FString KindOf(const fsim::PassConcept& C)
{
	for (fsim::Route R : C.routes)
		if (R == fsim::Route::Screen || R == fsim::Route::Bubble) return TEXT("Screen");
	if (C.fake > 0 || C.boot) return TEXT("PA");
	if (C.drop == fsim::Drop::Quick) return TEXT("Quick");
	return TEXT("Dropback");
}

FFootballDiagram PassDiagram(const fsim::PassConcept& C, const fsim::PlayInfo& I, const fsim::Formation& F)
{
	FFootballDiagram D;
	AddLine5(D, -5.0);
	// The line's pass set: a short step back each.
	for (int32 i = 0; i < 5; ++i) AddLine(D, {FVector2D(-0.4, OlY(i)), FVector2D(-1.6, OlY(i))}, BlockColour * FLinearColor(1, 1, 1, 0.6f), 1.5f, false, false, true);
	for (int32 Slot = 0; Slot < fsim::kPlaySlots; ++Slot)
	{
		const FVector2D Spot(F.spots[Slot].x, F.spots[Slot].y);
		AddDot(D, Spot, OffColour, false, Buttons[Slot]);
		int32 R = I.assignments[Slot].route;
		if (R < 0) R = int32(C.routes[Slot]);
		const fsim::Route Route = fsim::Route(R);
		if (Route == fsim::Route::Stalk)
		{
			AddLine(D, {Spot, Spot + FVector2D(2.5, 0.0)}, BlockColour, 2.f, false, false, true);
			continue;
		}
		AddLine(D, RouteFrom(Spot, Route, Outward(Slot, Spot), I.assignments[Slot].depth), RouteColour, 2.f, true);
	}
	// Play-action: the fake to the back (dashed), and a bootleg's roll-out.
	if (C.fake > 0)
	{
		const FVector2D Back(F.spots[4].x, F.spots[4].y);
		AddLine(D, {FVector2D(-5.0, 0.0), FVector2D(Back.X + 0.6, Back.Y * 0.5)}, OffColour, 1.5f, false, true);
		if (C.boot) AddLine(D, {FVector2D(-5.0, 0.0), FVector2D(-6.0, -5.5)}, OffColour, 2.f, true, true);
	}
	// Motion (#130): from his spot toward the ball, dashed.
	if (I.motion.who >= 0 && I.motion.who < fsim::kPlaySlots && !I.motion.type.empty())
	{
		const FVector2D Spot(F.spots[I.motion.who].x, F.spots[I.motion.who].y);
		AddLine(D, {Spot, FVector2D(Spot.X - 1.0, Spot.Y * 0.25)}, OffColour, 1.5f, true, true);
	}
	return D;
}

FFootballDiagram RunDiagram(const fsim::RunConcept& R, const fsim::Formation& F)
{
	FFootballDiagram D;
	AddLine5(D, -5.0);
	const double Hole = double(R.hole_y);
	const double Dir = Hole >= 0 ? 1.0 : -1.0;
	const bool bZone = R.scheme == fsim::RunScheme::InsideZone || R.scheme == fsim::RunScheme::OutsideZone;
	// The line: zone steps play-side; man and gap schemes drive ahead; pullers loop behind to the hole.
	for (int32 i = 0; i < 5; ++i)
	{
		const double Y = OlY(i);
		const bool bBackside = (Y - Hole) * Dir < -1.0;
		const bool bGuard = i == 1 || i == 3;
		const bool bPull = (R.scheme == fsim::RunScheme::Power && bGuard && bBackside) ||
						   (R.scheme == fsim::RunScheme::Counter && bBackside && (bGuard || i == 0 || i == 4)) ||
						   (R.scheme == fsim::RunScheme::Trap && bGuard && bBackside);
		if (bPull)
		{
			AddLine(D, {FVector2D(-0.4, Y), FVector2D(-1.6, Y), FVector2D(-1.6, Hole + Dir * 1.5), FVector2D(0.8, Hole + Dir * 2.0)}, BlockColour, 1.8f, true, true);
			continue;
		}
		const FVector2D To = bZone ? FVector2D(1.4, Y + Dir * 1.4) : FVector2D(1.6, Y + Dir * 0.3);
		AddLine(D, {FVector2D(-0.4, Y), To}, BlockColour, 1.8f, false, false, true);
	}
	// The receivers stalk-block.
	for (int32 Slot = 0; Slot < 4; ++Slot)
	{
		const FVector2D Spot(F.spots[Slot].x, F.spots[Slot].y);
		AddDot(D, Spot, OffColour, false, Buttons[Slot]);
		AddLine(D, {Spot, Spot + FVector2D(3.0, 0.0)}, BlockColour * FLinearColor(1, 1, 1, 0.6f), 1.5f, false, false, true);
	}
	// The back: the mesh with the QB, then the hole and on.
	const FVector2D Back(F.spots[4].x, F.spots[4].y);
	AddDot(D, Back, OffColour, false, TEXT("RB"));
	const FVector2D Mesh(-4.5, Hole * 0.3);
	AddLine(D, {Back, Mesh, FVector2D(-1.0, Hole), FVector2D(6.0, Hole + Dir * (bZone && R.scheme == fsim::RunScheme::OutsideZone ? 3.0 : 0.5))}, RunColour, 3.f, true);
	return D;
}

const TCHAR* SchemeName(fsim::RunScheme S)
{
	switch (S)
	{
	case fsim::RunScheme::InsideZone: return TEXT("Inside zone: the line steps together, the back reads the first down lineman");
	case fsim::RunScheme::OutsideZone: return TEXT("Outside zone: reach the edge, the back presses it and cuts up");
	case fsim::RunScheme::Dive: return TEXT("Dive: man blocks, straight downhill");
	case fsim::RunScheme::Power: return TEXT("Power: the backside guard pulls and leads through the hole");
	case fsim::RunScheme::Counter: return TEXT("Counter: guard kicks out the end, the tackle wraps");
	case fsim::RunScheme::Trap: return TEXT("Trap: a lineman left free and trapped by the guard");
	}
	return TEXT("");
}

int32 KindOrder(const FString& K)
{
	static const TCHAR* Order[] = {TEXT("Run"), TEXT("Quick"), TEXT("Dropback"), TEXT("PA"), TEXT("Screen")};
	for (int32 i = 0; i < 5; ++i)
		if (K == Order[i]) return i;
	return 9;
}

// ---- defence

FFootballDiagram DefenceDiagram(const FootballCallBook::FDefenceCall& Call)
{
	using fsim::Coverage;
	FFootballDiagram D;
	// The offense dimmed: a 2x2 spread.
	for (int32 i = 0; i < 5; ++i) AddDot(D, FVector2D(-0.4, OlY(i)), DimOff, i == 2);
	AddDot(D, FVector2D(-5.0, 0.0), DimOff, false);
	AddDot(D, FVector2D(-5.0, -1.5), DimOff, false);
	const FVector2D WrL(-0.5, 19), WrR(-0.5, -19), SlL(-1, 9), SlR(-1, -9), Rb(-5, -1.5);
	for (const FVector2D& W : {WrL, WrR, SlL, SlR}) AddDot(D, W, DimOff, false);
	// The eleven: four down, three backers, two corners, two safeties.
	const FVector2D De1(1, 4.2), Dt1(1, 1.2), Dt2(1, -1.2), De2(1, -4.2);
	const FVector2D Will(5, 4.5), Mike(5.5, 0), Sam(5, -4.5);
	const FVector2D CbL(6, 19), CbR(6, -19), SL(12, 9), SR(12, -9);
	for (const FVector2D& X : {De1, Dt1, Dt2, De2, Will, Mike, Sam, CbL, CbR, SL, SR}) AddDot(D, X, DefColour, false, FString(), true);
	auto Rush = [&](FVector2D From) { AddLine(D, {From, FVector2D(-3.5, From.Y * 0.35)}, BlitzColour, 2.f, true); };
	auto Man = [&](FVector2D From, FVector2D On) { AddLine(D, {From, On + FVector2D(0.8, 0)}, ManColour, 1.5f, false, true); };
	const bool bFireZone = Call.Coverage == Coverage::FireZone;
	// The rush: the front four (the fire zone drops an end), plus the blitzers.
	for (const FVector2D& X : {De1, Dt1, Dt2}) Rush(X);
	if (!bFireZone) Rush(De2);
	switch (Call.Coverage)
	{
	case Coverage::Cover0:
		Man(CbL, WrL), Man(CbR, WrR), Man(Will, SlL), Man(Sam, SlR), Man(Mike, Rb);
		Rush(SL), Rush(SR);
		break;
	case Coverage::Cover1:
		Man(CbL, WrL), Man(CbR, WrR), Man(Will, SlL), Man(Sam, SlR), Man(Mike, Rb);
		AddZone(D, SL, FVector2D(18, 0), 9, 3, DeepZone);
		if (Call.bBlitz) Rush(SR);
		else AddZone(D, SR, FVector2D(9, 0), 4, 2.2, UnderZone);
		break;
	case Coverage::Cover2:
	case Coverage::Tampa2:
		AddZone(D, CbL, FVector2D(4, 17), 5, 2.5, UnderZone), AddZone(D, CbR, FVector2D(4, -17), 5, 2.5, UnderZone);
		AddZone(D, SL, FVector2D(18, 12), 9, 3, DeepZone), AddZone(D, SR, FVector2D(18, -12), 9, 3, DeepZone);
		AddZone(D, Will, FVector2D(8, 8), 4, 2.2, UnderZone), AddZone(D, Sam, FVector2D(8, -8), 4, 2.2, UnderZone);
		if (Call.Coverage == Coverage::Tampa2) AddZone(D, Mike, FVector2D(15, 0), 4, 2.5, DeepZone);
		else AddZone(D, Mike, FVector2D(8, 0), 3.5, 2.2, UnderZone);
		break;
	case Coverage::Cover3:
	case Coverage::Cover3Match:
		AddZone(D, CbL, FVector2D(18, 17), 7, 3, DeepZone), AddZone(D, CbR, FVector2D(18, -17), 7, 3, DeepZone);
		AddZone(D, SL, FVector2D(19, 0), 7, 3, DeepZone);
		AddZone(D, SR, FVector2D(5, -15), 4.5, 2.2, UnderZone);
		AddZone(D, Will, FVector2D(6, 14), 4.5, 2.2, UnderZone), AddZone(D, Mike, FVector2D(8, 3), 4, 2.2, UnderZone),
			AddZone(D, Sam, FVector2D(8, -6), 4, 2.2, UnderZone);
		break;
	case Coverage::Cover4:
		AddZone(D, CbL, FVector2D(17, 18), 5, 3, DeepZone), AddZone(D, CbR, FVector2D(17, -18), 5, 3, DeepZone);
		AddZone(D, SL, FVector2D(17, 6), 5, 3, DeepZone), AddZone(D, SR, FVector2D(17, -6), 5, 3, DeepZone);
		AddZone(D, Will, FVector2D(5, 12), 4.5, 2.2, UnderZone), AddZone(D, Mike, FVector2D(7, 0), 4, 2.2, UnderZone),
			AddZone(D, Sam, FVector2D(5, -12), 4.5, 2.2, UnderZone);
		break;
	case Coverage::FireZone:
		Rush(Mike);
		AddZone(D, De2, FVector2D(5, -13), 4, 2.2, UnderZone);
		AddZone(D, CbL, FVector2D(18, 17), 7, 3, DeepZone), AddZone(D, CbR, FVector2D(18, -17), 7, 3, DeepZone);
		AddZone(D, SL, FVector2D(19, 0), 7, 3, DeepZone);
		AddZone(D, Will, FVector2D(6, 12), 4.5, 2.2, UnderZone), AddZone(D, SR, FVector2D(8, -3), 4, 2.2, UnderZone);
		AddLine(D, {Sam, FVector2D(5, -8)}, UnderZone, 1.5f, true);
		break;
	default: break;
	}
	return D;
}
} // namespace

TArray<FFootballCallCard> FootballCallBook::Offense()
{
	TArray<FFootballCallCard> Out;
	const fsim::PlayLibrary& Lib = fsim::play_library();
	const auto& Pass = fsim::playbook();
	const auto& Runs = fsim::run_book();
	for (int32 i = 0; i < int32(Pass.size()); ++i)
	{
		const fsim::PassConcept& C = Pass[size_t(i)];
		const fsim::Formation& F = Lib.formation_of_pass(i);
		FFootballCallCard Card;
		Card.Name = UTF8_TO_TCHAR(C.name);
		Card.Kind = KindOf(C);
		Card.Group = FString::Printf(TEXT("%s - %s"), UTF8_TO_TCHAR(F.name.c_str()), Card.Kind == TEXT("PA") ? TEXT("PLAY-ACTION") : *Card.Kind.ToUpper());
		Card.Detail = Shorten(UTF8_TO_TCHAR(C.read_text), 96);
		Card.Choice = i;
		Card.Diagram = PassDiagram(C, Lib.pass_info[size_t(i)], F);
		Out.Add(MoveTemp(Card));
	}
	for (int32 r = 0; r < int32(Runs.size()); ++r)
	{
		const fsim::RunConcept& R = Runs[size_t(r)];
		const fsim::Formation& F = Lib.formation_of_run(r);
		FFootballCallCard Card;
		Card.Name = UTF8_TO_TCHAR(R.name);
		Card.Kind = TEXT("Run");
		Card.Group = FString::Printf(TEXT("%s - RUN"), UTF8_TO_TCHAR(F.name.c_str()));
		Card.Detail = SchemeName(R.scheme);
		Card.Choice = int32(Pass.size()) + r;
		Card.Diagram = RunDiagram(R, F);
		Out.Add(MoveTemp(Card));
	}
	// Grouped: by formation, then the kind (stable: the book's order inside).
	Out.StableSort([](const FFootballCallCard& A, const FFootballCallCard& B) {
		const FString FA = A.Group.Left(A.Group.Find(TEXT(" - "))), FB = B.Group.Left(B.Group.Find(TEXT(" - ")));
		if (FA != FB) return FA < FB;
		return KindOrder(A.Kind) < KindOrder(B.Kind);
	});
	return Out;
}

TArray<FString> FootballCallBook::OffenseFilters()
{
	return {TEXT("All"), TEXT("Run"), TEXT("Quick"), TEXT("Dropback"), TEXT("PA"), TEXT("Screen")};
}

const TArray<FootballCallBook::FDefenceCall>& FootballCallBook::DefenceCalls()
{
	using fsim::Coverage;
	static const TArray<FDefenceCall> Calls = {
		{TEXT("Cover 3"), Coverage::Cover3, false, TEXT("Zone"), TEXT("SINGLE HIGH"), TEXT("Three deep, four under; the safety rotates down to the curl-flat")},
		{TEXT("Cover 1"), Coverage::Cover1, false, TEXT("Man"), TEXT("SINGLE HIGH"), TEXT("Man under, the free safety deep, a robber in the hole")},
		{TEXT("Cover 1 robber blitz"), Coverage::Cover1, true, TEXT("Blitz"), TEXT("SINGLE HIGH"), TEXT("Man under, the robber comes: five rush")},
		{TEXT("Fire zone"), Coverage::FireZone, false, TEXT("Blitz"), TEXT("SINGLE HIGH"), TEXT("Five rush (the Mike), an end drops: three under, three deep")},
		{TEXT("Cover 2"), Coverage::Cover2, false, TEXT("Zone"), TEXT("TWO HIGH"), TEXT("Two deep halves, the corners squat in the flats")},
		{TEXT("Tampa 2"), Coverage::Tampa2, false, TEXT("Zone"), TEXT("TWO HIGH"), TEXT("Cover 2 with the Mike running the deep middle")},
		{TEXT("Cover 4"), Coverage::Cover4, false, TEXT("Zone"), TEXT("TWO HIGH"), TEXT("Quarters: four deep, the safeties read #2")},
		{TEXT("Cover 0"), Coverage::Cover0, false, TEXT("Blitz"), TEXT("ZERO"), TEXT("Man everywhere, both safeties blitz: six rush, no help")},
	};
	return Calls;
}

TArray<FFootballCallCard> FootballCallBook::Defence()
{
	TArray<FFootballCallCard> Out;
	const TArray<FDefenceCall>& Calls = DefenceCalls();
	for (int32 i = 0; i < Calls.Num(); ++i)
	{
		FFootballCallCard Card;
		Card.Name = Calls[i].Name;
		Card.Kind = Calls[i].Kind;
		Card.Group = Calls[i].Shell;
		Card.Detail = Calls[i].Detail;
		Card.Choice = i;
		Card.Diagram = DefenceDiagram(Calls[i]);
		Out.Add(MoveTemp(Card));
	}
	return Out;
}

TArray<FString> FootballCallBook::DefenceFilters()
{
	return {TEXT("All"), TEXT("Man"), TEXT("Zone"), TEXT("Blitz")};
}

int32 FootballCallBook::DefenceChoiceOf(fsim::Coverage Coverage, bool bBlitz)
{
	const TArray<FDefenceCall>& Calls = DefenceCalls();
	for (int32 i = 0; i < Calls.Num(); ++i)
		if (Calls[i].Coverage == Coverage && Calls[i].bBlitz == bBlitz) return i;
	return -1;
}
