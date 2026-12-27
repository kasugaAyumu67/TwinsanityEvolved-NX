// platform/switch/platform_switch.cpp -- the Switch Platform entries (milestone 1). See platform_switch.h.
#include "engine/platform/switch/platform_switch.h"

#include <switch.h>

#include <cstdio>
#include <cstdlib>

namespace ps2r::platform {

namespace {

// Stack for every thread the engine starts: libnx takes caller-owned stack memory (page aligned).
constexpr size_t kDefaultStack = 1024 * 1024;
constexpr int kThreadPriority = 0x2C;   // libnx's normal user priority (the default)

struct ThreadRecord {
    ::Thread    thread;   // libnx's Thread (global); the engine's Thread is ps2r::platform::Thread
    void*       stack = nullptr;
    void (*fn)(void*) = nullptr;
    void*       arg = nullptr;
};

// libnx threads start an entry of type void(*)(void*) directly, so the record carries the engine's function.
void ThreadEntry(void* p) {
    ThreadRecord* r = static_cast<ThreadRecord*>(p);
    r->fn(r->arg);
}

uint64_t NowNs() {
    return armTicksToNs(armGetSystemTick());
}

void CpuRelax() {
    __asm__ __volatile__("yield");
}

Thread ThreadCreate(void (*fn)(void*), void* arg, const ThreadDesc& desc) {
    Thread out;
    const size_t stack_size = desc.stack ? desc.stack : kDefaultStack;
    ThreadRecord* r = new ThreadRecord;
    r->fn = fn;
    r->arg = arg;
    r->stack = std::aligned_alloc(0x1000, stack_size);
    if (!r->stack) {
        delete r;
        return out;
    }
    Result rc = threadCreate(&r->thread, &ThreadEntry, r, r->stack, stack_size, kThreadPriority, -2);
    if (R_FAILED(rc) || R_FAILED(threadStart(&r->thread))) {
        threadClose(&r->thread);
        std::free(r->stack);
        delete r;
        return out;
    }
    out.handle = r;
    (void)desc.name;   // libnx threads have no names; the engine's diagnostics keep theirs in its own logs
    return out;
}

void ThreadJoin(Thread t) {
    if (!t.handle) return;
    ThreadRecord* r = static_cast<ThreadRecord*>(t.handle);
    threadWaitForExit(&r->thread);
    threadClose(&r->thread);
    std::free(r->stack);
    delete r;
}

File Open(const char* path, FileMode mode) {
    const char* m = mode == FileMode::Read ? "rb" : mode == FileMode::Write ? "wb" : "ab";
    File f;
    f.fp = std::fopen(path, m);
    return f;
}

Platform Build() {
    Platform p;
    p.create_surface = &UnimplementedSurface;   // milestone 2
    p.poll_input = &UnimplementedPollInput;     // milestone 2
    p.audio_open = &UnimplementedAudioOpen;     // later
    p.open = &Open;
    p.thread_create = &ThreadCreate;
    p.thread_join = &ThreadJoin;
    p.fiber_create = &UnimplementedFiberCreate; // AAPCS64 context switch: a later milestone
    p.fiber_switch = &UnimplementedFiberSwitch;
    p.fiber_current = &UnimplementedFiberCurrent;
    p.fiber_destroy = &UnimplementedFiberDestroy;
    p.now_ns = &NowNs;
    p.timer_create = &UnimplementedTimerCreate;
    p.cpu_relax = &CpuRelax;
    p.map_reserve = &UnimplementedMapReserve;
    p.map_protect = &UnimplementedMapProtect;
    p.page_size = 4096;
    p.caps.name = "switch";
    p.caps.memory_budget_mb = 2048;   // the application's share of the Switch's RAM (approximate; to measure on device)
    p.caps.gles_level = 0;            // undecided until the graphics milestone
    p.caps.has_fibers = false;
    p.caps.has_mmap = false;
    p.caps.has_window = false;
    p.caps.has_audio = false;
    return p;
}

}  // namespace

const Platform& PlatformSwitch::Instance() {
    static const Platform p = Build();
    return p;
}

void PlatformSwitch::RegisterSelf() { Register(&Instance()); }

std::string PlatformSwitch::ExecutablePath(std::string* err) {
    if (err) err->clear();
    return "sdmc:/switch/crash_twinsanity/crash_twinsanity.nro";
}

}  // namespace ps2r::platform
