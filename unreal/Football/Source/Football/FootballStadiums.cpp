#include "FootballStadiums.h"

#include "FootballTeams.h"

#include "Dom/JsonObject.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

namespace
{
using FS = FFootballStadium;

// A colour word: "primary", "secondary", "#rrggbb"; Fallback otherwise.
FLinearColor ColourWord(const FString& W, const FS& G, const FLinearColor& Fallback)
{
	if (W.Equals(TEXT("primary"), ESearchCase::IgnoreCase)) return G.Primary;
	if (W.Equals(TEXT("secondary"), ESearchCase::IgnoreCase)) return G.Secondary;
	return FootballTeams::FromHex(W, Fallback);
}

// A seat in a team colour: dark enough to read as plastic in the sun, not a lit sign (the step 5 seats: x 0.32, + a little grey).
FLinearColor SeatShade(const FLinearColor& C) { return C * 0.32f + FLinearColor(0.02f, 0.02f, 0.02f); }

template <typename E>
E Word(const TSharedPtr<FJsonObject>& O, const TCHAR* Field, std::initializer_list<TPair<const TCHAR*, E>> Words, E Default)
{
	FString S;
	if (!O.IsValid() || !O->TryGetStringField(Field, S)) return Default;
	for (const TPair<const TCHAR*, E>& W : Words)
		if (S.Equals(W.Key, ESearchCase::IgnoreCase)) return W.Value;
	UE_LOG(LogTemp, Warning, TEXT("Football stadium: %s \"%s\" not known; using the default"), Field, *S);
	return Default;
}
} // namespace

const TCHAR* FootballStadiums::RoofName(FS::ERoof Roof)
{
	switch (Roof)
	{
	case FS::ERoof::Canopy: return TEXT("canopy");
	case FS::ERoof::Retractable: return TEXT("retractable");
	case FS::ERoof::Dome: return TEXT("dome");
	default: return TEXT("open");
	}
}

FFootballStadium FootballStadiums::Plain()
{
	return FFootballStadium();
}

