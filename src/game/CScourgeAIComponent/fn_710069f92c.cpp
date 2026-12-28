// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CSpawnerActorBlueprint.h"
#include "game/UnkActor.h"
#include "game/UnkTU108.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2510.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "base/reflection/CClass.h"
#include "game/UnkHelper.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTileOutline.h"
#include "game/logic/collision/UnkBvhTree.h"

struct UnkCharClass_710069f92c {
    u8 pad_0x0[0x668];
    f32 field_0x668;  // 0x668
    f32 field_0x66c;  // 0x66c
    f32 field_0x670;  // 0x670
    f32 field_0x674;  // 0x674
};

struct UnkScourgeAI_710069f92c {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;  // 0x30
    u8 pad_0x38[0x14700];
    UnkCharClass_710069f92c* field_0x14738;  // 0x14738
};

static inline base::math::CVector3D GetActorPosition(const UnkActor* actor) {
    base::math::CVector3D v;
    v.x = actor->field_0x44;
    v.y = actor->field_0x54;
    v.z = actor->field_0x64;
    return v;
}

static inline Transform* GetActorXform(UnkActor* actor) {
    return reinterpret_cast<Transform*>(actor->field_0x38);
}

// The point to aim at on the actor's target: its position, moved by the class's offsets for what the
// target is doing. False when there is no owner, no target or no class data.
bool fn_710069f92c(UnkScourgeAI_710069f92c* self, base::math::CVector3D* out) {
    if (!self->field_0x30)
        return false;
    UnkActor* target = fn_7100d7c990(self->field_0x30);
    if (!target)
        return false;
    if (!self->field_0x14738)
        return false;
    *out = GetActorPosition(target);
    UnkHelper* helper = static_cast<UnkHelper*>(target->field_0x208);
    void* other = target->field_0x210;
    if (helper && fn_71009e12d0(helper)) {
        if (self->field_0x30->field_0x54 < target->field_0x54)
            out->y = self->field_0x14738->field_0x670 + out->y;
        if (!fn_71009e6434(helper)) {
            if (GetActorXform(target)->GetAngle().y > 0.0f)
                out->x = self->field_0x14738->field_0x674 + out->x;
            else
                out->x -= self->field_0x14738->field_0x674;
        }
    } else if (!other) {
        bool flag = fn_71009e84e4(reinterpret_cast<char*>(helper));
        out->y = (flag ? self->field_0x14738->field_0x66c : self->field_0x14738->field_0x668) + out->y;
    }
    return true;
}
