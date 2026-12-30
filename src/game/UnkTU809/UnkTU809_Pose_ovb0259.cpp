// Unit 809's pose picker (tools/tu_map.py hint "CCharClassEmmyMovement"): the table entry of the
// movement for the owner's current situation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEmmyMovement.h"
#include "game/CEnemyMovement.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU811.h"
#include "reflected/CEnemyMovementWalkingAnims.h"
#include "types.h"

struct UnkEmmyAIView;
struct UnkEmmyAI2_b62a3;
void* fn_7100964f50(void* self, void* owner);

struct UnkEmmyOwner_ovb0259 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;  // 0x38
    u8 pad_0x78[0x218 - 0x78];
    UnkEmmyMovement* target;  // 0x218
    u8 pad_0x220[0x240 - 0x220];
    base::reflection::ReflectedObject* ai;  // 0x240
};

struct UnkEmmyMovement_ovb0259 {
    u8 pad_0x0[0x1d0];
    CEnemyMovementWalkingAnims poses[8];  // 0x1d0
};

// The entry for the owner's heading (the matrix element at +0x18 of its transform).
static inline CEnemyMovementWalkingAnims* ByHeading(UnkEmmyMovement_ovb0259* self, UnkEmmyOwner_ovb0259* owner, u32 positive, u32 other) {
    f32 heading = fn_710002614c(&owner->xform).m[6];
    CEnemyMovementWalkingAnims* a = &self->poses[positive];
    CEnemyMovementWalkingAnims* b = &self->poses[other];
    return heading > 0.0f ? a : b;
}

void* fn_710052d718(UnkEmmyMovement_ovb0259* self, UnkEmmyOwner_ovb0259* owner) {
    UnkEmmyMovement* target = owner->target;
    if (target) {
        UnkNavMeshCell* cell = target->vf_0x2d0();
        if (cell && fn_71002b005c(cell))
            return &self->poses[7];
        base::reflection::ReflectedObject* ai = owner->ai;
        if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710053b934()) &&
            (fn_710054ad2c(reinterpret_cast<UnkEmmyAIView*>(ai)) ||
             fn_710054aecc(reinterpret_cast<UnkEmmyAI2_b62a3*>(ai)))) {
            switch (fn_71010cc38c(target)) {
            case 2:
                return &self->poses[3];
            case 3:
                return ByHeading(self, owner, 4, 5);
            case 4:
                return &self->poses[6];
            }
        } else {
            switch (fn_71010cc38c(target)) {
            case 2:
                return fn_7100964f50(self, owner);
            case 3:
                return ByHeading(self, owner, 0, 1);
            case 4:
                return &self->poses[2];
            }
        }
    }
    return fn_7100964f50(self, owner);
}
