// CSideEnemyMovement unit (tools/tu_map.py unit 1471): before handing over to the CEnemyMovement
// handler (fn_71010c9a50), when there is a target and the first flag is set, checks whether the
// target lies behind the facing (vf_0x370; the direction flips unless the second flag is set) and
// if so turns around (vf_0x348).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkActor.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkEnemyMovement_9a50;
void fn_71010c9a50(UnkEnemyMovement_9a50* self, void* unused, bool a, bool b, bool c);

struct UnkSideEnemyMovement_l9b5e58 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30

    base::math::Vector3 vf_0x370() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkSideEnemyMovement_l9b5e58*)>(vtable[0x370 / 8])(this);
    }
    void vf_0x348() { reinterpret_cast<void (*)(UnkSideEnemyMovement_l9b5e58*)>(vtable[0x348 / 8])(this); }
};

static inline base::math::CVector3D operator-(const base::math::CVector3D& a, const base::math::CVector3D& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

static inline base::math::CVector3D operator-(const base::math::CVector3D& a) { return {-a.x, -a.y, -a.z}; }

static inline base::math::CVector3D Pos(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

void fn_71009b5e58(UnkSideEnemyMovement_l9b5e58* self, UnkActor* target, bool a, bool b, bool c) {
    if (target && a) {
        base::math::Vector3 facing = self->vf_0x370();
        base::math::CVector3D toward = Pos(target) - Pos(self->owner);
        base::math::CVector3D d = b ? toward : -toward;
        if (d.x * facing.x + d.y * facing.y + d.z * facing.z < 0.0f)
            self->vf_0x348();
    }
    fn_71010c9a50(reinterpret_cast<UnkEnemyMovement_9a50*>(self), target, a, b, c);
}
