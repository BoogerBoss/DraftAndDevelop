#pragma once

// M7 crash reports, local only (Rob 2026-12-12: which service, if any, is his decision): on a crash the game writes a
// minidump and its log into <documents>/Football/Crashes, and a note that the next start reads to say a crash
// happened and where the files are. Nothing is sent anywhere. Windows only (elsewhere every call does nothing).

#include <string>

namespace fmgmt {

// <documents>/Football ("" when the documents folder can't be found)
std::string game_documents_dir();

// The prototype's own handler (Unreal has its own and calls crash_write from it): an unhandled exception writes the
// report into `dir` (made if missing), copying `logPath` if given, else the lines crash_note kept.
void crash_install(const std::string& dir, const std::string& logPath, const std::string& app);
// A line for the crash log (the last 200 are kept in memory)
void crash_note(const std::string& line);

// Writes the report now: crash-<date>-<time>.dmp (the minidump; `exceptionPointers` is the EXCEPTION_POINTERS of the
// crash, or null for the calling thread as it stands), crash-<date>-<time>.log, and the note. Returns the dump's path
// ("" if it couldn't be written).
std::string crash_write(const std::string& dir, const std::string& logPath, const std::string& app, void* exceptionPointers);

// On start: the note of a crash not yet reported ("The game crashed on ... The report is in ..."), and the note is
// marked as reported; "" when there's none.
std::string crash_pending(const std::string& dir);

} // namespace fmgmt
