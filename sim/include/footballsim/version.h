#pragma once

namespace fsim {

// Sim version string, e.g. "0.1.0".
const char* version();

// Fixed sim tick rate. The sim never uses wall-clock time.
inline constexpr int kTicksPerSecond = 60;

} // namespace fsim
