// sound::CMusicManager::CTunableMusicManager's unit: plays the music a name stands for, filling its two
// requests with the caller's settings and handing each one that has files to its slot.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkMusicKind_l08cdc0.h"
#include "game/UnkMusicMode.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicBlock_7100fd73a4.h"
#include "types.h"

using base::global::CStrId;

struct UnkMusicRequest;
struct UnkMusicRequest_l08cdc0;
struct UnkMusicSlotOwner_fd8720;
struct UnkMusicSlots_b0019;

bool fn_7100fd90d8(f32 a, f32 b, void* music, const base::global::CRntString* name, u32 channel,
                   const UnkMusicMode* mode, u32 e, u32 f, void* g) {
    auto* self = static_cast<UnkMusicManager*>(music);
    if (name->length == 0)
        return false;
    if (mode->kind & 4) {
        for (u32 i = 0; i < self->slot_count; ++i)
            fn_7100fd8720(reinterpret_cast<UnkMusicSlotOwner_fd8720*>(self), i);
    }
    UnkMusicBlock_7100fd73a4 requests[2];
    {
        CStrId id(*name, true);
        fn_7100fd73a4(self, &id, reinterpret_cast<UnkMusicRequest*>(&requests[0]),
                      reinterpret_cast<UnkMusicRequest*>(&requests[1]));
    }
    for (s32 slot = 0; slot < 2; ++slot) {
        UnkMusicBlock_7100fd73a4& request = requests[slot];
        if (request.field_0x28.count != 0) {
            if (b >= 0.0f)
                request.field_0x10 = b;
            if (a >= 0.0f)
                request.field_0xc = a;
            if (e != 0)
                request.field_0x4 = e;
            request.field_0x20 = f;
            request.field_0x0 = channel;
            request.field_0x50 = g;
            fn_7100fd5d7c(reinterpret_cast<UnkMusicSlots_b0019*>(self), slot,
                          reinterpret_cast<const u64*>(&request.field_0x58));
            fn_7100fd54c4(self, slot, reinterpret_cast<UnkMusicRequest_lfd54c4&>(request), mode->kind);
        }
    }
    if (requests[0].field_0x28.count == 0 && requests[1].field_0x28.count == 0)
        return false;
    return true;
}
