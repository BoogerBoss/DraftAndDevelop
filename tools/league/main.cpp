// League report tool (Topics 1-2). MG1 skeleton: proves the data folder loads.
#include <cstdio>
#include <exception>

#include "footballmgmt/data.h"

int main()
{
    try {
        fmgmt::DataDir dir;
        const auto fmt = dir.load("format.json");
        std::printf("data folder %s (data version %d) loads\n", dir.root().c_str(), fmt.at("dataVersion").get<int>());
        return 0;
    } catch (const std::exception& e) {
        std::fprintf(stderr, "error: %s\n", e.what());
        return 1;
    }
}
