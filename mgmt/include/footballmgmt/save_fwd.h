#pragma once
// M1 saves (mgmt/src/save_io.h): the archive's per-type writer, declared here so a class can let it read private members.
namespace fmgmt::saveio {
template <class T, class = void>
struct Io;
}
