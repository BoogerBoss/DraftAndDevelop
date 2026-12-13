#include "FootballUniforms.h"

#include "Dom/JsonObject.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

namespace
{
struct FTeamSets
{
	bool bValid = false;
	FUniformKit Sets[3];   // home, away, alternate
};

// A colour word (README): primary / secondary / white / black / #rrggbb; "none" (or missing) clears bHas.
FLinearColor Colour(const FFootballTeamInfo& T, const FString& Word, bool* bHas = nullptr, const FLinearColor& Fallback = FLinearColor::White)
{
	if (bHas) *bHas = true;
	const FString W = Word.ToLower();
	if (W == TEXT("primary")) return T.Primary;
	if (W == TEXT("secondary")) return T.Secondary;
	if (W == TEXT("white")) return FootballTeams::RoadWhite;
	if (W == TEXT("black")) return FLinearColor(0.012f, 0.012f, 0.014f);
	if (W.StartsWith(TEXT("#"))) return FootballTeams::FromHex(W, Fallback);
	if (bHas) *bHas = false;
	return Fallback;
}

int32 Index(const FString& Word, std::initializer_list<const TCHAR*> Names, int32 Fallback)
{
	int32 I = 0;
	for (const TCHAR* N : Names)
	{
		if (Word.Equals(N, ESearchCase::IgnoreCase)) return I;
		++I;
	}
	return Fallback;
}

FUniformKit ReadSet(const FFootballTeamInfo& T, const TSharedPtr<FJsonObject>& O, int32 Font)
{
	FUniformKit K;
	if (!O.IsValid()) return K;
	auto Str = [&](const TSharedPtr<FJsonObject>& J, const TCHAR* F) { FString S; if (J.IsValid()) J->TryGetStringField(F, S); return S; };
	K.bValid = true;
	K.Font = Font;
	K.Jersey = Colour(T, Str(O, TEXT("jersey")), nullptr, T.Primary);
	K.Numbers = Colour(T, Str(O, TEXT("numbers")), nullptr, T.Secondary);
	K.Outline = Colour(T, Str(O, TEXT("outline")), &K.bOutline);
	K.Pants = Colour(T, Str(O, TEXT("pants")), nullptr, T.Secondary);
	K.PantsStripe = Colour(T, Str(O, TEXT("pantsStripe")), &K.bPantsStripe);
	K.Socks = Colour(T, Str(O, TEXT("socks")), nullptr, K.Jersey);
	K.SockStripe = Colour(T, Str(O, TEXT("sockStripe")), &K.bSockStripe);
	const TSharedPtr<FJsonObject>* Sl = nullptr;
	if (O->TryGetObjectField(TEXT("sleeves"), Sl))
	{
		K.SleeveStyle = Index(Str(*Sl, TEXT("style")), {TEXT("none"), TEXT("single"), TEXT("double"), TEXT("triple"), TEXT("tv"), TEXT("sash"), TEXT("fade")}, 0);
		K.Sleeve = Colour(T, Str(*Sl, TEXT("colour")), nullptr, K.Numbers);
		K.Sleeve2 = Colour(T, Str(*Sl, TEXT("colour2")), nullptr, K.Sleeve);
	}
	K.Collar = Colour(T, Str(O, TEXT("collar")), nullptr, K.Numbers);
	K.Nameplate = Colour(T, Str(O, TEXT("nameplate")), &K.bNameplate, FLinearColor::Black);
	const TSharedPtr<FJsonObject>* H = nullptr;
	if (O->TryGetObjectField(TEXT("helmet"), H))
	{
		K.Shell = Colour(T, Str(*H, TEXT("shell")), nullptr, T.Primary);
		K.Facemask = Colour(T, Str(*H, TEXT("facemask")), nullptr, T.Secondary);
		K.HelmetStripe = Colour(T, Str(*H, TEXT("stripeColour")), nullptr, K.Facemask);
		K.HelmetStripeStyle = Index(Str(*H, TEXT("stripe")), {TEXT("none"), TEXT("single"), TEXT("double"), TEXT("wide")}, 1);
		bool bLogo = true;
		(*H)->TryGetBoolField(TEXT("logo"), bLogo);
		K.bLogo = bLogo;
		K.Finish = Index(Str(*H, TEXT("finish")), {TEXT("gloss"), TEXT("matte"), TEXT("chrome")}, 0);
	}
	else
	{
		K.Shell = T.Primary;
		K.Facemask = K.HelmetStripe = T.Secondary;
	}
	return K;
}

// Each team's file, read once (keyed by slot and colours: a renamed or recoloured team reads again).
const FTeamSets& Load(const FFootballTeamInfo& T)
{
	static TMap<FString, FTeamSets> Cache;
	const FString Key = T.Id + T.Primary.ToString() + T.Secondary.ToString();
	if (const FTeamSets* Found = Cache.Find(Key)) return *Found;
	FTeamSets S;
	if (const TSharedPtr<FJsonObject> O = FootballTeams::ReadData(FString::Printf(TEXT("uniforms/%s.json"), *T.Id)))
	{
		FString F;
		O->TryGetStringField(TEXT("font"), F);
		const int32 Font = Index(F, {TEXT("block"), TEXT("condensed"), TEXT("serif"), TEXT("modern")}, 0);
		const TCHAR* Names[3] = {TEXT("home"), TEXT("away"), TEXT("alternate")};
		for (int32 I = 0; I < 3; ++I)
		{
			const TSharedPtr<FJsonObject>* Set = nullptr;
			if (O->TryGetObjectField(Names[I], Set)) S.Sets[I] = ReadSet(T, *Set, Font);
		}
		S.bValid = S.Sets[0].bValid && S.Sets[1].bValid;
		if (!S.Sets[2].bValid) S.Sets[2] = S.Sets[0];
	}
	return Cache.Add(Key, S);
}

// How far apart two jerseys read on the field: brightness counts double (a dark and a light jersey always part).
float Apart(const FLinearColor& A, const FLinearColor& B)
{
	const FLinearColor Sa = A.ToFColorSRGB().ReinterpretAsLinear(), Sb = B.ToFColorSRGB().ReinterpretAsLinear();
	const float L = FMath::Abs(Sa.GetLuminance() - Sb.GetLuminance());
	const float C = FMath::Sqrt(FMath::Square(Sa.R - Sb.R) + FMath::Square(Sa.G - Sb.G) + FMath::Square(Sa.B - Sb.B));
	return 2.f * L + C;
}
}

