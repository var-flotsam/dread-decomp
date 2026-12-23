// Unit 437 (CAimComponent): while the owner has the central unit energy item or the tunable flag is set, drives
// the aim action sent to the owner's animation (+0x220) from the gun's flag (+0x128). Names and layouts are
// placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CGunComponent.h"
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "types.h"

extern u8 g_tunable_autofocus_aim_camera_ctrl[];
extern u8 g_unk_71726b16d0[];
const base::global::CStrId& fn_7100323590();

struct UnkInventory;

static inline const CGameBBPropID& GetQualifiedId_l350da0(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

struct UnkAimGun_l350da0 {
    u8 pad_0x0[0x128];
    bool field_0x128;
};

struct UnkAimOwner_l350da0 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
    u8 pad_0x228[0x270 - 0x228];
    UnkInventory* inventory;  // 0x270
    u8 pad_0x278[0x2a8 - 0x278];
    UnkAimGun_l350da0* gun;  // 0x2a8
    u8 pad_0x2b0[0x2e0 - 0x2b0];
    UnkAbilitySet* abilities;  // 0x2e0
};

struct UnkAimComponent_l350da0 {
    u8 pad_0x0[0x30];
    UnkAimOwner_l350da0* owner;  // 0x30
    u8 pad_0x38[0x6a0 - 0x38];
    bool field_0x6a0;
    bool field_0x6a1;
};

struct UnkAimAbility_l350da0 {
    void (**vtable)(UnkAimAbility_l350da0*, bool);
    u8 pad_0x8[0x18];
    struct State {
        u8 pad_0x0[0x10];
        s32 id;
    }* state_holder;  // 0x20
    u8 pad_0x28[0xb4 - 0x28];
    s32 state;
};

using base::reflection::UnkReflTypeIdArg;

static inline bool Send(void* animation, u64 hash, UnkReflTypeIdArg* mode, UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = base::global::timeline::AllLayers().bits;
    return CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull, mode, &g_action_blend_time_default, &g_anim_time_ref_start, mask);
}

void fn_7100350da0(UnkAimComponent_l350da0* self) {
    UnkInventory* inventory = self->owner->inventory;
    if (!(inventory && fn_71011428bc(inventory, GetQualifiedId_l350da0(g_unk_717275ac18))) && !g_tunable_autofocus_aim_camera_ctrl[0x21])
        return;
    void* animation = self->owner->animation;
    if (!animation)
        return;
    if (!self->owner->gun)
        return;
    if (!fn_710083cd30(reinterpret_cast<UnkComponent_710035131c*>(self->owner->gun)))
        return;
    bool playing = self->field_0x6a1;
    bool gun_flag = self->owner->gun->field_0x128;
    switch (playing) {
        // Declared before the first case label: no lifetime markers, so each keeps a slot of its own.
        UnkReflTypeIdArg modeC, maskC, modeD, maskD;
        f32 vec[3];
        UnkReflTypeIdArg modeA, maskA, modeB, maskB;
    default:
        if (!gun_flag)
            return;
        if (self->field_0x6a0) {
            bool ok = Send(animation, 0x705923660309e254ull, &modeA, &maskA);
            self->field_0x6a1 = !ok;
            if (self->field_0x6a1)
                return;
        } else {
            bool ok = Send(animation, 0x3e131c8615ef65ddull, &modeB, &maskB);
            self->field_0x6a1 = !ok;
            if (!ok)
                return;
        }
        fn_7100e03a78(g_unk_7101d47310, g_unk_71726b16d0);
        return;

    case false:
    if (gun_flag)
        return;
    if (self->field_0x6a0) {
        self->field_0x6a1 = Send(animation, 0x8850a87511d11b15ull, &modeC, &maskC);
    } else {
        self->field_0x6a1 = Send(animation, 0x6b92bbd90192c677ull, &modeD, &maskD);
        if (!self->field_0x6a1)
            return;
        if (fn_7100df5740(g_unk_7101d47310) && self->owner->abilities) {
            auto* ability = reinterpret_cast<UnkAimAbility_l350da0*>(fn_71003012f8(self->owner->abilities, fn_7100323590()));
            if (ability) {
                s32 state = ability->state;
                if (state == 7) {
                    if (!ability->state_holder)
                        goto done;
                    state = ability->state_holder->id;
                }
                if (state == 6)
                    ability->vtable[0xa0 / 8](ability, true);
            }
        }
    done:;
    }
    if (self->field_0x6a1) {
        const f32* m = reinterpret_cast<const f32*>(&fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(reinterpret_cast<u8*>(self->owner) + 0x38)));
        vec[0] = m[2];
        vec[1] = m[6];
        vec[2] = m[10];
        fn_7100e038b0(g_unk_7101d47310, g_unk_71726b16d0, reinterpret_cast<UnkVec*>(vec), 0);
    }
    }
}
