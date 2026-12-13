#pragma once

#include "CoreMinimal.h"

class UWorld;
struct FFootballStadium;

// The weather (stadium v2 step 5, docs/design/stadium-plan.md). Each game at an open ground rolls its weather from the
// ground's climate (data/stadiums/<slot>.json "climate") with the game's seed; under a shut roof it's always clear. Rain and
// snow fall round the camera (shells of streaks or flakes in M_Precip, Scripts/make_weather_materials.py); the air (cloud
// over the sun, fog, the haze the light banks shine through) is FootballLighting's (ApplyToWorld reads Current()).
// Presentation only: the sim plays the same in any weather.
//
// Switches: -FootballWeather=auto|clear|rain|snow|fog (default auto).
namespace FootballWeather
{
enum class EWeather : uint8
{
	Clear,
	Rain,
	Snow,
	Fog
};

// The game's weather at this ground (the director, once the ground is set).
void Choose(const FFootballStadium& Ground, int64 Seed);
EWeather Current();
const TCHAR* Name(EWeather W);

// Rain or snow round the camera (every frame; nothing in clear or fog).
void Follow(UWorld* World);
}
