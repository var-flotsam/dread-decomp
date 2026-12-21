// Unit 2525 (base::reflection hint): the environment manager starts the music of a resource, unless the
// in-game state asks otherwise, and remembers it and its id. Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMask.h"
#include "game/UnkTU2553.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

void fn_7100fd95c4(UnkMgr_0xf18* manager, const u64* name, u32 kind, UnkMask mask, u32 c, u32 d, void* e, f32 a,
                   f32 b);

inline const UnkMask& UnkMaskNone_d854() {
    static UnkMask s asm("g_unk_717274f508");
    return s;
}

struct UnkMusicEntry_d854 {
    u8 pad_0x0[8];
    CStrId id;  // 0x8
    f32 field_0x10;
    f32 field_0x14;
    u32 field_0x18;
    u8 pad_0x1c[4];
};

struct UnkMusicRes_d854 {
    CStrId id;  // 0x0
    u64 field_0x8;
    u8 pad_0x10[0x28];
    u32 bit;  // 0x38
    u32 pad_0x3c;
    UnkMusicEntry_d854* entries;  // 0x40
    u32 count;  // 0x48
};

struct UnkEnvMgr_d854 {
    u8 pad_0x0[0x488];
    CStrId current;  // 0x488
    UnkMusicRes_d854* music;  // 0x490
};

struct UnkInGame_d854 {
    u8 pad_0x0[0x260];
    u32 field_0x260;
};

void fn_7100d8d854(UnkUnit2525_b51* manager, void* resource) {
    UnkEnvMgr_d854* self = reinterpret_cast<UnkEnvMgr_d854*>(manager);
    UnkMusicRes_d854* music = static_cast<UnkMusicRes_d854*>(resource);

    if (void* state = fn_7100deab70(g_unk_7101d47310, CRntString("INGAME"))) {
        if (static_cast<UnkInGame_d854*>(state)->field_0x260)
            return;
    }

    UnkMask mask = UnkMaskNone_d854();
    f32 first = -1.0f;
    f32 second = -1.0f;
    u32 c = 0;
    if (music && self->music) {
        mask = UnkMask(1u << self->music->bit);
        u64 key = self->music->id.data->Key();
        UnkMusicEntry_d854* it = music->entries;
        UnkMusicEntry_d854* end = it + music->count;
        while (it != end && it->id.data->Key() != key)
            ++it;
        if (it != end && it) {
            second = it->field_0x10;
            first = it->field_0x14;
            c = it->field_0x18;
        }
    }

    UnkMgr_0xf18* mgr = g_unk_71726bc560;
    if (!mgr) {
        void* block = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(block);
        mgr = g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(block);
    }
    if (music)
        fn_7100fd95c4(mgr, &music->field_0x8, 2, mask, c, 0, nullptr, first, second);
    else
        fn_7100fd7b44(reinterpret_cast<UnkMusicMgr_b0019*>(mgr), UnkMask(2), UnkMask(4), -1.0f);

    self->music = music;
    self->current = music ? music->id : CStrId::Empty();
}
