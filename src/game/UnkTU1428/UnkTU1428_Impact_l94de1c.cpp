// The morph ball movement's unit (tools/tu_map.py unit 1428): reacts to a hit against the ball, spawning an
// impact effect turned to the contact normal, stopping the rolling sound, notifying the game and playing the
// impact sound.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkAtExit.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/CAutclastChargeAttack.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkGameManager.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU101.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2739.h"
#include "game/UnkVec.h"
#include "game/UnkXformNode.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkBallActor_l9459b8;

// Stops a sound the actor plays (in CEntity's unit).
void fn_7100d7c558(UnkBallActor_l9459b8* actor, base::snd::SoundHandle* handle, f32 fade, f32 delay);

struct UnkMorphBall_l94c19c;
struct UnkCollisionHit_l94c19c;
void fn_710094c51c(UnkMorphBall_l94c19c* self, UnkCollisionHit_l94c19c* hit, base::math::Vector3* position);

struct UnkBallHit_l94de1c {
    u8 pad_0x0[0x20];
    base::math::Vector3 field_0x20;
    base::math::Vector3 field_0x2c;
    base::math::Vector3 position;  // 0x38
    u8 pad_0x44[0x960 - 0x44];
    u8 contact[0x14];              // 0x960
    base::math::Vector3 point;     // 0x974
    u8 pad_0x980[0xc];
    base::math::Vector3 normal;    // 0x98c
    u8 pad_0x998[4];
    u32 flags;                     // 0x99c
    s32 kind;                      // 0x9a0
};
static_assert(__builtin_offsetof(UnkBallHit_l94de1c, kind) == 0x9a0, "layout");

struct UnkMorphBall_l94de1c {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* actor;  // 0x30
    u8 pad_0x38[0x2288 - 0x38];
    s32 mode;  // 0x2288
    u8 pad_0x228c[0x2340 - 0x228c];
    base::snd::SoundHandle roll_sound;  // 0x2340
    u8 pad_0x2350[0x2540 - 0x2350];
    bool hard_landing;  // 0x2540
    u8 pad_0x2541[0x2590 - 0x2541];
    CFilePathStrId impact_fx;       // 0x2590
    CFilePathStrId hard_impact_fx;  // 0x2598
    u8 pad_0x25a0[0x25c8 - 0x25a0];
    u8 event_key[8];  // 0x25c8
};
static_assert(__builtin_offsetof(UnkMorphBall_l94de1c, event_key) == 0x25c8, "layout");

struct UnkSoundRefView_l94de1c {
    void* sound;
    s64 serial;
};

static inline bool Playing(const base::snd::SoundHandle& handle) {
    const UnkSoundRefView_l94de1c* ref = reinterpret_cast<const UnkSoundRefView_l94de1c*>(handle.ref);
    return ref && ref->serial == handle.serial && handle.serial != -1 && ref->sound;
}

static inline UnkModelManager* ModelManager() {
    UnkModelManager* m = g_unk_71726b0cd8;
    if (!m) {
        m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return m;
}

// Statics of this unit that aren't reconstructed: padding that puts the sound description at its original
// offset from the path in the unit's merged globals.
namespace {
alignas(8) char unk_statics_0[0x68];
alignas(8) char unk_statics_1[0x68];
alignas(8) char unk_statics_2[0x60];
alignas(8) char unk_statics_3[0x60];
alignas(8) char unk_statics_4[0x60];
alignas(8) char unk_statics_5[0x60];
alignas(8) char unk_statics_6[0x60];
char unk_statics_anchor;
}  // namespace
void refl_UnkStaticsUse_710094de1c(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's statics between the path and the sound description
void fn_710094de1c(UnkMorphBall_l94de1c* self, UnkBallHit_l94de1c* hit) {
    {
        u64 result = 0;
        if (fn_71010d9638(reinterpret_cast<UnkMove_b152*>(self),
                          reinterpret_cast<UnkHitInfo_b152*>(hit->contact), &result))
            return;
    }
    fn_710094c51c(reinterpret_cast<UnkMorphBall_l94c19c*>(self),
                  reinterpret_cast<UnkCollisionHit_l94c19c*>(hit->contact), &hit->position);
    hit->field_0x20 = base::math::Vector3(0.0f, 0.0f, 0.0f);
    hit->field_0x2c = base::math::Vector3(0.0f, 0.0f, 0.0f);
    base::math::Vector3 normal = hit->normal;
    bool strong = (hit->flags & 0x40) != 0;
    s32 kind = hit->kind;
    bool hard = kind == 0xe && strong;
    self->hard_landing = self->mode == 1 ? false : kind == 0xf && strong;

    f32 angle = atan2f(1.0f, 0.0f) - atan2f(normal.y, -normal.x);
    if (angle < 0.0f)
        angle += 6.283185307179586;

    UnkModelManager* manager = ModelManager();
    const CFilePathStrId* effect = hard ? &self->hard_impact_fx : &self->impact_fx;
    base::math::Vector3 position = hit->point;
    base::math::Vector3 rotation(0.0f, 0.0f, angle);
    base::math::Vector3 scale(1.0f, 1.0f, 1.0f);
    if (UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, effect, false, true)) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, &rotation);
        fx->vtable->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, false);
        fx->vtable->set_speed(fx, 1.0f);
        fn_71011a9bb4(manager, fx);
    }

    if (Playing(self->roll_sound)) {
        fn_7100d7c558(reinterpret_cast<UnkBallActor_l9459b8*>(self->actor), &self->roll_sound, 0.0f, 0.0f);
        self->roll_sound = g_unk_7108b6c460;
    }

    fn_7100e038b0(g_unk_7101d47310, self->event_key, reinterpret_cast<UnkVec*>(&normal), 0);

    static const CFilePathStrId s_path("actors/samus/impact_hard_02.wav", true);
    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 0;
    s_desc.path = s_path;
    s_desc.field_0x6d = true;
    s_desc.field_0x38 = 0.6f;
    s_desc.field_0x3c = 500.0f;
    s_desc.field_0x40 = 5000.0f;
    s_desc.field_0x44 = 0.8f;
    fn_7100d7c374(self->actor, &s_desc, &CStrId::Empty(), false, true, true);
}
