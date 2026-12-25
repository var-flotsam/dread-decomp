// CQuetzoaEnergyWaveAttack (tools/tu_map.py unit 968): whether the energy wave may start: there is a target,
// an aim from the spawn point that the wave can travel along, no wave still alive and the owner's navigation,
// if any, is at rest.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttack.h"
#include "game/CQuetzoaEnergyWaveAttack.h"
#include "game/UnkActor.h"
#include "game/UnkEnergyWaveAttack_ovb0102.h"
#include "types.h"

using base::reflection::ReflectedObject;

static inline f32 Sign(f32 f) {
    return (f32)((s32)(f > 0.0f) - (s32)(f < 0.0f));
}

// The direction from the wave's origin (115 units ahead along the facing sign, 20 up from `pos`)
// to the owner's target, mirrored by the facing; false when there is no target or the angle is more
// than 70 degrees off the horizontal.
static inline bool Aim(UnkEnergyWaveAttack_ovb0102* self, const UnkVec3_ovb0102* pos, const f32* facing,
                       UnkVec3_ovb0102* dir) {
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target)
        return false;
    f32 x = pos->x;
    f32 y = pos->y;
    f32 sign = Sign(*facing);
    x += sign * 115.0f;
    y += 20.0f;
    f32 tx = target->field_0x44;
    f32 ty = target->field_0x54;
    f32 dx = tx - x;
    f32 dy = ty - y;
    f32 angle = atan2f(dy, dx * sign);
    if (!(angle >= -1.2217305f && angle <= 1.2217305f))
        return false;
    f32 c = cosf(angle) * sign;
    f32 s = sinf(angle);
    dir->x = c;
    dir->y = s;
    dir->z = 0.0f;
    return true;
}

static inline UnkVec3_ovb0102 Add(const UnkVec3_ovb0102& a, const UnkVec3_ovb0102& b) {
    UnkVec3_ovb0102 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

// The wave's start behind and above `origin`.
static inline UnkVec3_ovb0102 Offset(const UnkVec3_ovb0102& origin, const f32* facing) {
    UnkVec3_ovb0102 offset = {Sign(*facing) * -211.0f, 78.0f, 0.0f};
    return Add(origin, offset);
}

static inline UnkVec3_ovb0102 Position(UnkActor* actor) {
    UnkVec3_ovb0102 r = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    return r;
}

static inline UnkVec3_ovb0102 Column2(const base::math::Matrix44& m) {
    UnkVec3_ovb0102 r = {m.m[2], m.m[6], m.m[10]};
    return r;
}

// A counted handle to the launched wave.
struct UnkWaveHandle_l645a08 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;  // 0x8
    void* object;   // 0x10
};

struct UnkWaveRef_l645a08 {
    UnkWaveHandle_l645a08* ptr;

    UnkWaveRef_l645a08(const UnkWaveRef_l645a08& other) : ptr(other.ptr) {
        if (ptr)
            ++ptr->ref_count;
    }
    ~UnkWaveRef_l645a08() {
        if (UnkWaveHandle_l645a08* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
    void* Get() const { return ptr ? ptr->object : nullptr; }
};

// The Quetzoa's AI component.
struct UnkQuetzoaAI_l645a08 {
    u8 pad_0x0[0x14a20];
    UnkWaveRef_l645a08 wave;  // 0x14a20

    UnkWaveRef_l645a08 Wave() const { return wave; }
};

struct UnkQuetzoaNavState_l645a08 {
    u8 pad_0x0[0x10];
    u32 kind;  // 0x10
};

struct UnkQuetzoaNavRecord_l645a08 {
    u8 pad_0x0[0x10];
    UnkQuetzoaNavState_l645a08* state;  // 0x10
};

struct UnkQuetzoaNavList_l645a08 {
    UnkQuetzoaNavRecord_l645a08* first;  // 0x0
    u8 pad_0x8[0x10];
    void* field_0x18;
};

struct UnkQuetzoaNavigation_l645a08 {
    u8 pad_0x0[0xb0];
    UnkQuetzoaNavList_l645a08* records;  // 0xb0
};

bool fn_7100645a08(UnkEnergyWaveAttack_ovb0102* self, void* arg, u32 mode) {
    ReflectedObject* component = static_cast<ReflectedObject*>(self->owner->field_0x240);
    const bool isQuetzoa = component && fn_710009d50c(component->refl_GetDynamicClass(), fn_7100649630());
    ReflectedObject* ai = isQuetzoa ? component : nullptr;
    UnkActor* target = fn_7100d7c990(self->owner);
    void* character = self->owner->field_0x220;
    if (!ai || !target || !character)
        return false;
    if (!fn_7100360b84(reinterpret_cast<CAttack*>(self), arg, mode))
        return false;

    // The wave can be aimed at the target from its start with nothing in the way.
    bool clear;
    {
        UnkActor* owner = self->owner;
        const UnkVec3_ovb0102 origin = Position(owner);
        UnkVec3_ovb0102 pos;
        UnkVec3_ovb0102 dir =
            Column2(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38)));
        const f32 facing = dir.x;
        pos = Offset(origin, &facing);
        clear = Aim(self, &pos, &dir.x, &dir) && fn_71006457c4(self, &pos, &dir);
    }
    if (!clear)
        return false;

    if (reinterpret_cast<UnkQuetzoaAI_l645a08*>(ai)->Wave().Get())
        return false;
    auto* navigation = static_cast<UnkQuetzoaNavigation_l645a08*>(self->owner->field_0x298);
    if (!navigation)
        return true;
    UnkQuetzoaNavList_l645a08* records = navigation->records;
    if (!records->first || !records->first->state || records->first->state->kind != 3)
        return false;
    return records->field_0x18 != nullptr;
}
