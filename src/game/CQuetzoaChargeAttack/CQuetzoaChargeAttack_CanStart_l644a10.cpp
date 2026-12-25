// CQuetzoaChargeAttack's unit (tools/tu_map.py): whether the charge may start: the target is in the
// angle range ahead, the way is clear, no wave of the AI is still out and the navigation is in state 3.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttack.h"
#include "game/UnkActor.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkChargeVec_l644148 {
    f32 x, y, z;
};

struct UnkQuetzoaChargeAttack_l644148;

bool fn_71006444ac(UnkQuetzoaChargeAttack_l644148* self, const UnkChargeVec_l644148* from,
                   const UnkChargeVec_l644148* dir, UnkChargeVec_l644148* out);

// The request the check is asked about.
struct UnkChargeRequest_l644a10 {
    u8 pad_0x0[0x8];
    f32 x;  // 0x8
    f32 y;  // 0xc
};

struct UnkChargeTargetObject_l644a10 {
    u8 pad_0x0[0x68];
    f32 field_0x68;
};

// Holds a counted reference to the handle while it is used.
struct UnkHeldHandle_l644a10 {
    WeakHandle* handle;

    explicit UnkHeldHandle_l644a10(WeakHandle* other) : handle(other) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHeldHandle_l644a10() {
        if (handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
};

// The part of the Quetzoa AI component the charge reads (at +0x14a20 of it).
struct UnkQuetzoaChargeState_l644a10 {
    WeakHandle* wave;  // 0x0
    u8 pad_0x8[0x1a0];
    bool field_0x1a8;
    u8 pad_0x1a9[3];
    f32 field_0x1ac;

    // Whether the wave the handle refers to still exists.
    bool HasWave() const {
        UnkHeldHandle_l644a10 held(wave);
        return held.handle && held.handle->target;
    }
};

struct UnkQuetzoaAI_l644a10 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x14a18];
    UnkQuetzoaChargeState_l644a10 charge;  // 0x14a20
};

struct UnkNavKind_l644a10 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkNavEntry_l644a10 {
    u8 pad_0x0[0x10];
    UnkNavKind_l644a10* field_0x10;
};

struct UnkNavRecord_l644a10 {
    UnkNavEntry_l644a10* field_0x0;
    u8 pad_0x8[0x10];
    void* field_0x18;
};

struct UnkNav_l644a10 {
    u8 pad_0x0[0xb0];
    UnkNavRecord_l644a10* record;  // 0xb0
};

static inline UnkChargeVec_l644148 Position(const UnkActor* actor) {
    UnkChargeVec_l644148 pos = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    return pos;
}

static inline UnkChargeVec_l644148 Forward(const UnkActor* actor) {
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
    UnkChargeVec_l644148 dir = {m.m[2], m.m[6], m.m[10]};
    return dir;
}

// Whether the charge can reach the target: it is at most 70 degrees below or 20 above the way the owner
// faces, and nothing is in the way.
static inline bool IsWayClear(CAttack* self) {
    UnkChargeVec_l644148 dir = Forward(OwnerActor(self));
    UnkChargeVec_l644148 pos = Position(OwnerActor(self));
    UnkActor* target = fn_7100d7c990(OwnerActor(self));
    if (!target)
        return false;
    UnkChargeVec_l644148 targetPos = Position(target);
    const s32 sign = (dir.x > 0.0f) - (dir.x < 0.0f);
    f32 side = static_cast<f32>(sign);
    f32 dx = targetPos.x - pos.x;
    f32 dy = targetPos.y - pos.y;
    f32 angle = atan2f(dy, dx * side);
    if (!(angle >= -1.2217305f && angle <= 0.34906584f))
        return false;
    UnkChargeVec_l644148 aimed = {cosf(angle) * side, sinf(angle), 0.0f};
    dir = aimed;
    UnkChargeVec_l644148 out;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    return fn_71006444ac(reinterpret_cast<UnkQuetzoaChargeAttack_l644148*>(self), &pos, &dir, &out);
}

bool fn_7100644a10(CAttack* self, void* arg, u32 mode) {
    auto* component = static_cast<UnkQuetzoaAI_l644a10*>(OwnerActor(self)->field_0x240);
    const bool isQuetzoa =
        component && fn_710009d50c(component->refl_GetDynamicClass(), fn_7100649630());
    UnkQuetzoaAI_l644a10* ai = isQuetzoa ? component : nullptr;
    UnkActor* target = fn_7100d7c990(OwnerActor(self));
    if (!target)
        return false;
    auto* object = static_cast<UnkChargeTargetObject_l644a10*>(target->field_0x1b8);
    if (!ai || !object)
        return false;
    if (!fn_7100360b84(self, arg, mode))
        return false;
    auto* request = static_cast<UnkChargeRequest_l644a10*>(arg);
    if (!(request->x == -1.0f && request->y == -1.0f) && object->field_0x68 > 0.5f)
        return false;

    if (!IsWayClear(self))
        return false;

    UnkQuetzoaChargeState_l644a10* charge = &ai->charge;
    if (charge->HasWave())
        return false;
    if (auto* nav = static_cast<UnkNav_l644a10*>(OwnerActor(self)->field_0x298)) {
        UnkNavRecord_l644a10* record = nav->record;
        if (!record->field_0x0 || !record->field_0x0->field_0x10 || record->field_0x0->field_0x10->kind != 3 ||
            !record->field_0x18)
            return false;
    }
    if (!fn_710009d50c(ai->refl_GetDynamicClass(), fn_710063efe4()))
        return true;
    if (charge->field_0x1a8)
        return false;
    return charge->field_0x1ac > 2.5f;
}
