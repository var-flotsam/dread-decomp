// CCharClassPlayMusicEvent: plays the event's music file. A ".wav" file goes to the music manager as a
// one-path request named "MusicEvent"; anything else is played directly by name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/UnkCopyVec_b56.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "game/CBossAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/UnkMusicMode.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

struct UnkPlayMusicEvent {
    void* vtable;
    u8 unk_0x8[0x8];
    CFilePathStrId path;  // 0x10
    u32 field_0x18;
    f32 volume;  // 0x1c
    bool bLoop;
    f32 fFadeInTime;
};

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

struct UnkMusicRequest_l08cdc0 {
    u32 field_0x0 = 0;
    u32 field_0x4 = 1;
    f32 field_0x8 = 1.0f;
    u32 field_0xc = 0;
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
static_assert(sizeof(UnkMusicRequest_l08cdc0) == 0x60, "UnkMusicRequest_l08cdc0 layout");

// A word taken by value; its copy constructor makes a caller pass a copy's address.
struct UnkMusicKind_l08cdc0 {
    u32 value;
    UnkMusicKind_l08cdc0(u32 v) : value(v) {}
    UnkMusicKind_l08cdc0(const UnkMusicKind_l08cdc0& other) : value(other.value) {}
};

// The music manager, created on first use.
static inline void* MusicManager_lccb2cc() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

// A path's text, counting the read.
inline const char* PathText_lccb2cc(const CFilePathStrId& path) {
    ++path.data->reads;
    return path.data->string.data ? path.data->string.data : g_empty_text;
}

// A path's whole string, counting the read.
inline const CRntString* PathString_lccb2cc(const CFilePathStrId& path) {
    ++path.data->reads;
    return &path.data->string;
}

// A mode word taken by value; its copy constructor makes a caller pass a copy's address.
struct UnkMusicModeValue_lccb2cc : UnkMusicMode {
    UnkMusicModeValue_lccb2cc(u32 v) { kind = v; }
    UnkMusicModeValue_lccb2cc(const UnkMusicModeValue_lccb2cc& other) : UnkMusicMode() { kind = other.kind; }
};

// Plays a file directly by name.
static inline void PlayByName_lccb2cc(void* manager, const CRntString* name, u32 slot,
                                      UnkMusicModeValue_lccb2cc mode, f32 fade) {
    fn_7100fd90d8(-1.0f, fade, manager, name, slot, &mode, 0, 0, nullptr);
}

void fn_7100ccb2cc(UnkPlayMusicEvent* self) {
    if (self->path.data == &g_file_path_pool->empty)
        return;
    if (strstr(PathText_lccb2cc(self->path), ".wav")) {
        UnkMusicRequest_l08cdc0 request;
        request.name.ReleaseAndTake(CStrId("MusicEvent", true));
        UnkMusicPath_l08cdc0& entry = request.paths.Add();
        entry.path = self->path;
        entry.field_0x10 = self->bLoop ? -1 : 1;
        request.field_0x10 = self->fFadeInTime;
        request.field_0x0 = self->field_0x18;
        request.field_0x8 = self->volume;
        fn_7100fd54c4(MusicManager_lccb2cc(), 0, &request, 0x20);
    } else {
        void* manager = MusicManager_lccb2cc();
        const CRntString* name = PathString_lccb2cc(self->path);
        PlayByName_lccb2cc(manager, name, self->field_0x18, 0x20, self->fFadeInTime);
    }
}
