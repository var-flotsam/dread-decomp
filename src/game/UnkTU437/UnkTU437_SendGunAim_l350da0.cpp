// Unit 437 (CAimComponent): while the owner has the central unit energy item or the tunable flag is set, starts
// and stops the aim's action on the owner's animation as the gun's flag (+0x128) changes, with its camera
// effect.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityOpticCamouflage.h"
#include "game/CAutofocusAimCameraCtrlTunable.h"
#include "game/CGunComponent.h"
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU437.h"
#include "game/UnkVec.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::reflection::UnkReflTypeIdArg;

__attribute__((visibility("hidden"))) extern u8 g_unk_71726b16d0[];  // the camera effect's preset

struct UnkAimTunable_l350da0 {
    u8 pad_0x0[0x21];
    bool field_0x21;
};

struct UnkAimGun_l350da0 {
    u8 pad_0x0[0x128];
    bool field_0x128;
};

struct UnkAimOwner_l350da0 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x220 - 0x78];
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
    bool playing;  // 0x6a1
};

struct UnkAimAbility_l350da0 {
    struct StateHolder {
        u8 pad_0x0[0x10];
        s32 state;
    };
    using StopFn = void (*)(UnkAimAbility_l350da0*, bool);

    StopFn* vtable;
    u8 pad_0x8[0x20 - 0x8];
    StateHolder* holder;  // 0x20
    u8 pad_0x28[0xb4 - 0x28];
    s32 state;  // 0xb4

    s32 State() const {
        s32 current = state;
        if (current == 7 && holder)
            current = holder->state;
        return current;
    }
    void Stop(bool now) { vtable[0xa0 / 8](this, now); }
};

// The item's qualified id, built on first use.
static inline const CGameBBPropID& QualifiedId(UnkPropertyEx<>& item) {
    CGameBBPropID& id = ItemQualifiedId(item);
    if (id.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&id, ItemSource(item), CStrId::Empty());
    return id;
}

static inline bool Send(void* animation, u64 action, UnkReflTypeIdArg* mode, UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = base::global::timeline::AllLayers().bits;
    return CAnimationComponent_SendActionToTrack(animation, action, 0xf4061ff25a2163d6ull, mode,
                                                 &g_action_blend_time_default, &g_anim_time_ref_start, mask);
}

// The matrix's third column: where its z axis points.
static inline CVector3D ZAxis(const base::math::Matrix44& m) {
    return {m.m[2], m.m[6], m.m[10]};
}

void fn_7100350da0(UnkSelf_710035131c* component) {
    auto* self = reinterpret_cast<UnkAimComponent_l350da0*>(component);
    UnkInventory* inventory = self->owner->inventory;
    if (!(inventory && fn_71011428bc(inventory, QualifiedId(g_unk_717275ac18))) &&
        !reinterpret_cast<UnkAimTunable_l350da0&>(g_tunable_autofocus_aim_camera_ctrl).field_0x21)
        return;
    void* animation = self->owner->animation;
    if (!animation || !self->owner->gun ||
        !fn_710083cd30(reinterpret_cast<UnkComponent_710035131c*>(self->owner->gun)))
        return;

    s32 playing = self->playing;
    bool gun_flag = self->owner->gun->field_0x128;
    switch (playing) {
        UnkReflTypeIdArg mode_a;
        UnkReflTypeIdArg mask_a;
        UnkReflTypeIdArg mode_b;
        UnkReflTypeIdArg mask_b;
    case 0:
        if (gun_flag)
            break;
        if (self->field_0x6a0) {
            self->playing = Send(animation, 0x8850a87511d11b15ull, &mode_a, &mask_a);
        } else {
            self->playing = Send(animation, 0x6b92bbd90192c677ull, &mode_b, &mask_b);
            if (self->playing && fn_7100df5740(g_unk_7101d47310)) {
                if (UnkAbilitySet* abilities = self->owner->abilities) {
                    auto* ability =
                        reinterpret_cast<UnkAimAbility_l350da0*>(fn_71003012f8(abilities, fn_7100323590()));
                    if (ability && ability->State() == 6)
                        ability->Stop(true);
                }
            }
        }
        if (self->playing) {
            UnkGameManager* manager = g_unk_7101d47310;
            CVector3D direction = ZAxis(fn_710002614c(&self->owner->transform));
            fn_7100e038b0(manager, g_unk_71726b16d0, reinterpret_cast<UnkVec*>(&direction), 0);
        }
        break;
        UnkReflTypeIdArg mode_c;
        UnkReflTypeIdArg mask_c;
        UnkReflTypeIdArg mode_d;
        UnkReflTypeIdArg mask_d;
    default:
        if (!gun_flag)
            break;
        if (self->field_0x6a0)
            self->playing = !Send(animation, 0x705923660309e254ull, &mode_c, &mask_c);
        else
            self->playing = !Send(animation, 0x3e131c8615ef65ddull, &mode_d, &mask_d);
        if (!self->playing)
            fn_7100e03a78(g_unk_7101d47310, g_unk_71726b16d0);
        break;
    }
}
