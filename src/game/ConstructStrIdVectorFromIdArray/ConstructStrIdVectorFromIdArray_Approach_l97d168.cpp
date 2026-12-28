// Unit 1449 (tools/tu_map.py): moves the grapple on towards its point. Far from the point the grapple state
// gets the tunable's parameters; near it the grapple's target is released and the movement's magnet-glove state
// is asked to grab (else the object's virtual at +0x70 runs).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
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
#include "game/UnkTU1461.h"
#include "types.h"

#include <cmath>

struct UnkInventory;

// The grapple movement tunable (g_tunable_samus_grapple_movement_state).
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

struct UnkAirMoveState_B71a6 {
    void* vtable;
    u8 pad_0x8[0x8];
    s32 id;
};

struct UnkMovement_l97d168 {
    u8 pad_0x0[0x2d18];
    base::UnkCountedArray<UnkAirMoveState_B71a6*, 15> states;  // 0x2d18
};

struct UnkGrappleState_l97d168 {
    u8 pad_0x0[0x38];
    UnkMovement_l97d168* movement;
};

struct UnkGrappleHolder_l97d168 {
    u64 field_0x0;
    UnkGrappleState_l97d168* state;
};

struct UnkMoveData_l97d168 {
    u8 pad_0x0[0x4];
    f32 matrix[3][4];
};

struct UnkGunSlot_l97e088 {
    u8 pad_0x0[0x10];
    UnkTarget1449* target;
};

struct UnkGun_l97e088 {
    u8 pad_0x0[0x1888];
    UnkGunSlot_l97e088* slot;
};

struct UnkOwner_l97e088 {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;
};

struct UnkHandler_l97e088;

struct UnkApproach_l97d168;

struct UnkApproachVtable_l97d168 {
    u8 pad_0x0[0x70];
    void (*fallback)(UnkApproach_l97d168* self, UnkMoveData_l97d168* data);
};

struct UnkApproach_l97d168 {
    UnkApproachVtable_l97d168* vtable;
    UnkGrappleHolder_l97d168* holder;
    u8 pad_0x10[0x230 - 0x10];
    UnkAirWords_B71a6 words;
};

typedef base::math::Vector3 (*UnkPointFn_l97d168)(UnkPositionSource_b0249* self);

bool fn_710099c184(UnkGrappleState_l97d168* self, UnkMoveData_l97d168* data);
struct UnkTurnTarget_l983970;
struct UnkParams_l983e00;
void fn_710097d3f8(UnkApproach_l97d168* self, UnkMoveData_l97d168* data);
UnkGun_l97e088* fn_710097f1f8(UnkHandler_l97e088* self);
UnkOwner_l97e088* fn_710097f1a8(UnkHandler_l97e088* self);

static inline const CGameBBPropID& ItemId_l97d168(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

void fn_710097d168(UnkApproach_l97d168* self, UnkMoveData_l97d168* data) {
    UnkGrappleState_l97d168* grapple = self->holder ? self->holder->state : nullptr;
    fn_710099c184(grapple, data);

    base::math::CVector2D flat;
    {
        UnkPositionSource_b0249* source = fn_710097f1e0(reinterpret_cast<UnkUnit1452_b56*>(self));
        base::math::CVector3D delta;
        base::math::Vector3 point =
            reinterpret_cast<UnkPointFn_l97d168*>(*reinterpret_cast<void***>(source))[0x188 / 8](source);
        f32 x = data->matrix[0][3], y = data->matrix[1][3], z = data->matrix[2][3];
        delta.x = point.x - x;
        delta.y = point.y - y;
        delta.z = point.z - z;
        fn_710007b430(&flat, &delta);
    }
    f32 distance = std::sqrt(flat.x * flat.x + flat.y * flat.y);

    const UnkGrappleTunable_l97d168& tunable = GrappleTunable_l97d168();
    UnkGrappleSetup_l97d168 setup;
    setup.field_0xc = tunable.field_0x4c;
    setup.field_0x8 = tunable.field_0x24;
    setup.field_0x10 = tunable.field_0x34;
    setup.field_0x0.x = tunable.field_0x40.x;
    setup.field_0x0.y = tunable.field_0x40.y;
    if (distance < setup.field_0x8 + 10.0f) {
        UnkHandler_l97e088* handler = reinterpret_cast<UnkHandler_l97e088*>(self);
        UnkMovement_l97d168* movement = grapple->movement;
        if (UnkGun_l97e088* gun = fn_710097f1f8(handler)) {
            if (gun->slot && gun->slot->target)
                fn_710081b510(gun->slot->target);
        }
        UnkAirRequest_B71a6 req;
        UnkInventory* inventory = fn_710097f1a8(handler)->inventory;
        if (inventory && fn_71011428bc(inventory, ItemId_l97d168(g_unk_717275a9d8))) {
            u32 kind = fn_71009a60fc();
            UnkAirMoveState_B71a6* state = kind <= 14 ? base::FindState(movement->states, kind) : nullptr;
            if (fn_71009a64cc(state, &self->words, 0, &req, 1)) {
                fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(movement), &req);
                return;
            }
        }
        self->vtable->fallback(self, data);
    } else {
        fn_710099c364(grapple, reinterpret_cast<UnkTurnTarget_l983970*>(data),
                      reinterpret_cast<const UnkParams_l983e00&>(setup), false);
        fn_710097d3f8(self, data);
    }
}