FFootballStadium FootballStadiums::For(const FFootballTeamInfo& Home)
{
	FString Id = Home.Id;
	FParse::Value(FCommandLine::Get(), TEXT("FootballStadium="), Id);
	FS G;
	if (Id.Equals(TEXT("plain"), ESearchCase::IgnoreCase)) return G;
	const FFootballTeamInfo* Owner = nullptr;
	for (const FFootballTeamInfo& T : FootballTeams::All())
		if (T.Id.Equals(Id, ESearchCase::IgnoreCase)) Owner = &T;
	if (!Owner) return G; // (an unknown team: the plain ground)
	G.Slot = Owner->Id;
	G.City = Owner->City;
	G.TeamName = Owner->Name;
	G.Logo = Owner->Logo;
	G.Primary = Owner->Primary;
	G.Secondary = Owner->Secondary;
	G.EndZoneColour = G.Primary;

	// The build facts: teams.json's slot ("stadium": roof, surface, capacity) and the identity's stadium name.
	if (TSharedPtr<FJsonObject> Teams = FootballTeams::ReadData(TEXT("league/teams.json")))
	{
		const TArray<TSharedPtr<FJsonValue>>* List = nullptr;
		if (Teams->TryGetArrayField(TEXT("slots"), List))
			for (const TSharedPtr<FJsonValue>& V : *List)
			{
				const TSharedPtr<FJsonObject> O = V.IsValid() ? V->AsObject() : nullptr;
				const TSharedPtr<FJsonObject>* St = nullptr;
				if (!O.IsValid() || O->GetStringField(TEXT("id")) != G.Slot || !O->TryGetObjectField(TEXT("stadium"), St)) continue;
				G.Roof = Word<FS::ERoof>(*St, TEXT("roof"),
										 {{TEXT("open"), FS::ERoof::Open}, {TEXT("canopy"), FS::ERoof::Canopy},
										  {TEXT("retractable"), FS::ERoof::Retractable}, {TEXT("dome"), FS::ERoof::Dome}},
										 FS::ERoof::Open);
				FString Surface;
				if ((*St)->TryGetStringField(TEXT("surface"), Surface))
				{
					G.bSurfaceSet = true;
					G.bArtificial = Surface.Equals(TEXT("turf"), ESearchCase::IgnoreCase); // (hybrid: grass with fibres in it - looks like grass)
				}
				(*St)->TryGetNumberField(TEXT("capacity"), G.Capacity);
			}
		if (Teams->TryGetArrayField(TEXT("identities"), List))
			for (const TSharedPtr<FJsonValue>& V : *List)
			{
				const TSharedPtr<FJsonObject> O = V.IsValid() ? V->AsObject() : nullptr;
				if (O.IsValid() && O->GetStringField(TEXT("slot")) == G.Slot) O->TryGetStringField(TEXT("stadiumName"), G.Name);
			}
	}

	// The look: data/stadiums/<slot>.json (none: the plain ground's look with the build facts above).
	const TSharedPtr<FJsonObject> F = FootballTeams::ReadData(FString::Printf(TEXT("stadiums/%s.json"), *G.Slot));
	if (F.IsValid())
	{
		F->TryGetBoolField(TEXT("roofClosed"), G.bRoofClosed);
		F->TryGetNumberField(TEXT("decks"), G.Decks);
		G.Decks = FMath::Clamp(G.Decks, 2, 3);
		F->TryGetBoolField(TEXT("suites"), G.bSuites);
		FString S;
		auto SeatColour = [&](const FString& W) { return W.StartsWith(TEXT("#")) ? FootballTeams::FromHex(W, G.Primary) : W.Equals(TEXT("black"), ESearchCase::IgnoreCase) ? FLinearColor(0.05f, 0.05f, 0.055f) : SeatShade(ColourWord(W, G, G.Primary)); };
		const TArray<TSharedPtr<FJsonValue>>* SeatList = nullptr;
		if (F->TryGetStringField(TEXT("seats"), S))
		{
			if (S.Equals(TEXT("mixed"), ESearchCase::IgnoreCase))
				G.SeatColours = {SeatShade(G.Primary), SeatShade(G.Secondary), FLinearColor(0.05f, 0.05f, 0.055f)};
			else
				G.SeatColours = {SeatColour(S)};
		}
		else if (F->TryGetArrayField(TEXT("seats"), SeatList)) // (v2 step 8) several colours, laid out by "seatPattern"
			for (const TSharedPtr<FJsonValue>& V : *SeatList)
				if (V.IsValid()) G.SeatColours.Add(SeatColour(V->AsString()));
		G.SeatPattern = Word<FS::ESeatPattern>(F, TEXT("seatPattern"),
											   {{TEXT("mixed"), FS::ESeatPattern::Mixed}, {TEXT("decks"), FS::ESeatPattern::Decks},
												{TEXT("sections"), FS::ESeatPattern::Sections}, {TEXT("fade"), FS::ESeatPattern::Fade}},
											   FS::ESeatPattern::Mixed);
		G.RoofStyle = Word<FS::ERoofStyle>(F, TEXT("roofStyle"),
										   {{TEXT("steel"), FS::ERoofStyle::Steel}, {TEXT("white"), FS::ERoofStyle::White},
											{TEXT("glass"), FS::ERoofStyle::Glass}, {TEXT("team"), FS::ERoofStyle::Team}},
										   FS::ERoofStyle::Steel);
		const TArray<TSharedPtr<FJsonValue>>* List = nullptr;
		if (F->TryGetArrayField(TEXT("banners"), List))
			for (const TSharedPtr<FJsonValue>& V : *List)
				if (V.IsValid()) G.Banners.Add(V->Type == EJson::Number ? FString::FromInt(int32(V->AsNumber())) : V->AsString());
		if (F->TryGetArrayField(TEXT("ringOfHonour"), List))
			for (const TSharedPtr<FJsonValue>& V : *List)
			{
				const TSharedPtr<FJsonObject> O = V.IsValid() ? V->AsObject() : nullptr;
				FS::FHonour H;
				if (!O.IsValid() || !O->TryGetStringField(TEXT("name"), H.Name)) continue;
				O->TryGetNumberField(TEXT("number"), H.Number);
				G.Ring.Add(H);
			}
		if (F->TryGetStringField(TEXT("facade"), S)) G.Facade = FootballTeams::FromHex(S, G.Facade);
		if (F->TryGetStringField(TEXT("concrete"), S)) G.Concrete = FootballTeams::FromHex(S, G.Concrete);
		const TSharedPtr<FJsonObject>* Ez = nullptr;
		if (F->TryGetObjectField(TEXT("endZones"), Ez))
		{
			if ((*Ez)->TryGetStringField(TEXT("colour"), S))
			{
				G.bEndZonesTeams = S.Equals(TEXT("teams"), ESearchCase::IgnoreCase);
				G.EndZoneColour = ColourWord(S, G, G.Primary);
			}
			G.EndZoneText = Word<FS::EEndZoneText>(*Ez, TEXT("text"),
												   {{TEXT("teams"), FS::EEndZoneText::Teams}, {TEXT("name"), FS::EEndZoneText::Name},
													{TEXT("city-name"), FS::EEndZoneText::CityName}, {TEXT("none"), FS::EEndZoneText::None}},
												   FS::EEndZoneText::Teams);
		}
		G.Midfield = Word<FS::EMidfield>(F, TEXT("midfield"),
										 {{TEXT("name"), FS::EMidfield::Name}, {TEXT("logo"), FS::EMidfield::Logo}, {TEXT("none"), FS::EMidfield::None}},
										 FS::EMidfield::Name);
		const TSharedPtr<FJsonObject>* B = nullptr;
		if (F->TryGetObjectField(TEXT("board"), B))
		{
			G.Board = Word<FS::EBoard>(*B, TEXT("place"),
									   {{TEXT("ends"), FS::EBoard::Ends}, {TEXT("one-end"), FS::EBoard::OneEnd}, {TEXT("centre"), FS::EBoard::Centre}},
									   FS::EBoard::Ends);
			double W = 48.0;
			if ((*B)->TryGetNumberField(TEXT("width"), W)) G.BoardWidth = FMath::Clamp(float(W), 20.f, 70.f) * 100.f;
		}
		G.Lights = Word<FS::ELights>(F, TEXT("lights"), {{TEXT("both"), FS::ELights::Both}, {TEXT("rim"), FS::ELights::Rim}, {TEXT("towers"), FS::ELights::Towers}},
									 FS::ELights::Both);
		G.Around = Word<FS::EAround>(F, TEXT("around"),
									 {{TEXT("none"), FS::EAround::None}, {TEXT("city"), FS::EAround::City}, {TEXT("trees"), FS::EAround::Trees},
									  {TEXT("hills"), FS::EAround::Hills}, {TEXT("mountains"), FS::EAround::Mountains}, {TEXT("water"), FS::EAround::Water},
									  {TEXT("desert"), FS::EAround::Desert}, {TEXT("plain"), FS::EAround::Plain}},
									 FS::EAround::None);
		const TSharedPtr<FJsonObject>* Sky = nullptr;
		if (F->TryGetObjectField(TEXT("skyline"), Sky))
		{
			double V = 0.0;
			if ((*Sky)->TryGetNumberField(TEXT("tallest"), V)) G.SkyTallest = FMath::Clamp(float(V), 40.f, 500.f) * 100.f;
			if ((*Sky)->TryGetNumberField(TEXT("density"), V)) G.SkyDensity = FMath::Clamp(float(V), 0.3f, 1.5f);
			if ((*Sky)->TryGetNumberField(TEXT("downtown"), V)) G.SkyBearing = float(V);
			if ((*Sky)->TryGetNumberField(TEXT("distance"), V)) G.SkyDistance = FMath::Clamp(float(V), 500.f, 3000.f) * 100.f;
		}
		{
			FString Cl;
			if (F->TryGetStringField(TEXT("climate"), Cl)) G.Climate = Cl.ToLower();
		}
		const TSharedPtr<FJsonObject>* C = nullptr;
		if (F->TryGetObjectField(TEXT("crowd"), C))
		{
			double V = 0.0;
			if ((*C)->TryGetNumberField(TEXT("away"), V)) G.AwayShare = FMath::Clamp(float(V), 0.f, 0.4f);
			if ((*C)->TryGetNumberField(TEXT("loud"), V)) G.Loud = FMath::Clamp(float(V), 0.5f, 1.5f);
			G.Standing = Word<FS::EStanding>(*C, TEXT("standing"),
											 {{TEXT("home-end"), FS::EStanding::HomeEnd}, {TEXT("none"), FS::EStanding::None}, {TEXT("both-ends"), FS::EStanding::BothEnds}},
											 FS::EStanding::HomeEnd);
		}
	}
	FString Roof;
	if (G.Roof == FS::ERoof::Retractable && FParse::Value(FCommandLine::Get(), TEXT("FootballRoof="), Roof))
		G.bRoofClosed = Roof.Equals(TEXT("closed"), ESearchCase::IgnoreCase);
	UE_LOG(LogTemp, Display, TEXT("Football stadium: %s (%s) - %s roof%s, %s, %d seats, %d decks%s%s"), *G.Name, *G.Slot, RoofName(G.Roof),
		   G.Roof == FS::ERoof::Retractable ? (G.bRoofClosed ? TEXT(" (shut)") : TEXT(" (open)")) : TEXT(""),
		   G.bArtificial ? TEXT("artificial turf") : TEXT("grass"), G.Capacity, G.Decks, G.bSuites ? TEXT(", suites") : TEXT(""),
		   F.IsValid() ? TEXT("") : TEXT(" (no stadium file: the plain look)"));
	return G;
}
