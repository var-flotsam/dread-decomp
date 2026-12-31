// Unit 1036 (beside CScourgeAIComponent): fills an aim record for an actor from its position, its AI's
// tracked point, its Scourge AI's aim point and its target's position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkNoArg.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "types.h"

using base::math::Vector3;

struct UnkAimPoint_l6a0c08 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkScourgeAI_l6a0c08 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x37];
    u8 field_0x3f;  // the aim point below is set
    u8 pad_0x40[0x10];
    f32 field_0x50;
    f32 field_0x54;
};
static_assert(__builtin_offsetof(UnkScourgeAI_l6a0c08, field_0x50) == 0x50, "layout");

struct UnkTracked_l6a0c08 {
    u8 pad_0x0[0x8c];
    f32 field_0x8c;
    f32 field_0x90;
};

struct UnkMovement_l6a0c08 {
    u8 pad_0x0[0x8e8];
    UnkTracked_l6a0c08 field_0x8e8;
    u8 pad_0x97c[0x1c08 - 0x97c];
    u8 field_0x1c08;

    UnkTracked_l6a0c08* Tracked() {
        UnkTracked_l6a0c08* tracked = &field_0x8e8;
        return fn_71010cc3a4(this) == 1 ? tracked : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkMovement_l6a0c08, field_0x1c08) == 0x1c08, "layout");

struct UnkAimRecord_l6a0c08 {
    u8 pad_0x0[0x8];
    bool valid;
    bool has_point;
    u8 pad_0xa[0x2];
    UnkAimPoint_l6a0c08 point;
    u8 flag;
    u8 pad_0x19[0x3];
    UnkAimPoint_l6a0c08 target_pos;
};

static inline UnkAimPoint_l6a0c08 Pos(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// Whether the actor has everything the aim is read from.
static inline bool HasAll_l6a0c08(UnkMovement_l6a0c08* movement, UnkScourgeAI_l6a0c08* scourge, void* charClass) {
    if (!movement)
        return false;
    if (!scourge)
        return false;
    if (!charClass)
        return false;
    return true;
}

bool fn_71006a0d7c(UnkNoArg, UnkActor* actor, Vector3* out);

void fn_71006a0c08(UnkAimRecord_l6a0c08* out, UnkActor* actor) {
    out->valid = false;
    if (!actor)
        return;

    base::reflection::ReflectedObject* obj = static_cast<base::reflection::ReflectedObject*>(actor->field_0x240);
    UnkScourgeAI_l6a0c08* scourge = nullptr;
    if (obj)
        scourge = fn_710009d50c(obj->refl_GetDynamicClass(), fn_710069ef44())
                      ? static_cast<UnkScourgeAI_l6a0c08*>(obj)
                      : nullptr;

    UnkMovement_l6a0c08* movement = static_cast<UnkMovement_l6a0c08*>(actor->field_0x218);
    void* charClass = actor->field_0x220;
    UnkActor* target = fn_7100d7c990(actor);
    if (!target)
        return;
    if (!HasAll_l6a0c08(movement, scourge, charClass))
        return;

    out->has_point = true;
    out->point = Pos(actor);
    if (fn_71010cc3a4(movement) == 1) {
        UnkTracked_l6a0c08* tracked = movement->Tracked();
        out->point.x = tracked->field_0x8c;
        out->point.y = tracked->field_0x90;
        out->point.z = 0.0f;
    }
    out->flag = movement->field_0x1c08;

    if (scourge->field_0x3f) {
        Vector3 aim;
        aim.x = scourge->field_0x50;
        aim.y = scourge->field_0x54;
        aim.z = 0.0f;
        if (fn_71006a0d7c(UnkNoArg(), actor, &aim)) {
            out->has_point = true;
            out->point.x = aim.x;
            out->point.y = aim.y;
            out->point.z = aim.z;
        } else {
            out->has_point = false;
        }
    } else {
        out->has_point = true;
    }

    out->target_pos = Pos(target);
    out->valid = true;
}
