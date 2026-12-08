// CShakernautAIComponent's unit: tries a circle shape (size 10) at points on the owner's target until one
// is accepted: the target's position and 20 above and below it, or, when the target is ahead of and above
// the owner, its "damage", chest and right leg colliders. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU1501.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::global::CStrId;

__attribute__((visibility("hidden"))) extern const u8 g_unk_710164a68c[];

struct UnkShakernautAI_l6af438 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

struct UnkPoint_l6af438 {
    f32 x, y, z;
};

bool fn_71006af8ec(UnkShakernautAI_l6af438* self, void* arg, const UnkPoint_l6af438* point,
                   UnkLavaDropsShape_A2_b71* shape, void* out);

// Tries the shape at the translation of a collider's matrix.
static inline bool TryCollider(UnkShakernautAI_l6af438* self, void* arg, UnkCollisionObject* collider,
                               UnkLavaDropsShape_A2_b71* shape, void* out) {
    base::math::Matrix44 m = fn_7100d36a2c(reinterpret_cast<UnkShape*>(collider));
    UnkPoint_l6af438 point = {m.m[3], m.m[7], m.m[11]};
    return fn_71006af8ec(self, arg, &point, shape, out);
}

// The search itself, once the game manager's part at +0x608 is known to be there.
static inline bool FindSpot(UnkShakernautAI_l6af438* self, void* arg, UnkActor* target,
                            UnkGameManagerSub_0x608* sub, void* out) {
    {
        if (!target || !sub->field_0x820)
            return false;

        bool at_position = true;
        if (target->field_0x208) {
            f32 x = target->field_0x44;
            f32 y = target->field_0x54;
            f32 z = target->field_0x64;
            if (fn_71009e12d0(target->field_0x208)) {
                UnkActor* other = fn_7100d7c990(self->owner);
                if (other) {
                    UnkActor* owner = self->owner;
                    f32 oy = owner->field_0x54;
                    if (y > oy) {
                        f32 oz = owner->field_0x64;
                        f32 ox = owner->field_0x44;
                        const base::math::Matrix44& m =
                            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(other->field_0x38));
                        if ((x - ox) * m.m[2] + (y - oy) * m.m[6] + (z - oz) * m.m[10] > 0.0f)
                            at_position = false;
                    }
                }
            }
        }

        UnkLavaDropsShape_A2_b71 shape(g_unk_710164a68c, 10.0f);
        if (at_position || target->field_0x210) {
            UnkPoint_l6af438 point = {target->field_0x44, target->field_0x54, target->field_0x64};
            if (fn_71006af8ec(self, arg, &point, &shape, out))
                return true;
            UnkPoint_l6af438 above = {target->field_0x44 + 0.0f, target->field_0x54 + 20.0f,
                                      target->field_0x64 + 0.0f};
            if (fn_71006af8ec(self, arg, &above, &shape, out))
                return true;
            UnkPoint_l6af438 below = {target->field_0x44, target->field_0x54 + -20.0f, target->field_0x64};
            if (fn_71006af8ec(self, arg, &below, &shape, out))
                return true;
        } else {
            bool found;
            {
                CStrId leg("RightLeg003", true);
                CStrId chest("Chest001", true);
                UnkCollisionContainer* collision = target->field_0x2a0;
                UnkCollisionObject* chest_collider = fn_71008640a4(collision, &chest);
                UnkCollisionObject* damage_collider =
                    fn_71008640a4(collision, &GameManagerIdTable().field_0x1650);
                UnkCollisionObject* leg_collider = fn_71008640a4(collision, &leg);
                found = TryCollider(self, arg, damage_collider, &shape, out) ||
                        TryCollider(self, arg, chest_collider, &shape, out) ||
                        TryCollider(self, arg, leg_collider, &shape, out);
            }
            if (found)
                return true;
        }
    }
    return false;
}

bool fn_71006af438(UnkShakernautAI_l6af438* self, void* arg, void* out) {
    UnkActor* target = fn_7100d7c990(self->owner);
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    if (!sub)
        return false;
    return FindSpot(self, arg, target, sub, out);
}
