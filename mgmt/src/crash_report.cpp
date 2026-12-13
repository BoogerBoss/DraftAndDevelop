// M7 crash reports, local only (crash_report.h). The minidump comes from dbghelp's MiniDumpWriteDump; the note is a
// small text file (last-crash.txt) renamed once the next start has said so.

#include "footballmgmt/crash_report.h"

#include <cstdio>
#include <ctime>
#include <deque>
#include <filesystem>
#include <fstream>
#include <mutex>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <dbghelp.h>
#include <shlobj.h>
#pragma comment(lib, "dbghelp.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "ole32.lib")
#endif

namespace fmgmt {

namespace {

struct State {
    std::mutex m;
    std::deque<std::string> lines;
    std::string dir, logPath, app;
};
State& st()
{
    static State S;
    return S;
}

std::string stamp(bool forFile)
{
    std::time_t t = std::time(nullptr);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    tm = *std::localtime(&t);
#endif
    char b[64];
    std::strftime(b, sizeof b, forFile ? "%Y%m%d-%H%M%S" : "%Y-%m-%d %H:%M:%S", &tm);
    return b;
}

#ifdef _WIN32
LONG WINAPI on_crash(EXCEPTION_POINTERS* ep)
{
    State& S = st();
    crash_write(S.dir, S.logPath, S.app, ep);
    return EXCEPTION_EXECUTE_HANDLER; // the program ends here, without Windows Error Reporting (nothing is sent)
}
#endif

} // namespace

std::string game_documents_dir()
{
#ifdef _WIN32
    PWSTR p = nullptr;
    std::string out;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Documents, 0, nullptr, &p)) && p) out = (std::filesystem::path(p) / "Football").string();
    if (p) CoTaskMemFree(p);
    return out;
#else
    return "";
#endif
}

void crash_note(const std::string& line)
{
    State& S = st();
    std::lock_guard<std::mutex> g(S.m);
    S.lines.push_back("[" + stamp(false) + "] " + line);
    while (S.lines.size() > 200) S.lines.pop_front();
}

void crash_install(const std::string& dir, const std::string& logPath, const std::string& app)
{
    State& S = st();
    {
        std::lock_guard<std::mutex> g(S.m);
        S.dir = dir;
        S.logPath = logPath;
        S.app = app;
    }
#ifdef _WIN32
    SetUnhandledExceptionFilter(on_crash);
#endif
}

std::string crash_write(const std::string& dir, const std::string& logPath, const std::string& app, void* exceptionPointers)
{
#ifdef _WIN32
    if (dir.empty()) return "";
    std::error_code ec;
    std::filesystem::create_directories(dir, ec);
    const std::string base = (std::filesystem::path(dir) / ("crash-" + stamp(true))).make_preferred().string();
    const std::string dump = base + ".dmp", log = base + ".log";
    bool dumped = false;
    HANDLE f = CreateFileA(dump.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f != INVALID_HANDLE_VALUE) {
        MINIDUMP_EXCEPTION_INFORMATION mei{};
        mei.ThreadId = GetCurrentThreadId();
        mei.ExceptionPointers = static_cast<EXCEPTION_POINTERS*>(exceptionPointers);
        mei.ClientPointers = FALSE;
        dumped = MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), f, MiniDumpWithThreadInfo, exceptionPointers ? &mei : nullptr, nullptr, nullptr) != FALSE;
        CloseHandle(f);
    }
    // the log: the game's own file if it has one, else the lines kept in memory
    {
        std::ofstream o(log, std::ios::binary);
        o << app << " crashed at " << stamp(false) << "\n";
        if (exceptionPointers) {
            const auto* ep = static_cast<EXCEPTION_POINTERS*>(exceptionPointers);
            char b[64];
            std::snprintf(b, sizeof b, "exception 0x%08lX\n", static_cast<unsigned long>(ep->ExceptionRecord->ExceptionCode));
            o << b;
        }
        o << "\n";
        bool copied = false;
        if (!logPath.empty()) {
            std::ifstream in(logPath, std::ios::binary);
            if (in) {
                o << in.rdbuf();
                copied = true;
            }
        }
        if (!copied) {
            State& S = st();
            std::unique_lock<std::mutex> g(S.m, std::try_to_lock); // a crash inside crash_note must not wait on itself
            if (g.owns_lock())
                for (const auto& l : S.lines) o << l << "\n";
        }
    }
    {
        std::ofstream n((std::filesystem::path(dir) / "last-crash.txt").string(), std::ios::binary | std::ios::trunc);
        n << stamp(false) << "\n" << (dumped ? dump : log) << "\n" << log << "\n";
    }
    return dumped ? dump : "";
#else
    (void)dir, (void)logPath, (void)app, (void)exceptionPointers;
    return "";
#endif
}

std::string crash_pending(const std::string& dir)
{
    if (dir.empty()) return "";
    const auto note = std::filesystem::path(dir) / "last-crash.txt";
    std::ifstream f(note.string());
    if (!f) return "";
    std::string when, dump, log;
    std::getline(f, when);
    std::getline(f, dump);
    std::getline(f, log);
    f.close();
    std::error_code ec;
    std::filesystem::rename(note, std::filesystem::path(dir) / "last-crash-reported.txt", ec);
    if (ec) std::filesystem::remove(note, ec);
    return "The game crashed last time (" + when + "). The report stayed on this computer: " + (dump.empty() ? log : dump) +
           ". Nothing was sent anywhere; you can share the file with the developer if you like.";
}

} // namespace fmgmt
