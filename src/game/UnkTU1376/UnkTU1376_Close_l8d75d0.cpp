// UnkTU1376 (CDoorLifeComponent's unit): the door's close handler. Plays the close animation unless it or its
// partner plays already, resets the door's colours, and turns the player towards the door when the player is
// inside its bounds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/color/CColor4F.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CActorComponent.h"
#include "game/CCharClassLightingComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSlots.h"
#include "game/UnkStruct_71727313d4.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU253.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::color::CColor4F;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkDoorLife_l8d0250;
extern const u64 g_unk_710164b0b0;

struct UnkDoorGfx_l8d75d0 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;  // 0x138
};

struct UnkDoorHolder_l8d75d0 {
    u8 pad_0x0[0x50];
    UnkDoorGfx_l8d75d0* gfx;  // 0x50
};

struct UnkDoorOwner_l8d75d0 {
    u8 pad_0x0[0x30];
    base::global::CStrId name;  // 0x30
    u8 pad_0x38[0x220 - 0x38];
    UnkAnimationComponent* animation;  // 0x220
    UnkDoorHolder_l8d75d0* holder;     // 0x228
    u8 pad_0x230[0x2a0 - 0x230];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkDoorDef_l8d75d0 {
    u8 pad_0x0[0x140];
    f32 light[4];  // 0x140
};

static inline CVector3D MakeVector(f32 x, f32 y, f32 z) {
    CVector3D v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

struct UnkDoorPlayer_l8d75d0 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0x54 - 0x48];
    f32 y;
    u8 pad_0x58[0x64 - 0x58];
    f32 z;
    u8 pad_0x68[0x1d8 - 0x68];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x200 - 0x1e0];
    UnkForcedMovementTarget_A5_b68* movement;  // 0x200

    CVector3D Position() const { return MakeVector(x, y, z); }
};

struct UnkDoorLife_l8d75d0 {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8d75d0* owner;  // 0x30
    u8 pad_0x38[0x624 - 0x38];
    f32 field_0x624;
    u8 pad_0x628[0x698 - 0x628];
    f32 field_0x698;
    u8 pad_0x69c[0x6ac - 0x69c];
    bool field_0x6ac;
    bool field_0x6ad;
    bool field_0x6ae;
    u8 pad_0x6af[0x6e8 - 0x6af];
    CColor4F field_0x6e8;
    CColor4F field_0x6f8;
    CColor4F field_0x708;
    u8 pad_0x718[0x8c8 - 0x718];
    u8 watchers[0x9f8 - 0x8c8];  // 0x8c8
    UnkDoorDef_l8d75d0* def;     // 0x9f8
    u8 pad_0xa00[0xa10 - 0xa00];
    u32 field_0xa10;
};
static_assert(__builtin_offsetof(UnkDoorLife_l8d75d0, field_0x6e8) == 0x6e8, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d75d0, def) == 0x9f8, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d75d0, field_0xa10) == 0xa10, "layout");

static inline bool IsPlaying(UnkAnimationComponent* animation, const base::global::CStrId& id) {
    return fn_710117ae38(animation, id.data->Key(), false);
}

static inline void Send(UnkAnimationComponent* animation, u64 hash, base::reflection::UnkReflTypeIdArg* mode,
                        base::reflection::UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, mask);
}

// Sets the slot colour at once, or fades to it.
static inline void SetSlot(u32 slot, UnkSlots* slots, u32 kind, base::math::CVector4D* colour) {
    fn_71001c2764(slots, slot, kind, colour, 1, true);
}

static inline void FadeSlot(u32 slot, UnkSlots* slots, u32 kind, base::math::CVector4D* colour) {
    fn_71001c2ec0(slots, slot, kind, colour, 0.15f, 1);
}

// The x and y of a point.
static inline void Project(CVector2D* out, const CVector3D& point) {
    fn_710007b430(out, &point);
}

