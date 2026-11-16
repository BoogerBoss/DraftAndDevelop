#include <doctest/doctest.h>

#include <string>

#include "footballsim/scalar.h"
#include "footballsim/version.h"

TEST_CASE("sim reports its version")
{
    CHECK(std::string(fsim::version()) == "0.1.0");
}

TEST_CASE("sim ticks at a fixed 60 Hz")
{
    CHECK(fsim::kTicksPerSecond == 60);
    CHECK(fsim::kTickDt == doctest::Approx(1.0 / 60.0));
}
