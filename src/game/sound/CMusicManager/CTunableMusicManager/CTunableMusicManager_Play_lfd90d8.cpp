// sound::CMusicManager::CTunableMusicManager's unit: plays the music a name stands for, filling its two
// requests with the caller's settings and handing each one that has files to its slot.
// Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkMusicMode.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// A track of a request: its file and two words (0x18 bytes).
struct UnkMusicTrack_fd90d8 {
    CFilePathStrId path;
    u64 field_0x8;
    u64 field_0x10;
};

struct UnkMusicTracks_fd90d8 : base::global::CRntVector<UnkMusicTrack_fd90d8> {
    explicit UnkMusicTracks_fd90d8(u32 flags) : base::global::CRntVector<UnkMusicTrack_fd90d8>(flags) {}
    ~UnkMusicTracks_fd90d8() { Free(); }
};

// A music request (0x60 bytes) as this function fills it.
struct UnkMusicRequest_fd90d8 {
    u32 channel = 0;
    u32 field_0x4 = 1;
    f32 field_0x8 = 1.0f;
    f32 field_0xc = 0.0f;
    f32 field_0x10 = 0.0f;
    f32 field_0x14 = 1.0f;
    u8 field_0x18[6] = {};
    u16 field_0x1e = 0;
    u32 field_0x20 = 0;
    u8 field_0x24[2] = {};
    bool field_0x26 = true;
    UnkMusicTracks_fd90d8 files{0xf};  // 0x28
    void* field_0x50 = nullptr;
    CStrId name{"", true};  // 0x58
};
static_assert(sizeof(UnkMusicRequest_fd90d8) == 0x60, "UnkMusicRequest_fd90d8 layout");

struct UnkMusicRequest;
struct UnkMusicRequest_l08cdc0;
struct UnkMusicSlotOwner_fd8720;
struct UnkMusicSlots_b0019;

// A word taken by value; its copy constructor makes a caller pass a copy's address.
struct UnkMusicKind_l08cdc0 {
    u32 value;
    UnkMusicKind_l08cdc0(u32 v) : value(v) {}
    UnkMusicKind_l08cdc0(const UnkMusicKind_l08cdc0& other) : value(other.value) {}
};

void fn_7100fd5d7c(UnkMusicSlots_b0019* self, u32 index, const u64* id);

bool fn_7100fd90d8(f32 a, f32 b, void* music, const base::global::CRntString* name, u32 channel,
                   const UnkMusicMode* mode, u32 e, u32 f, void* g) {
    auto* self = static_cast<UnkMusicManager*>(music);
    if (name->length == 0)
        return false;
    if (mode->kind & 4) {
        for (u32 i = 0; i < self->slot_count; ++i)
            fn_7100fd8720(reinterpret_cast<UnkMusicSlotOwner_fd8720*>(self), i);
    }
    UnkMusicRequest_fd90d8 requests[2];
    {
        CStrId id(*name, true);
        fn_7100fd73a4(self, &id, reinterpret_cast<UnkMusicRequest*>(&requests[0]),
                      reinterpret_cast<UnkMusicRequest*>(&requests[1]));
    }
    for (s32 slot = 0; slot < 2; ++slot) {
        UnkMusicRequest_fd90d8& request = requests[slot];
        if (request.files.count != 0) {
            if (b >= 0.0f)
                request.field_0x10 = b;
            if (a >= 0.0f)
                request.field_0xc = a;
            if (e != 0)
                request.field_0x4 = e;
            request.field_0x20 = f;
            request.channel = channel;
            request.field_0x50 = g;
            fn_7100fd5d7c(reinterpret_cast<UnkMusicSlots_b0019*>(self), slot,
                          reinterpret_cast<const u64*>(&request.name));
            fn_7100fd54c4(self, slot, reinterpret_cast<const UnkMusicRequest_l08cdc0*>(&request), mode->kind);
        }
    }
    if (requests[0].files.count == 0 && requests[1].files.count == 0)
        return false;
    return true;
}
