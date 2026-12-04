#include "FootballTeams.h"

#include "Dom/JsonObject.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

#include "footballsim/playbook.h"

namespace
{
// The league's files allow // comments (JSONC); Unreal's reader doesn't: blank them out (outside strings).
FString StripComments(const FString& In)
{
	FString Out;
	Out.Reserve(In.Len());
	bool bString = false;
	for (int32 i = 0; i < In.Len(); ++i)
	{
		const TCHAR C = In[i];
		if (bString)
		{
			Out.AppendChar(C);
			if (C == TEXT('\\') && i + 1 < In.Len()) Out.AppendChar(In[++i]);
			else if (C == TEXT('"')) bString = false;
			continue;
		}
		if (C == TEXT('"')) bString = true;
		if (C == TEXT('/') && i + 1 < In.Len() && In[i + 1] == TEXT('/'))
		{
			while (i < In.Len() && In[i] != TEXT('\n')) ++i;
			Out.AppendChar(TEXT('\n'));
			continue;
		}
		Out.AppendChar(C);
	}
	return Out;
}
} // namespace

FLinearColor FootballTeams::FromHex(const FString& Hex, const FLinearColor& Fallback)
{
	if (Hex.Len() < 7 || Hex[0] != TEXT('#')) return Fallback;
	return FLinearColor(FColor::FromHex(Hex));
}

const TArray<FFootballTeamInfo>& FootballTeams::All()
{
	static TArray<FFootballTeamInfo> Teams;
	static bool bLoaded = false;
	if (bLoaded) return Teams;
	bLoaded = true;
	const FString Path = FPaths::Combine(UTF8_TO_TCHAR(fsim::play_data_dir().c_str()), TEXT("league"), TEXT("teams.json"));
	FString Text;
	if (!FFileHelper::LoadFileToString(Text, *Path)) return Teams;
	TSharedPtr<FJsonObject> Root;
	const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(StripComments(Text));
	if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid()) return Teams;
	const TArray<TSharedPtr<FJsonValue>>* List = nullptr;
	if (!Root->TryGetArrayField(TEXT("teams"), List)) return Teams;
	for (const TSharedPtr<FJsonValue>& V : *List)
	{
		const TSharedPtr<FJsonObject> O = V.IsValid() ? V->AsObject() : nullptr;
		if (!O.IsValid()) continue;
		FFootballTeamInfo T;
		T.Id = O->GetStringField(TEXT("id"));
		T.City = O->GetStringField(TEXT("city"));
		T.Name = O->GetStringField(TEXT("name"));
		T.FullName = O->GetStringField(TEXT("fullName"));
		T.Primary = FromHex(O->GetStringField(TEXT("primary")), T.Primary);
		T.Secondary = FromHex(O->GetStringField(TEXT("secondary")), T.Secondary);
		if (!T.Id.IsEmpty()) Teams.Add(T);
	}
	return Teams;
}

FFootballTeamInfo FootballTeams::DefaultHome()
{
	FFootballTeamInfo T;
	T.Id = TEXT("HOME");
	T.City = TEXT("Home");
	T.Name = TEXT("Home");
	T.FullName = TEXT("Home");
	T.Primary = FLinearColor(0.05f, 0.25f, 0.9f);
	T.Secondary = FLinearColor(0.9f, 0.9f, 0.9f);
	return T;
}

FFootballTeamInfo FootballTeams::DefaultAway()
{
	FFootballTeamInfo T;
	T.Id = TEXT("AWAY");
	T.City = TEXT("Away");
	T.Name = TEXT("Away");
	T.FullName = TEXT("Away");
	T.Primary = FLinearColor(0.9f, 0.22f, 0.05f);
	T.Secondary = FLinearColor(0.1f, 0.1f, 0.1f);
	return T;
}

FLinearColor FootballTeams::JerseyColour(const FFootballTeamInfo& Team, const FFootballTeamInfo& Other, bool bAway)
{
	if (!bAway) return Team.Primary;
	const FLinearColor A = Team.Primary, B = Other.Primary;
	const float Diff = FMath::Abs(A.R - B.R) + FMath::Abs(A.G - B.G) + FMath::Abs(A.B - B.B);
	const float LumA = A.GetLuminance(), LumB = B.GetLuminance();
	return Diff < 0.35f || FMath::Abs(LumA - LumB) < 0.04f ? FLinearColor(0.85f, 0.85f, 0.85f) : A;
}
