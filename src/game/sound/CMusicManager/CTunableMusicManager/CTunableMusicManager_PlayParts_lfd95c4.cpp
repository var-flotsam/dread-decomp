// sound::CMusicManager::CTunableMusicManager's unit: builds a request for each part of a music definition
// that plays on slot 0 or 1 and hands it to that slot.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCopyVec_b56.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/UnkMusicMode.h"
#include "game/UnkTU2640.h"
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

// A music request (0x60 bytes).
struct UnkMusicRequest_lfd95c4 {
    u32 field_0x0 = 0;
    u32 field_0x4 = 1;
    f32 field_0x8 = 1.0f;
    f32 field_0xc = 0.0f;
    f32 field_0x10 = 0.0f;
    f32 field_0x14 = 1.0f;
    u32 field_0x18 = 0;
    u32 field_0x1c = 0;
    u32 field_0x20 = 0;
    u8 field_0x24 = 0;
    bool field_0x25 = false;
    bool field_0x26 = true;
    UnkMusicPathList_l08cdc0 paths;  // 0x28
    void* field_0x50 = nullptr;
    CStrId name{g_empty_text, true};  // 0x58
};
static_assert(sizeof(UnkMusicRequest_lfd95c4) == 0x60, "UnkMusicRequest_lfd95c4 layout");

// A word taken by value; its copy constructor makes a caller pass a copy's address.
struct UnkMusicKind_l08cdc0 {
    u32 value;
    UnkMusicKind_l08cdc0(u32 v) : value(v) {}
    UnkMusicKind_l08cdc0(const UnkMusicKind_l08cdc0& other) : value(other.value) {}
};

// One part of a music definition (0x50 bytes).
struct UnkMusicPart_fd95c4 {
    u32 slot;  // the slot it plays on
    u8 pad_0x4[0x4];
    UnkMusicPath_l08cdc0* paths;  // 0x8
    u32 path_count;               // 0x10
    u8 pad_0x14[0x1c];
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    u32 field_0x40;
    u32 field_0x44;
    u32 field_0x48;
    bool field_0x4c;
};
static_assert(sizeof(UnkMusicPart_fd95c4) == 0x50, "UnkMusicPart_fd95c4 layout");

// A music definition: its parts.
struct UnkMusicDef_fd95c4 {
    UnkMusicPart_fd95c4* parts;
    u32 count;
};

struct UnkMusicSlotOwner_fd8720;
struct UnkMusicSlots_b0019;

bool fn_7100fd95c4(f32 a, f32 b, void* music, UnkMusicDef_fd95c4* def, u32 channel, const UnkMusicMode* mode, u32 e,
                   u32 f, void* g) {
    auto* self = static_cast<UnkMusicManager*>(music);
    if (mode->kind & 4) {
        for (u32 i = 0; i < self->slot_count; ++i)
            fn_7100fd8720(reinterpret_cast<UnkMusicSlotOwner_fd8720*>(self), i);
    }

    u64 i = 0;
    bool played = false;
    for (; i < def->count; ++i) {
        const UnkMusicPart_fd95c4& part = def->parts[i];
        if (part.slot > 1)
            continue;

        UnkMusicRequest_lfd95c4 request;
        request.name = *fn_7100fed648(reinterpret_cast<UnkIdObject_lfd9aa0*>(def));
        request.field_0x4 = e != 0 ? e : part.field_0x48;
        request.field_0x10 = b >= 0.0f ? b : part.field_0x30;
        request.field_0xc = a >= 0.0f ? a : part.field_0x34;
        request.field_0x8 = part.field_0x38;
        request.field_0x14 = part.field_0x3c;
        request.field_0x18 = part.field_0x40;
        request.field_0x0 = channel;
        request.field_0x25 = part.field_0x4c;
        request.field_0x20 = f;
        request.field_0x50 = g;
        for (u64 j = 0; j < part.path_count; ++j) {
            const UnkMusicPath_l08cdc0& source = part.paths[j];
            UnkMusicPath_l08cdc0& path = request.paths.Add();
            path.path = source.path;
            path.field_0x10 = source.field_0x10;
            path.field_0x8 = source.field_0x8;
            path.field_0xc = source.field_0xc;
        }
        fn_7100fd5d7c(reinterpret_cast<UnkMusicSlots_b0019*>(self), part.slot,
                      reinterpret_cast<const u64*>(&request.name));
        fn_7100fd54c4(self, part.slot, reinterpret_cast<const UnkMusicRequest_l08cdc0*>(&request), mode->kind);
        played = true;
    }
    return played;
}
