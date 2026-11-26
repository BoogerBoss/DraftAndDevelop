#include <algorithm>

#include "footballmgmt/contract_types.h"

namespace fmgmt {

const char* to_string(Guarantee g)
{
    switch (g) {
    case Guarantee::None: return "none";
    case Guarantee::Injury: return "injury";
    case Guarantee::Full: return "full";
    }
    return "?";
}

ContractYear* Contract::year(int season)
{
    for (auto& y : years)
        if (y.season == season) return &y;
    return nullptr;
}

const ContractYear* Contract::year(int season) const
{
    for (const auto& y : years)
        if (y.season == season) return &y;
    return nullptr;
}

int Contract::last_real_season() const
{
    int s = 0;
    for (const auto& y : years)
        if (!y.isVoid && !y.option) s = y.season;
    return s;
}

Money Contract::bonus_total() const
{
    Money b = 0;
    for (const auto& x : bonuses) b += x.amount;
    return b;
}

Money Contract::total_value() const
{
    // what the remaining real years are worth: salaries, roster / workout bonuses, likely incentives and
    // the bonus proration charged to them
    Money t = 0;
    for (const auto& y : years)
        if (!y.isVoid && !y.option) t += y.base + y.rosterBonus + y.workoutBonus + y.ltbe + y.proration;
    return t;
}

Money Contract::apy() const
{
    int n = 0;
    for (const auto& y : years) n += !y.isVoid && !y.option;
    return n ? total_value() / n : 0;
}

Money TeamCap::dead_in(int season) const
{
    Money m = 0;
    for (const auto& d : dead)
        if (d.season == season) m += d.amount;
    return m;
}

namespace {

std::vector<std::pair<int, double>> anchors(const Json& a)
{
    std::vector<std::pair<int, double>> out;
    for (const auto& x : a) out.push_back({x[0].get<int>(), x[1].get<double>()});
    return out;
}

} // namespace

ContractFigures load_contract_figures(const DataDir& dir)
{
    const Json j = dir.load("contracts/figures.json");
    Problems p("contracts/figures.json");
    ContractFigures f;
    f.baseSeason = get_int(j, "baseSeason", p);
    for (const auto& x : j.at("minimumSalary")) f.minimumSalary.push_back(x.get<Money>());
    f.minimumStep = j.at("minimumSalaryStep").get<Money>();
    f.minimumGrowsWithCap = j.value("minimumGrowsWithCap", false);
    f.vetBenefitMinCredited = j.at("veteranBenefit").at("minCredited");
    f.vetBenefitMaxBonus = j.at("veteranBenefit").at("maxBonus").get<Money>();
    f.vetBenefitCountsAs = j.at("veteranBenefit").at("countsAsCredited");
    f.psWeeklyRestricted = j.at("practiceSquadWeekly")[0].get<Money>();
    f.psWeeklyVeteran = j.at("practiceSquadWeekly")[1].get<Money>();
    f.maxProration = get_int(j, "maxProrationYears", p);
    f.rookieMaxProration = get_int(j, "rookieMaxProrationYears", p);
    f.rookieYearsDrafted = j.at("rookieYears").at("drafted");
    f.rookieYearsUndrafted = j.at("rookieYears").at("undrafted");
    f.rookieRaiseCap = get_num(j, "rookieRaiseCap", p);
    f.rookieScale = anchors(j.at("rookieScale"));
    f.rookieBonusShare = anchors(j.at("rookieBonusShare"));
    f.rookieScaleTeams = j.value("rookieScaleTeams", 32);
    f.udfaBonusMin = j.at("undraftedBonus")[0].get<Money>();
    f.udfaBonusMax = j.at("undraftedBonus")[1].get<Money>();
    const Json& o = j.at("fifthYearOption");
    f.optionDeadlineDays = o.at("deadlineDaysAfterLeagueYear");
    f.optionBaseRankFrom = o.at("baseRank")[0];
    f.optionBaseRankTo = o.at("baseRank")[1];
    f.optionPtRankFrom = o.at("playingTimeRank")[0];
    f.optionPtRankTo = o.at("playingTimeRank")[1];
    f.optionPtTwoOfThree = o.at("playingTime").at("twoOfThree");
    f.optionPtAverage = o.at("playingTime").at("average");
    f.optionPtEachYear = o.at("playingTime").at("eachYear");
    for (auto it = j.at("tagSeedShare").begin(); it != j.at("tagSeedShare").end(); ++it) f.tagSeedShare[it.key()] = it.value();
    f.transitionToFranchise = get_num(j, "transitionToFranchise", p);
    f.tagLastSalaryFactor = get_num(j, "tagLastSalaryFactor", p);
    f.tagSecond = j.at("tagRepeat").at("second");
    f.tagThird = j.at("tagRepeat").at("third");
    for (auto it = j.at("rfaTenders").begin(); it != j.at("rfaTenders").end(); ++it) f.rfaTenders[it.key()] = it.value();
    f.rfaLastSalaryFactor = get_num(j, "rfaLastSalaryFactor", p);
    f.offerSheetMatchDays = get_int(j, "offerSheetMatchDays", p);
    f.unsignedUfaTenderFactor = get_num(j, "unsignedUfaTenderFactor", p);
    const Json& e = j.at("ppe");
    f.ppeL1Round2 = e.at("level1").at("round2Share");
    f.ppeL1Later = e.at("level1").at("laterShare");
    f.ppeL2Cumulative = e.at("level2").at("cumulative");
    f.ppeL2TwoOfThree = e.at("level2").at("twoOfThree");
    f.ppeL2Extra = e.at("level2").at("extra").get<Money>();
    f.guaranteeVestDays = get_int(j, "guaranteeVestDays", p);
    f.fineCampVet = j.at("fines").at("campVeteranPerDay").get<Money>();
    f.fineCampRookie = j.at("fines").at("campRookiePerDay").get<Money>();
    for (const auto& x : j.at("fines").at("minicamp")) f.fineMinicamp.push_back(x.get<Money>());
    f.postJune1Designations = get_int(j, "postJune1Designations", p);
    f.inSeasonChangeDeadlineWeek = get_int(j, "inSeasonChangeDeadlineWeek", p);
    if (f.minimumSalary.size() < 2) p.add("minimumSalary needs a table");
    for (std::size_t i = 1; i < f.rookieScale.size(); ++i)
        if (f.rookieScale[i].first <= f.rookieScale[i - 1].first || f.rookieScale[i].second > f.rookieScale[i - 1].second) p.add("rookieScale must rise in pick and fall in value");
    for (const char* k : {"first_round", "second_round", "original_round", "right_of_first_refusal"})
        if (!f.rfaTenders.count(k)) p.add(std::string("rfaTenders.") + k + " missing");
    p.throw_if_any();
    return f;
}

MarketData load_market_data(const DataDir& dir)
{
    const Json j = dir.load("contracts/market.json");
    Problems p("contracts/market.json");
    MarketData m;
    for (auto it = j.at("topShare").begin(); it != j.at("topShare").end(); ++it) m.topShare[it.key()] = it.value();
    m.floorOverall = get_num(j, "floorOverall", p);
    m.topOverall = get_num(j, "topOverall", p);
    m.curve = get_num(j, "curve", p);
    m.ageFrom = j.at("age").at("from");
    m.agePerYear = j.at("age").at("perYear");
    m.rbAgeFrom = j.at("age").at("runningBackFrom");
    m.ageFloor = j.at("age").at("floor");
    m.production = get_num(j, "production", p);
    for (const auto& x : j.at("yearsByAge")) m.yearsByAge.push_back({x[0].get<int>(), x[1].get<int>()});
    for (const auto& x : j.value("faYearsByAge", Json::array())) m.faYearsByAge.push_back({x[0].get<int>(), x[1].get<int>()});
    const Json abg = j.value("ageByGroup", Json::object());
    for (auto it = abg.begin(); it != abg.end(); ++it) m.ageByGroup[it.key()] = {it.value()[0].get<int>(), it.value()[1].get<double>()};
    if (j.contains("frontLoad")) {
        m.frontLoadRoomShare = j.at("frontLoad").value("roomShare", 0.06);
        m.frontLoadUseShare = j.at("frontLoad").value("useShare", 0.8);
    }
    const Json& b = j.at("bonusShare");
    m.bonusStar = b.at("star");
    m.bonusStarter = b.at("starter");
    m.bonusDepth = b.at("depth");
    m.starOverall = b.at("starOverall");
    m.starterOverall = b.at("starterOverall");
    m.fullGuarStar = j.at("fullyGuaranteedYears").at("star");
    m.fullGuarStarter = j.at("fullyGuaranteedYears").at("starter");
    m.fullGuarDepth = j.at("fullyGuaranteedYears").at("depth");
    m.injGuarStar = j.at("injuryGuaranteedYears").at("star");
    m.injGuarStarter = j.at("injuryGuaranteedYears").at("starter");
    m.injGuarDepth = j.at("injuryGuaranteedYears").at("depth");
    m.raisePerYear = get_num(j, "raisePerYear", p);
    m.startCapUseMin = j.at("startingCapUse")[0];
    m.startCapUseMax = j.at("startingCapUse")[1];
    if (m.topOverall <= m.floorOverall) p.add("topOverall must be above floorOverall");
    p.throw_if_any();
    return m;
}

} // namespace fmgmt
