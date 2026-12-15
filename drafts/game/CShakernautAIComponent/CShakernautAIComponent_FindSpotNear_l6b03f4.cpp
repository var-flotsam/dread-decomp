// CShakernautAIComponent's unit: finds the spot, among the same candidates as the plain search (the
// target's position and 20 above and below it, or its "damage", chest and right leg colliders), that a
// circle shape (size 10) is accepted at, and writes it to the output point. Fails at once when the
// tolerance is within 0.01 of zero and the check on the position succeeds. Names and layouts are
// placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::global::CStrId;

__attribute__((visibility("hidden"))) extern const u8 g_unk_710164a68c[];

struct UnkShakernautAI_l6b03f4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

struct UnkPoint_l6b03f4 {
    f32 x, y, z;
};

bool fn_71006b0800(UnkShakernautAI_l6b03f4* self, const UnkPoint_l6b03f4* point);
bool fn_71006af8ec(UnkShakernautAI_l6b03f4* self, void* arg, const UnkPoint_l6b03f4* point,
                   UnkLavaDropsShape_A2_b71* shape, void* out);

// Tries the shape at the translation of a collider's matrix; the matrix is read again after the try, so
// that it holds the collider's place as it is then.
static inline bool TryCollider(UnkShakernautAI_l6b03f4* self, const UnkPoint_l6b03f4* arg,
                               UnkCollisionObject* collider, UnkLavaDropsShape_A2_b71* shape, bool* flag,
                               base::math::Matrix44& m) {
    m = fn_7100d36a2c(reinterpret_cast<UnkShape*>(collider));
    UnkPoint_l6b03f4 point = {m.m[3], m.m[7], m.m[11]};
    bool ok = fn_71006af8ec(self, const_cast<UnkPoint_l6b03f4*>(arg), &point, shape, flag);
    m = fn_7100d36a2c(reinterpret_cast<UnkShape*>(collider));
    return ok;
}

bool fn_71006b03f4(UnkShakernautAI_l6b03f4* self, const UnkPoint_l6b03f4* pos, UnkPoint_l6b03f4* out,
                   f32 tolerance) {
    UnkActor* target = fn_7100d7c990(self->owner);
    CStrId leg("RightLeg003", true);
    CStrId chest("Chest001", true);
    UnkCollisionContainer* collision = target->field_0x2a0;
    UnkCollisionObject* chest_collider = fn_71008640a4(collision, &chest);
    UnkCollisionObject* damage_collider = fn_71008640a4(collision, &GameManagerIdTable().field_0x1650);
    UnkCollisionObject* leg_collider = fn_71008640a4(collision, &leg);

    UnkPoint_l6b03f4 start = *pos;
    bool reachable = fn_71006b0800(self, &start);
    bool flag = false;
    UnkLavaDropsShape_A2_b71 shape(g_unk_710164a68c, 10.0f);

    if (reachable && !(tolerance + 0.01f < 0.0f) && !(tolerance + -0.01f > 0.0f))
        return false;

    if (target->field_0x210) {
        UnkPoint_l6b03f4 point = {target->field_0x44, target->field_0x54, target->field_0x64};
        if (fn_71006af8ec(self, const_cast<UnkPoint_l6b03f4*>(pos), &point, &shape, &flag)) {
            out->x = target->field_0x44;
            out->y = target->field_0x54;
            out->z = target->field_0x64;
            return true;
        }
        UnkPoint_l6b03f4 above = {target->field_0x44 + 0.0f, target->field_0x54 + 20.0f,
                                  target->field_0x64 + 0.0f};
        if (fn_71006af8ec(self, const_cast<UnkPoint_l6b03f4*>(pos), &above, &shape, &flag)) {
            *out = above;
            return true;
        }
        UnkPoint_l6b03f4 below = {target->field_0x44, target->field_0x54 + -20.0f, target->field_0x64};
        if (fn_71006af8ec(self, const_cast<UnkPoint_l6b03f4*>(pos), &below, &shape, &flag)) {
            *out = below;
            return true;
        }
        return false;
    }

    base::math::Matrix44 m;
    if (TryCollider(self, pos, damage_collider, &shape, &flag, m) ||
        TryCollider(self, pos, chest_collider, &shape, &flag, m) ||
        TryCollider(self, pos, leg_collider, &shape, &flag, m)) {
        out->x = m.m[3];
        out->y = m.m[7];
        out->z = m.m[11];
        return true;
    }
    return false;
}
