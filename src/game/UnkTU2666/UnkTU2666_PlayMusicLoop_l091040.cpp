// Unit 2666 (lua_bind): a script binding that asks the music manager to play a music file ("LuaMusic") in a
// slot, with its loop points and count, two fade times and a value; the volume is the manager's own for the
// file.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "base/UnkCopyVec_b56.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/UnkTU2677.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// A file path and three words (built by fn_7100456ac0).
struct UnkMusicPath_l08cdc0 {
    CFilePathStrId path;
    u32 field_0x8;
    s32 field_0xc;
    s32 field_0x10;
};
static_assert(sizeof(UnkMusicPath_l08cdc0) == 0x18, "UnkMusicPath_l08cdc0 layout");

template <>
inline void UnkCopyVec_b56<UnkMusicPath_l08cdc0>::Reserve(u32 n) {
    fn_7100456980(reinterpret_cast<UnkPathVec_b0019*>(this), n);
}

// The request's paths.
struct UnkMusicPathList_l08cdc0 : UnkCopyVec_b56<UnkMusicPath_l08cdc0> {
    UnkMusicPathList_l08cdc0() {
        data = nullptr;
        count = 0;
        capacity = 0;
        step = 10;
        field_0x14 = true;
        flags = 0xf;
        allocator = GetDefaultAllocator();
    }
    ~UnkMusicPathList_l08cdc0() { Free(); }

    // Appends a fresh path and returns it.
    UnkMusicPath_l08cdc0& Add() {
        u32 n = count + 1;
        Reserve(n);
        for (u32 i = count; i < n; ++i)
            fn_7100456ac0(reinterpret_cast<UnkPathRecord*>(&data[i]));
        count = n;
        UnkMusicPath_l08cdc0* end = &data[n];
        return n ? end[-1] : *end;
    }
};

struct UnkMusicRequest_l091040 {
    u32 field_0x0 = 0;
    u32 field_0x4 = 1;
    f32 field_0x8 = 1.0f;
    f32 field_0xc = 0.0f;
    f32 field_0x10 = 0.0f;
    f32 field_0x14 = 1.0f;
    u64 field_0x18 = 0;
    bool field_0x20 = false;
    bool field_0x21 = false;
    bool field_0x22 = false;
    bool field_0x23 = false;
    bool field_0x24 = false;
    bool field_0x25 = false;
    bool field_0x26 = true;
    UnkMusicPathList_l08cdc0 paths;  // 0x28
    u64 field_0x50 = 0;
    CStrId name{g_empty_text, true};  // 0x58
};
static_assert(sizeof(UnkMusicRequest_l091040) == 0x60, "UnkMusicRequest_l091040 layout");

// A word taken by value; its copy constructor makes a caller pass a copy's address.
struct UnkMusicKind_l08cdc0 {
    u32 value;
    UnkMusicKind_l08cdc0(u32 v) : value(v) {}
    UnkMusicKind_l08cdc0(const UnkMusicKind_l08cdc0& other) : value(other.value) {}
};

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);
extern u32 g_unk_717274f508;
extern u64 g_unk_717274f510;

// The music mode with no bit set: a shared guarded static, named by its address and its guard's.
static inline u32 NoMusicMode_l091040() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_717274f510), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_717274f510)) {
            g_unk_717274f508 = 0;
            __cxa_guard_release(&g_unk_717274f510);
        }
    }
    return g_unk_717274f508;
}

// The music manager, created on first use.
static inline void* MusicManager_l091040() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

s32 fn_7101091040(lua_State* L) {
    s32 slot;
    s32 loops;
    s32 loop_start;
    s32 loop_end;
    f32 fade_out;
    f32 fade_in;
    s32 value;
    const char* path;
    if (fn_71010c0270(L, "isiiiffi", &slot, &path, &loop_start, &loop_end, &loops, &fade_out, &fade_in, &value) &&
        path && *path) {
        UnkMusicRequest_l091040 request;
        request.name.ReleaseAndTake(CStrId("LuaMusic", true));
        UnkMusicPath_l08cdc0& entry = request.paths.Add();
        entry.path = CFilePathStrId(path, true);
        entry.field_0x8 = loop_start;
        entry.field_0xc = loop_end;
        entry.field_0x10 = loops;
        request.field_0xc = fade_out;
        request.field_0x10 = fade_in;
        request.field_0x0 = 7;
        request.field_0x4 = value;
        request.field_0x8 = fn_7100fdc468(static_cast<UnkTuneMgrView_b0019*>(MusicManager_l091040()),
                                          reinterpret_cast<const u64*>(&entry.path));
        fn_7100fd54c4(MusicManager_l091040(), slot, reinterpret_cast<const UnkMusicRequest_l08cdc0*>(&request),
                      NoMusicMode_l091040());
    }
    return 0;
}
