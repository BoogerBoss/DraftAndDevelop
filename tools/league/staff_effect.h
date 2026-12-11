// #20 R3 staff-effect test: one run (one row, one level, one seed); see staff_effect.cpp.
#pragma once

#include <cstdint>
#include <string>

#include "footballmgmt/data.h"

int run_staff_effect(const fmgmt::DataDir& dir, const std::string& config, std::uint64_t seed, const std::string& row,
                     int level, int years, bool sim);