void fn_71008d75d0(UnkDoorLife_l8d75d0* self) {
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
    fn_71008d1944(reinterpret_cast<UnkDoor_b0251*>(self), false);
    self->field_0x6ac = false;
    self->field_0x6ae = false;
    self->field_0x624 = -1.0f;

    if (UnkAnimationComponent* animation = self->owner->animation) {
        if (!IsPlaying(animation, GameManagerIdTable().field_0xb08) &&
            !IsPlaying(animation, GameManagerIdTable().field_0xb10)) {
            Send(animation, GameManagerIdTable().field_0xb08.data->Key(), &mode, &mask);
            fn_71008d07f8(reinterpret_cast<UnkDoorLife_l8d0250*>(self));
            if (self->owner->collision)
                CCollisionComponent_SyncAnimationColliderTracks(self->owner->collision);
            fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &g_unk_710164b0b0, false);
        }
        self->field_0x6ae = true;

        UnkDoorHolder_l8d75d0* holder = self->owner->holder;
        if (holder && holder->gfx) {
            UnkDoorGfx_l8d75d0* gfx = holder->gfx;
            if (self->field_0xa10 != 0xffffffff) {
                if (fn_710024fb2c(reinterpret_cast<UnkActivatable_b48*>(self))) {
                    FadeSlot(self->field_0xa10, gfx->slots, 0,
                             reinterpret_cast<base::math::CVector4D*>(&g_unk_71727313d4));
                    FadeSlot(self->field_0xa10, gfx->slots, 1,
                             reinterpret_cast<base::math::CVector4D*>(&g_unk_71727313d4.field_0x10));
                    FadeSlot(self->field_0xa10, gfx->slots, 3,
                             reinterpret_cast<base::math::CVector4D*>(&g_unk_71727313d4.field_0x20));
                } else {
                    SetSlot(self->field_0xa10, gfx->slots, 0,
                            reinterpret_cast<base::math::CVector4D*>(&g_unk_71727313d4));
                    SetSlot(self->field_0xa10, gfx->slots, 1,
                            reinterpret_cast<base::math::CVector4D*>(&g_unk_71727313d4.field_0x10));
                    SetSlot(self->field_0xa10, gfx->slots, 3,
                            reinterpret_cast<base::math::CVector4D*>(&g_unk_71727313d4.field_0x20));
                }
            }
            if (UnkUnit2186Object* light = fn_71008d5d2c(self->owner)) {
                base::math::UnkVector4D v;
                v.x = self->def->light[0];
                v.y = self->def->light[1];
                v.z = self->def->light[2];
                v.w = self->def->light[3];
                fn_71008e7e98(reinterpret_cast<UnkLightingComponent2*>(light), &g_unk_710164b098, &v, 0.0f);
            }
        }
        self->field_0x6e8 = *reinterpret_cast<const CColor4F*>(&g_unk_71727313d4.field_0x0);
        self->field_0x6f8 = *reinterpret_cast<const CColor4F*>(&g_unk_71727313d4.field_0x10);
        self->field_0x708 = *reinterpret_cast<const CColor4F*>(&g_unk_71727313d4.field_0x20);
    }

    if (!IsPlayerOutsideDoorBounds(reinterpret_cast<UnkDoorLife*>(self))) {
        if (UnkDoorPlayer_l8d75d0* player = reinterpret_cast<UnkDoorPlayer_l8d75d0*>(fn_7100dec788(g_unk_7101d47310))) {
            UnkInputComponent* input = player->input;
            UnkForcedMovementTarget_A5_b68* movement = player->movement;
            if (input && movement) {
                CVector2D position;
                Project(&position, player->Position());
                CVector2D direction = {position.x > self->field_0x698 ? 1.0f : -1.0f, 0.0f};
                fn_7100872460(input, true, false, &self->owner->name);
                fn_71010db848(movement, &self->owner->name, &direction);
                self->field_0x6ad = true;
            }
        }
    }
    fn_7100874460(self->watchers, reinterpret_cast<UnkWeakTarget**>(&self->owner));
}
