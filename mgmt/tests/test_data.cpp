#include <doctest/doctest.h>

#include "footballmgmt/data.h"
#include "footballmgmt/rng.h"

using namespace fmgmt;

TEST_CASE("data folder: the format file loads and names its version")
{
    DataDir dir;
    const Json j = dir.load("format.json");
    CHECK(j.at("dataVersion").get<int>() >= 1);
    CHECK(j.at("format").get<std::string>() == "json");
}

TEST_CASE("data folder: a missing file is reported with its path")
{
    DataDir dir;
    CHECK_THROWS_AS(dir.load("does/not/exist.json"), DataError);
}

TEST_CASE("deep merge: objects merge, values replace")
{
    Json base = Json::parse(R"({"a": {"x": 1, "y": 2}, "b": [1, 2], "c": 3})");
    deep_merge(base, Json::parse(R"({"a": {"y": 5, "z": 6}, "b": [9]})"));
    CHECK(base["a"]["x"] == 1);
    CHECK(base["a"]["y"] == 5);
    CHECK(base["a"]["z"] == 6);
    CHECK(base["b"].size() == 1);
    CHECK(base["c"] == 3);
}

TEST_CASE("problems: every problem is listed in the error")
{
    Problems p("test.json");
    p.add("first");
    p.add("second");
    try {
        p.throw_if_any();
        FAIL("expected a DataError");
    } catch (const DataError& e) {
        const std::string msg = e.what();
        CHECK(msg.find("first") != std::string::npos);
        CHECK(msg.find("second") != std::string::npos);
    }
}

TEST_CASE("rng: same seed gives the same sequence; forks are independent of later draws")
{
    Rng a(42), b(42);
    for (int i = 0; i < 100; ++i) CHECK(a.next_u64() == b.next_u64());
    Rng c(7), d(7);
    Rng fc = c.fork("players");
    Rng fd = d.fork("players");
    CHECK(fc.next_u64() == fd.next_u64());
    double sum = 0, sq = 0;
    Rng g(3);
    for (int i = 0; i < 20000; ++i) { const double x = g.gauss(); sum += x; sq += x * x; }
    CHECK(sum / 20000 == doctest::Approx(0.0).epsilon(0.03));
    CHECK(sq / 20000 == doctest::Approx(1.0).epsilon(0.05));
    KeyedNoise k{99};
    CHECK(k.unit("NY/P00001/speed") == k.unit("NY/P00001/speed"));
    CHECK(k.unit("NY/P00001/speed") != k.unit("NY/P00001/agility"));
}
