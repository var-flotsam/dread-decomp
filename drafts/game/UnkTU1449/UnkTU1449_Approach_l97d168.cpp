// Unit 1449: fn_710097d168 approaches a grapple point. Far from it, the grapple state gets the tunable's
// parameters; near it, the magnet glove request is sent when the owner holds the glove, else vf_0x70 runs.
// Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CAbilityGhostAura.h"
#include "game/CGrappleBeamComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CSamusGrappleMovementState.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkAirRequest_B71a6.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1450.h"
#include "types.h"

#include <cmath>

struct UnkTarget1449;
struct UnkGrappleState_l97d168;
struct UnkAirMoveState_B71a6;

struct UnkGrappleTunable_l97d168 {
    u8 pad_0x0[0x24];
    f32 field_0x24;
    u8 pad_0x28[0x34 - 0x28];
    f32 field_0x34;
    u8 pad_0x38[0x40 - 0x38];
    base::math::CVector2D field_0x40;
    u8 pad_0x48[0x4c - 0x48];
    f32 field_0x4c;
};

static inline const UnkGrappleTunable_l97d168& GrappleTunable_l97d168() {
    return reinterpret_cast<const UnkGrappleTunable_l97d168&>(g_tunable_samus_grapple_movement_state);
}

struct UnkGrappleSetup_l97d168 {
    base::math::CVector2D field_0x0;
    f32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
};

struct UnkHolder_l97d168 {
    u64 field_0x0;
    UnkGrappleState_l97d168* inner;
};

// The grapple state: owns the movement at +0x38, whose state table starts at +0x2d18.
#pragma pack(push, 4)
struct UnkMovement_l97d168 {
    u8 pad_0x0[0x2d18];
    u32 state_count;
    UnkAirMoveState_B71a6* states[1];  // 0x2d1c, 4-byte aligned
};
#pragma pack(pop)

struct UnkGrappleState_l97d168 {
    u8 pad_0x0[0x38];
    UnkMovement_l97d168* movement;
};

struct UnkAirMoveState_B71a6 {
    void* vtable;
    u8 pad_0x8[0x8];
    s32 kind;
};

struct UnkTransform_l97d168 {
    u8 pad_0x0[0x10];
    f32 x;
    u8 pad_0x14[0xc];
    f32 y;
    u8 pad_0x24[0xc];
    f32 z;
};

struct UnkSlot_l97d168 {
    u8 pad_0x0[0x10];
    UnkTarget1449* target;
};

struct UnkGun_l97d168 {
    u8 pad_0x0[0x1888];
    UnkSlot_l97d168* slot;
};

struct UnkOwner_l97d168 {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;
};

struct UnkApproach_l97d168 {
    virtual void vf_0x0();
    UnkHolder_l97d168* holder;  // 0x8
    u8 pad_0x10[0x230 - 0x10];
    UnkAirWords_B71a6 words;  // 0x230
};

typedef base::math::Vector3 (*UnkPointFn_l97d168)(UnkPositionSource_b0249* self);
typedef void (*UnkFallbackFn_l97d168)(UnkApproach_l97d168* self, UnkTransform_l97d168* xform);

void fn_710099c184(UnkGrappleState_l97d168* self, UnkTransform_l97d168* xform);
void fn_710099c364(UnkGrappleState_l97d168* self, UnkTransform_l97d168* xform, const UnkGrappleSetup_l97d168* setup,
                   bool flag);
void fn_710097d3f8(UnkApproach_l97d168* self, UnkTransform_l97d168* xform);
UnkGun_l97d168* fn_710097f1f8(UnkUnit1452_b56* self);
UnkOwner_l97d168* fn_710097f1a8(UnkUnit1452_b56* self);
bool fn_71009a64cc(UnkAirMoveState_B71a6* state, const UnkAirWords_B71a6* words, s32 a, UnkAirRequest_B71a6* req,
                   s32 b);

// CLEANUP(steering): barrier: the byte size, not the count, is tested for zero and counted down to zero
static inline UnkAirMoveState_B71a6* FindState_l97d168(UnkMovement_l97d168* self, s32 kind) {
    u64 size = (u64)self->state_count * sizeof(UnkAirMoveState_B71a6*);
    asm("" : "+r"(size));
    if (size == 0)
        return nullptr;
    UnkAirMoveState_B71a6** it = self->states;
    for (; size != 0; ++it, size -= sizeof(*it)) {
        if ((*it)->kind == kind)
            return *it;
    }
    return nullptr;
}

static inline const CGameBBPropID& ItemId_l97d168(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

// CLEANUP(steering): barrier: see FindState_l97d168
void fn_710097d168(UnkApproach_l97d168* self, UnkTransform_l97d168* xform) {
    UnkGrappleState_l97d168* grapple = self->holder ? self->holder->inner : nullptr;
    fn_710099c184(grapple, xform);
    UnkUnit1452_b56* unit = reinterpret_cast<UnkUnit1452_b56*>(self);
    UnkPositionSource_b0249* source = fn_710097f1e0(unit);
    f32 dist;
    {
        base::math::Vector3 point =
            reinterpret_cast<UnkPointFn_l97d168*>(*reinterpret_cast<void***>(source))[0x188 / 8](source);
        base::math::CVector3D delta = {point.x - xform->x, point.y - xform->y, point.z - xform->z};
        base::math::CVector2D flat;
        fn_710007b430(&flat, &delta);
        dist = std::sqrt(flat.x * flat.x + flat.y * flat.y);
    }
    const UnkGrappleTunable_l97d168& tunable = GrappleTunable_l97d168();
    UnkGrappleSetup_l97d168 setup;
    setup.field_0xc = tunable.field_0x4c;
    setup.field_0x10 = tunable.field_0x34;
    setup.field_0x8 = tunable.field_0x24;
    setup.field_0x0 = tunable.field_0x40;
    if (dist < tunable.field_0x24 + 10.0f) {
        UnkMovement_l97d168* movement = grapple->movement;
        if (UnkGun_l97d168* gun = fn_710097f1f8(unit)) {
            if (UnkSlot_l97d168* slot = gun->slot) {
                if (slot->target)
                    fn_710081b510(slot->target);
            }
        }
        UnkAirRequest_B71a6 req;
        UnkOwner_l97d168* owner = fn_710097f1a8(unit);
        UnkInventory* inventory = owner->inventory;
        if (inventory && fn_71011428bc(inventory, ItemId_l97d168(g_unk_717275a9d8))) {
            u32 k = fn_71009a60fc();
            UnkAirMoveState_B71a6* state = k <= 14 ? FindState_l97d168(movement, k) : nullptr;
            if (fn_71009a64cc(state, &self->words, 0, &req, 1)) {
                fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(movement), &req);
                return;
            }
        }
        (*reinterpret_cast<UnkFallbackFn_l97d168**>(self))[0x70 / 8](self, xform);
    } else {
        fn_710099c364(grapple, xform, &setup, false);
        fn_710097d3f8(self, xform);
    }
}
