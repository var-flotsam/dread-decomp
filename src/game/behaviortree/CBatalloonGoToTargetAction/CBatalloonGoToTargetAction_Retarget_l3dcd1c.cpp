// behaviortree::CBatalloonGoToTargetAction unit: counts down a retarget delay while the target is
// ahead of the owner's facing, then asks for a new path and restarts the delay at random.
// Names and layouts are placeholders.
#include <math.h>
#include <stdlib.h>
#include "types.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkVec3.h"

struct UnkAIComponent_CAIComponent;
struct UnkAIPathPoint_CAIComponent;
struct UnkAIPathCandidates;
bool fn_7101103080(UnkAIComponent_CAIComponent* self, void* path, UnkAIPathPoint_CAIComponent* point, UnkAIPathCandidates* candidates);

// The Batalloon's char class: the delay range and its cap.
struct UnkBatalloonCharClass : base::reflection::ReflectedObject {
    u8 pad_0x8[0x520];
    f32 field_0x528;  // shortest delay
    f32 field_0x52c;  // longest delay
    f32 field_0x530;  // cap while the target is ahead
};

struct UnkBatalloonAI : base::reflection::ReflectedObject {
    u8 pad_0x8[0x8];
    base::reflection::ReflectedObject* field_0x10;  // char class
};

inline UnkVec3 operator-(const UnkVec3& a, const UnkVec3& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

inline f32 Dot(const UnkVec3& a, const UnkVec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline UnkVec3 Pos(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

struct UnkFacing_l3dcd1c {
    u8 pad_0x0[0x40];
    UnkVec3 dir;
};

struct UnkPath {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual bool vf_0x20();  // whether it is still being followed
    u8 pad_0x8[0x12aa0 - 0x8];
};

struct UnkBatalloonGoToTarget {
    u8 pad_0x0[0x18];
    UnkActor* field_0x18;  // owner
    u8 pad_0x20[0x20];
    UnkPath* field_0x40;  // path being followed
    u32 field_0x48;
    u8 pad_0x4c[0x4];
    UnkPath field_0x50;
    f32 field_0x12af0;  // retarget delay
};
static_assert(__builtin_offsetof(UnkBatalloonGoToTarget, field_0x12af0) == 0x12af0, "layout");

bool fn_71003dcd1c(UnkBatalloonGoToTarget* self) {
    UnkBatalloonAI* ai = static_cast<UnkBatalloonAI*>(self->field_0x18->field_0x240);
    ai = ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71003dd3e4()) ? ai : nullptr;
    base::reflection::ReflectedObject* obj = ai ? ai->field_0x10 : nullptr;
    UnkBatalloonCharClass* charClass = obj && fn_710009d50c(obj->refl_GetDynamicClass(), fn_71003df78c())
                                           ? static_cast<UnkBatalloonCharClass*>(obj)
                                           : nullptr;
    UnkFacing_l3dcd1c* facing = static_cast<UnkFacing_l3dcd1c*>(self->field_0x18->field_0x1f0);
    UnkActor* target = fn_7100d7c990(self->field_0x18);

    bool retargeted = false;
    if (charClass && facing && target) {
        bool following = self->field_0x40 && self->field_0x40->vf_0x20();
        if (!following)
            self->field_0x12af0 = 0.0f;

        UnkVec3 dir = facing->dir;
        UnkVec3 toTarget = Pos(target) - Pos(self->field_0x18);
        f32 ahead = Dot(dir, toTarget);
        if (ahead < 0.001f)
            self->field_0x12af0 = fminf(self->field_0x12af0, charClass->field_0x530);
        if (self->field_0x12af0 < 0.001f &&
            fn_7101103080(reinterpret_cast<UnkAIComponent_CAIComponent*>(ai), &self->field_0x50, nullptr, nullptr)) {
            self->field_0x40 = &self->field_0x50;
            self->field_0x48 = 1;
            f32 lo = charClass->field_0x528;
            f32 hi = charClass->field_0x52c;
            f32 random = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
            self->field_0x12af0 = lo + (hi - lo) * random;
            retargeted = true;
        }
    }
    return retargeted;
}
