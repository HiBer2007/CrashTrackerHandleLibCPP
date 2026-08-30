// CrashTrackerHandleLib integration example.
// Build with the CMakeLists.txt in this directory:
//   cmake -B build -S . -DCMAKE_PREFIX_PATH=<Qt> (optional, only if BUILD_CRASHTOOL=ON)
//   cmake --build build --config Release

#include <crash_reporter.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

// Simple CLI demo: install crash handlers, then optionally trigger a crash.
// Usage: example [crash] [heap]
//   (no args)        -> normal exit
//   crash            -> null-deref (SEH path)
//   heap             -> heap corruption (CRT hook path, Debug only)

static void triggerNullDeref()
{
    volatile int* p = nullptr;
    *p = 1;
}

static void triggerHeapCorruption()
{
#ifdef _DEBUG
    char* p = new char[16];
    std::memset(p, 'A', 32); // overflow the block -> CRT heap corruption assert
    delete[] p;
#else
    std::puts("heap corruption test requires a Debug build (CRT hook).");
#endif
}

int main(int argc, char* argv[])
{
    HiBerCTM::InstallCrashHandler();
    HiBerCTM::InstallCrtReportHook();
    HiBerCTM::SetCrashAppName("CrashTrackerExample");
    HiBerCTM::SetCrashCliMode(true);
    HiBerCTM::SetCrashHelpText(
        "  1. This is a demo help text from the example program.\n"
        "  2. Check the call stack below to find the crash site.\n");

    bool wantCrash = false;
    bool wantHeap = false;
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "crash") == 0) wantCrash = true;
        if (std::strcmp(argv[i], "heap") == 0) wantHeap = true;
    }

    if (wantHeap) {
        std::puts("Triggering heap corruption...");
        triggerHeapCorruption();
    }
    if (wantCrash) {
        std::puts("Triggering null dereference...");
        triggerNullDeref();
    }

    std::puts("Example ran fine, no crash triggered.");
    return 0;
}

