// CObsydomithonAttack's unit (tools/tu_map.py): whether the attack can hit at `angle`. Needs a
// CObsydomithonAIComponent and a target; true when the target is in reach (fn_710062ea78) or, when the AI's
// area (+0x68) has edges, when the point of the area nearest the target lies more than 10 units from the
// owner and the angle is within the tunable arc (+0x34) around 90 (target above) or 270 (target below).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/CCharClassObsydomithonAttack.h"
#include "game/CObsydomithonAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkPolygonEdgeQuery.h"
#include "game/UnkTU2523.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

// As src/game/behaviortree/CTargetIsInHightPositionCondition/CTargetIsInHightPositionCondition.cpp
// defines it.
struct UnkActorPosition {
    f32 x, y, z, w;
    UnkActorPosition(const UnkActorPosition& other);
};

// The Obsydomithon tunable's value this file reads.
struct UnkObsydomithonTunable_l629600 {
    u8 pad_0x0[0x34];
    f32 arc;  // 0x34
};

struct UnkObsydomithonAI_l629600 {
    u8 pad_0x0[0x68];
    UnkPolygon2D area;  // 0x68
};

struct UnkObsydomithonAttack_l629600 {
    void** vtable;
    UnkActor* owner;  // 0x8
};

static inline u32 EdgeCount(const UnkPolygon2D* p) {
    return p->count - (!p->closed & (p->count != 0));
}

static inline bool IsObsydomithonAI(ReflectedObject* ai) {
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710062c51c());
}

static inline UnkObsydomithonAI_l629600* AsObsydomithonAI(UnkActor* owner) {
    auto* ai = static_cast<ReflectedObject*>(owner->field_0x240);
    return reinterpret_cast<UnkObsydomithonAI_l629600*>(IsObsydomithonAI(ai) ? ai : nullptr);
}

static inline CVector3D Translation(const UnkActor* actor) {
    CVector3D v;
    v.x = actor->field_0x44;
    v.y = actor->field_0x54;
    v.z = actor->field_0x64;
    return v;
}

// A position held in four words, as fn_7100d7b7a8 returns one; only x, y and z are set here.
struct UnkPosition_l629600 {
    CVector3D xyz;
    f32 w;
};

static inline bool InArc(f32 angle, f32 centre, f32 arc) {
    bool above_start = centre - arc <= angle;
    bool below_end = arc + centre >= angle;
    return above_start && below_end;
}

bool fn_7100629600(UnkObsydomithonAttack_l629600* self, f32 angle) {
    auto* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_710062c51c()))
        return false;
    if (!fn_7100d7c990(self->owner))
        return false;

    bool in_reach = fn_710062ea78(reinterpret_cast<UnkObsydomithonAI_b66a4*>(AsObsydomithonAI(self->owner)));
    UnkPolygon2D* area = &AsObsydomithonAI(self->owner)->area;
    if (in_reach)
        return true;

    if (EdgeCount(area) != 0) {
        s32 edge = -1;
        f32 t = -1.0f;
        CVector2D closest = {0.0f, 0.0f};
        f32 distance = -1.0f;
        CVector2D point;
        {
            UnkPosition_l629600 target_pos;
            target_pos.xyz = Translation(fn_7100d7c990(self->owner));
            fn_710007b430(&point, &target_pos.xyz);
            fn_7100117ba0(area, &point, &edge, &t, &closest, &distance, false, UnkPointFilter(),
                          UnkEdgeVisitor());
        }

        UnkActorPosition own_pos = fn_7100d7b7a8(self->owner);
        fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&own_pos));
        f32 dx = closest.x - point.x;
        f32 dy = closest.y - point.y;
        if (dx * dx + dy * dy <= 100.0f)
            return true;
    }

    f32 arc = reinterpret_cast<UnkObsydomithonTunable_l629600&>(g_tunable_char_class_obsydomithon_attack).arc;
    if (fn_7100d7c990(self->owner)->field_0x54 > self->owner->field_0x54 && !InArc(angle, 90.0f, arc))
        return false;
    if (fn_7100d7c990(self->owner)->field_0x54 < self->owner->field_0x54)
        return InArc(angle, 270.0f, arc);
    return true;
}
