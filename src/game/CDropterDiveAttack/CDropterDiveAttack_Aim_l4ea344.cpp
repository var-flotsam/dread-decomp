// CDropterDiveAttack's unit (tools/tu_map.py unit 778): aims the dive at the target's "Chest001" collider,
// reports the squared distance to it and, when asked and the attack is ready, the flat direction to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkDropterDive_ovb0132.h"
#include "game/UnkTU1501.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkVec3fR;
void RoundVector3ComponentsHalfAwayFromZero(UnkVec3fR* v);

bool fn_71004e9540(UnkDropterDive_ovb0132* self);

// A transform as the collision object's vf_0x70 returns it: the translation column at +0xc, +0x1c, +0x2c.
struct UnkDropterMatrix_ovb0132 {
    u8 pad_0x0[0xc];
    f32 x;
    u8 pad_0x10[0xc];
    f32 y;
    u8 pad_0x20[0xc];
    f32 z;
};

static inline UnkDropterMatrix_ovb0132* Transform(UnkCollisionObject* object) {
    return (*reinterpret_cast<UnkDropterMatrix_ovb0132* (***)(UnkCollisionObject*)>(object))[0x70 / 8](object);
}

// -1, 0 or 1 as the sign of `v`.
static inline f32 Sign(f32 v) {
    return (f32)((v > 0.0f) - (v < 0.0f));
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71004ea344(UnkDropterDive_ovb0132* self, bool aim, f32* dir, f32* reach) {
    CVector3D start = self->start;
    UnkActor* target = fn_7100d7c990(self->owner);
    UnkCollisionContainer* collision = target->field_0x2a0;
    CStrId name("Chest001", true);
    UnkCollisionObject* chest = fn_71008640a4(collision, &name);
    const f32* px;
    const f32* py;
    const f32* pz;
    if (target->field_0x210 || fn_71009e12d0(target->field_0x208)) {
        px = &target->field_0x44;
        py = &target->field_0x54;
        pz = &target->field_0x64;
    } else {
        UnkDropterMatrix_ovb0132* m = Transform(chest);
        px = &m->x;
        py = &m->y;
        pz = &m->z;
    }
    f32 y = *py;
    f32 x = *px;
    f32 z = *pz;
    CVector3D pos = {x, y, z};
    RoundVector3ComponentsHalfAwayFromZero(reinterpret_cast<UnkVec3fR*>(&pos));

    CVector3D d;
    d.x = pos.x - start.x;
    d.y = pos.y - start.y;
    d.z = 0.0f;
    f32 len = Length(d);
    *reach = LengthSq(start - pos);

    if (aim) {
        f32 inv = 1.0f / (len + 0.0001f);
        Vector3 aimed(d.x * inv, d.y * inv, d.z * inv);
        // Keep the dive's side unless the target is on the side the dive started toward.
        if (Sign(aimed.x) != Sign(self->dir.x))
            aimed.x = self->dive_dir[0];
        if (fn_71004e9540(self)) {
            *reinterpret_cast<Vector3*>(dir) = aimed;
            return true;
        }
    } else {
        fn_71004e9540(self);
    }
    return false;
}
