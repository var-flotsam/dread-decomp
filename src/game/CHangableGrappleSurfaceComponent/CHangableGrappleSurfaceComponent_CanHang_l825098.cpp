// CHangableGrappleSurfaceComponent unit (tools/tu_map.py, unit 1283): whether the actor may hang on the
// surface for a grapple message. When the actor's movement (+0x208) is in the state fn_71009e6434 tests, the
// actor must be at least 200 units from the message's point; otherwise the movement's state of the kind
// fn_71009a60fc names must accept the point (the one fn_7100825258 works out when the message comes from the
// definition's grapple point) with a fresh request (fn_71009a64cc).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkActor.h"
#include "game/UnkAirRequest_B71a6.h"
#include "game/UnkHangableGrappleSurface.h"
#include "game/UnkTU1501.h"
#include "types.h"

struct UnkMoveState_l825098 {
    void* vtable;
    u8 pad_0x8[0x8];
    s32 id;  // 0x10
};

struct UnkMovement_l825098 {
    u8 pad_0x0[0x2d18];
    base::UnkCountedArray<UnkMoveState_l825098*, 15> states;  // 0x2d18
};

bool fn_7100825098(UnkHangable_b50* self, UnkActor* actor, UnkHangMessage_b50* msg) {
    if (!self->enabled)
        return false;
    if (UnkMovement_l825098* movement = static_cast<UnkMovement_l825098*>(actor->field_0x208)) {
        if (fn_71009e6434(reinterpret_cast<UnkHelper*>(movement))) {
            f32 ax = actor->field_0x44;
            f32 ay = actor->field_0x54;
            f32 az = actor->field_0x64;
            f32 dx = ax - msg->point.x;
            f32 dy = ay - msg->point.y;
            f32 distance_sq = dx * dx + dy * dy;
            f32 dz = az - msg->point.z;
            distance_sq += dz * dz;
            return distance_sq >= 40000.0f;
        }
        u32 kind = fn_71009a60fc();
        UnkMoveState_l825098* state = kind <= 14 ? base::FindState(movement->states, kind) : nullptr;
        if (state) {
            UnkHangPoint_b50 point = msg->point;
            if (msg->sender->field_0x10->field_0x20 == self->def->field_0x70)
                point = fn_7100825258(self, msg);
            UnkAirRequest_B71a6 req;
            if (!fn_71009a64cc(reinterpret_cast<UnkAirMoveState_B71a6*>(state),
                               reinterpret_cast<const UnkAirWords_B71a6*>(&point), 0, &req, 1))
                return false;
        }
    }
    return true;
}