FUniformKit FootballUniforms::Set(const FFootballTeamInfo& Team, int32 I)
{
	const FTeamSets& S = Load(Team);
	return S.bValid ? S.Sets[FMath::Clamp(I, 0, 2)] : FUniformKit();
}

void FootballUniforms::Pick(const FFootballTeamInfo& Home, const FFootballTeamInfo& Away, int64 Seed, FUniformKit& OutHome, FUniformKit& OutAway)
{
	const FTeamSets& H = Load(Home);
	const FTeamSets& A = Load(Away);
	// The alternate about one game in eight: from the seed and the home team, so one seed doesn't put every home side in it.
	const uint64 Mix = (uint64(Seed) ^ (uint64(GetTypeHash(Home.Id)) << 17)) * 0x9E3779B97F4A7C15ull;
	int32 HomeSet = (Mix >> 40) % 8 == 3 ? 2 : 0;
	FString Force;
	if (FParse::Value(FCommandLine::Get(), TEXT("FootballUniform="), Force))
		HomeSet = FMath::Max(0, Index(Force, {TEXT("home"), TEXT("away"), TEXT("alternate")}, 0));
	OutHome = H.bValid ? H.Sets[HomeSet] : FUniformKit();
	OutAway = FUniformKit();
	if (!A.bValid) return;
	OutAway = A.Sets[1];
	// Too close to the home jersey (or the home side has no file: its old jersey, its primary): the road set that parts most.
	const FLinearColor HomeJersey = OutHome.bValid ? OutHome.Jersey : Home.Primary;
	if (Apart(OutAway.Jersey, HomeJersey) < 0.35f)
	{
		float Best = -1.f;
		for (int32 I : {1, 0, 2})
			if (A.Sets[I].bValid && Apart(A.Sets[I].Jersey, HomeJersey) > Best)
			{
				Best = Apart(A.Sets[I].Jersey, HomeJersey);
				OutAway = A.Sets[I];
			}
	}
}
