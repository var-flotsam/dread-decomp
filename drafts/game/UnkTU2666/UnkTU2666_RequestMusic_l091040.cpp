// Unit 2666 Lua binding: reads a music id, a file path, a point, two floats and a value from the script stack and
// hands the music manager a request for that path named "LuaMusic". Names and layouts are placeholders.
#include "../../../lib/lua/lua.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/UnkTU2677.h"
#include "game/malloc.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);
extern u32 g_unk_717274f508;
extern u64 g_unk_717274f510;

// A music request: its kind, value and volume, its file paths and its name.
struct UnkMusicRequest_l091040 {
    u32 field_0x0;
    s32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u8 field_0x24;
    u8 field_0x25;
    bool field_0x26;
    UnkPathVec_b0019 paths;
    u64 field_0x50;
    CStrId name;

    UnkMusicRequest_l091040()
        : field_0x0(0), field_0x4(1), field_0x8(1.0f), field_0xc(0.0f), field_0x10(0.0f), field_0x14(1.0f),
          field_0x18(0), field_0x1c(0), field_0x20(0), field_0x24(0), field_0x25(0), field_0x26(true),
          paths{nullptr, 0, 0, 10, true, 0xf, GetDefaultAllocator()}, field_0x50(0), name(g_empty_text, true) {}
    ~UnkMusicRequest_l091040() { paths.Free(); }

    // Appends a default record and returns it.
    UnkPathRecord_b0019& AddPath() {
        u32 n = paths.count + 1;
        paths.Reserve(n);
        for (u32 i = paths.count; i < n; ++i)
            fn_7100456ac0(reinterpret_cast<UnkPathRecord*>(&paths.data[i]));
        paths.count = n;
        UnkPathRecord_b0019* end = &paths.data[n];
        return n ? end[-1] : *end;
    }
};
static_assert(sizeof(UnkMusicRequest_l091040) == 0x60, "UnkMusicRequest_l091040 layout");

void fn_7100fd54c4(void* manager, s32 id, const UnkMusicRequest_l091040* request, const u32* mode);

static inline void* MusicManager_l091040() {
    void* manager = reinterpret_cast<void*&>(g_unk_71726bc560);
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        reinterpret_cast<void*&>(g_unk_71726bc560) = manager;
    }
    return manager;
}

s32 fn_7101091040(lua_State* L) {
    s32 id;
    f32 z;
    f32 x;
    f32 y;
    f32 first;
    f32 second;
    s32 value;
    const char* path;
    if (fn_71010c0270(L, "isiiiffi", &id, &path, &x, &y, &z, &first, &second, &value) && path && *path) {
        UnkMusicRequest_l091040 request;
        request.name.ReleaseAndTake(CStrId("LuaMusic", true));
        UnkPathRecord_b0019& record = request.AddPath();
        CFilePathStrId path_id(path, true);
        // The record's path is released, then takes the new one's string.
        record.id.~UnkPooledId();
        record.id.data = path_id.data;
        path_id.data = nullptr;
        record.field_0x8.x = x;
        record.field_0x8.y = y;
        record.field_0x8.z = z;
        request.field_0xc = first;
        request.field_0x10 = second;
        request.field_0x0 = 7;
        request.field_0x4 = value;
        request.field_0x8 = fn_7100fdc468(static_cast<UnkTuneMgrView_b0019*>(MusicManager_l091040()),
                                          reinterpret_cast<const u64*>(&record));
        void* manager = MusicManager_l091040();
        u32* zero = &g_unk_717274f508;
        if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_717274f510), __ATOMIC_ACQUIRE) & 1), 0)) {
            if (__cxa_guard_acquire(&g_unk_717274f510)) {
                *zero = 0;
                __cxa_guard_release(&g_unk_717274f510);
            }
        }
        alignas(8) u32 mode = *zero;
        fn_7100fd54c4(manager, id, &request, &mode);
    }
    return 0;
}
