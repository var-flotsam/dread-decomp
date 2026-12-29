// CDredhedDiveAttack's unit: whether the owner's target has something both above and below it: two segment
// queries from its position, up and down by its radius plus 30.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "game/CDredhedDiveAttack.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionHit48.h"
#include "game/UnkDredhedDiveAttack.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkNearestHitQuery.h"
#include "game/UnkTU2510.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkDredhedTarget_l4e468c {
    u8 pad_0x0[0x210];
    void* field_0x210;
};

// The point `length` along `dir` from `from`.
static inline CVector2D Toward_l4e468c(const CVector2D& from, const CVector2D& dir, f32 length) {
    return CVector2D{from.x + length * dir.x, from.y + length * dir.y};
}

static inline CVector2D Position2D_l4e468c(const UnkActor* actor) {
    return CVector2D{actor->field_0x44, actor->field_0x54};
}

bool fn_71004e468c(UnkDredhedDiveAttack* self) {
    UnkActor* target = fn_7100d7c990(self->actor);
    if (target && reinterpret_cast<UnkDredhedTarget_l4e468c*>(target)->field_0x210) {
        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        const CVector2D up{0.0f, 1.0f};
        const CVector2D down{0.0f, -1.0f};

        const CVector2D from = Position2D_l4e468c(target);
        UnkHitSegment2D above(from, Toward_l4e468c(from, up, target->field_0x37c + 30.0f));
        UnkNearestHitQuery<UnkCollisionHit48> above_query(CVector3D{from.x, from.y, target->field_0x64});
        if (fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&above), &above_query, 2)) {
            const CVector2D origin = Position2D_l4e468c(target);
            UnkHitSegment2D below(origin, Toward_l4e468c(origin, down, target->field_0x37c + 30.0f));
            UnkNearestHitQuery<UnkCollisionHit48> below_query(CVector3D{origin.x, origin.y, target->field_0x64});
            if (fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&below), &below_query, 2))
                return true;
        }
    }
    return false;
}
