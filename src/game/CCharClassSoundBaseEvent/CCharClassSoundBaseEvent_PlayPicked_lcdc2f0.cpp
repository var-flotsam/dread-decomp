// CCharClassSoundBaseEvent's unit (tools/tu_map.py unit 2296): plays one of up to eight sound paths, picked
// at random among those set, on the target's entity from a shared description, then fades the started sound
// when a fade time is given; returns the sound's handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU101.h"
#include "game/UnkTU102.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

struct UnkCharClassSoundEvent_b0080;

struct UnkSoundEntity_lcdc2f0 {
    u8 pad_0x0[0x1b5];
    bool field_0x1b5;
};

// What the event plays on.
struct UnkSoundTarget_lcdc2f0 {
    UnkSoundEntity_lcdc2f0* entity;
};

// The event hands its paths over untyped.
// CLEANUP(steering): padding: the statics of a unit that has unwritten ones beside them
static inline const CFilePathStrId& PathOf(const void* path) {
    return *static_cast<const CFilePathStrId*>(path);
}

// A path is set when its text has more than one character.
// CLEANUP(steering): padding: the statics of a unit that has unwritten ones beside them
static inline bool IsSet(const void* path) {
    return PathOf(path).data->String().length > 1;
}

// The path's string, counting the read.
// CLEANUP(steering): padding: the statics of a unit that has unwritten ones beside them
static inline const CRntString& StringOf(const CFilePathStrId& path) {
    ++path.data->reads;
    return path.data->String();
}

// CLEANUP(steering): padding: the statics of a unit that has unwritten ones beside them
static inline bool SameText(const CRntString& a, const CRntString& b) {
    return a.key == b.key;
}

// The first set path from the picked one on, or the first path.
// CLEANUP(steering): padding: the statics of a unit that has unwritten ones beside them
static inline const void* PickPath_lcdc2f0(const void* const (&paths)[8], int pick) {
    if (IsSet(paths[0]) && pick < 1)
        return paths[0];
    if (IsSet(paths[1]) && pick < 2)
        return paths[1];
    if (IsSet(paths[2]) && pick < 3)
        return paths[2];
    if (IsSet(paths[3]) && pick < 4)
        return paths[3];
    if (IsSet(paths[4]) && pick < 5)
        return paths[4];
    if (IsSet(paths[5]) && pick < 6)
        return paths[5];
    if (pick < 7 && IsSet(paths[6]))
        return paths[6];
    return IsSet(paths[7]) ? paths[7] : paths[0];
}

// CLEANUP(steering): padding: the statics of a unit that has unwritten ones beside them
static inline base::snd::SoundHandle PlayDesc_lcdc2f0(UnkSoundEntity_lcdc2f0* entity, UnkSoundDesc& desc,
                                                      const CStrId& event, bool c, bool d) {
    return fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(entity), &desc, const_cast<CStrId*>(&event), c, d,
                         true);
}

// CLEANUP(steering): padding: stands in for the 8 bytes (another static's guard) between the guard and the desc
base::snd::SoundHandle fn_7100cdc2f0(UnkCharClassSoundEvent_b0080* self, const void* a10, const void* a18,
                             const void* a20, const void* a28, const void* a30, const void* a38, const void* a40,
                             f32 f58, f32 f5c, f32 f60, f32 f64, f32 f68, f32 f70, f32 f74, f32 f7c,
                             const void* a48, const void* a90, const CStrId* id, const void* a88, bool b6c,
                             u32 u98, bool b80, bool b81, f32 f78, void* arg) {
    UnkSoundTarget_lcdc2f0* target = static_cast<UnkSoundTarget_lcdc2f0*>(arg);
    if (!target->entity || target->entity->field_0x1b5)
        return g_unk_7108b6c460;

    base::snd::SoundHandle handle;
    handle.ref = nullptr;
    handle.serial = -1;
    const void* paths[8] = {a10, a18, a20, a28, a30, a38, a40, a48};
    if (IsSet(paths[0])) {
        int count = 0;
        for (int i = 0; i < 8; i++) {
            if (IsSet(paths[i]))
                count++;
        }
        const void* path = PickPath_lcdc2f0(paths, rand() % count);

        f32 value = f64;
        if (f68 > f64) {
            f32 t = (rand() & 0x7fff) * (1.0 / 32767.0);
            value = (f68 - f64) * t + f64;
        }

        if (!SameText(StringOf(GameManagerIdTable().field_0x5f8), StringOf(PathOf(path)))) {
            static UnkSoundDesc s_desc;
            s_desc.kind.field_0x0 = u98;
            s_desc.path = PathOf(path);
            const CStrId* name = static_cast<const CStrId*>(a88);
            if (name->data == &g_string_pool->empty)
                name = &GameManagerIdTable().field_0xd90;
            s_desc.kind.field_0x4 = fn_7100106820(name->Text());
            s_desc.field_0x38 = f58;
            s_desc.field_0x3c = f5c;
            s_desc.field_0x6d = f60 > f5c;
            s_desc.field_0x40 = f60;
            s_desc.field_0x44 = value;
            s_desc.field_0x6c = false;
            s_desc.field_0x4c = f70;
            s_desc.field_0x6e = b81;
            s_desc.field_0x5c = f7c;
            handle = PlayDesc_lcdc2f0(target->entity, s_desc, CStrId(*id), b6c, b80);
            if (handle.Get() && f78 >= 0.0f)
                fn_7100d7c510(reinterpret_cast<UnkShipRechargeEntity_b49a4*>(target->entity), &handle, f74, f78);
        }
    }
    return handle;
}

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x8];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: stands in for the 8 bytes (another static's guard) between the guard and the desc
void refl_UnkStaticsUse_7100cdc2f0(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}
