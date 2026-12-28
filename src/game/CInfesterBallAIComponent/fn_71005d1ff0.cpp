// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CSpawnerActorBlueprint.h"
#include "game/UnkActor.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "base/reflection/CClass.h"
#include "game/logic/collision/UnkBvhTree.h"

struct UnkComponent_71005d1ff0 {
    virtual const base::reflection::CType* vf_0x0();
    u8 pad_0x8[0x28];
    UnkActor* field_0x30;  // 0x30
};

struct Unk0_71005d1ff0 {
    u8 pad_0x0[0x10];
    UnkComponent_71005d1ff0* field_0x10;  // 0x10
};

struct Unk1_71005d1ff0 {
    u8 pad_0x0[0x10];
    Unk0_71005d1ff0* field_0x10;  // 0x10
};

struct UnkHit_71005d1ff0 {
    Unk1_71005d1ff0* field_0x0;  // 0x0
    u8 pad_0x8[0xc];
    base::math::CVector3D field_0x14;  // 0x14
};

struct UnkInfesterBallAI_71005d1ff0 {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;  // 0x30
};

// The object if it is a collision component (fn_710085fc44 gives that class), else null.
static inline UnkComponent_71005d1ff0* AsCollisionComponent(UnkComponent_71005d1ff0* obj) {
    return fn_710009d50c(obj->vf_0x0(), fn_710085fc44()) ? obj : nullptr;
}

bool fn_71005d1ff0(UnkInfesterBallAI_71005d1ff0* self, UnkHit_71005d1ff0* hit, bool flag) {
    UnkActor* owner = self->field_0x30;
    f32 ox = owner->field_0x44;
    f32 oy = owner->field_0x54;
    f32 oz = owner->field_0x64;
    UnkActor* target = fn_7100d7c990(owner);
    f32 tx = target->field_0x44;
    f32 ty = target->field_0x54;
    f32 tz = target->field_0x64;
    f32 px = hit->field_0x14.x;
    f32 py = hit->field_0x14.y;
    f32 pz = hit->field_0x14.z;

    f32 ax = ox - px;
    f32 ay = oy - py;
    f32 az = oz - pz;
    f32 ia = 1.0f / (__builtin_sqrtf(ax * ax + ay * ay + az * az) + 0.0001f);
    ax *= ia;
    ay *= ia;
    az *= ia;

    f32 bx = tx - px;
    f32 by = ty - py;
    f32 bz = tz - pz;
    f32 ib = 1.0f / (__builtin_sqrtf(bx * bx + by * by + bz * bz) + 0.0001f);
    bx *= ib;
    by *= ib;
    bz *= ib;

    f32 dot = ax * bx + ay * by + az * bz;

    bool blocked;
    if (flag) {
        blocked = true;
    } else {
        UnkComponent_71005d1ff0* comp = hit->field_0x0->field_0x10->field_0x10;
        UnkComponent_71005d1ff0* collision = comp ? AsCollisionComponent(comp) : nullptr;
        if (!collision) {
            blocked = false;
        } else {
            UnkComponent_71005d1ff0* life =
                static_cast<UnkComponent_71005d1ff0*>(collision->field_0x30->field_0x1b8);
            blocked = life && fn_710009d50c(life->vf_0x0(), fn_71008cb078());
        }
    }
    return !(blocked && dot < 0.0f);
}
