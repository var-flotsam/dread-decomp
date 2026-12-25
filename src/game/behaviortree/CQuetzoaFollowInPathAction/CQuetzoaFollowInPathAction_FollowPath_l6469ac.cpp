// behaviortree::CQuetzoaFollowInPathAction's unit: the owner has got to the Quetzoa AI's path. Marks the action so
// and sends the owner's navigation a follow-in-path request (kind 3) along it, facing the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CQuetzoaFollowInPathAction.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

// An optional value: the value, then whether it is set.
template <class T>
struct UnkOpt_l6469ac {
    T value;
    bool has;

    void Set(const T& v) {
        value = v;
        has = true;
    }
};

struct UnkOptVec3_l6469ac {
    Vector3 value;
    bool has;

    void Clear() {
        value.x = 0.0f;
        value.y = 0.0f;
        value.z = 0.0f;
        has = false;
    }
    void Set(const Vector3& v) {
        value = v;
        has = true;
    }
};

// An optional path, 4-byte aligned.
struct __attribute__((packed, aligned(4))) UnkOptPath_l6469ac {
    u64 value;
    bool has;

    void Set(u64 v) {
        value = v;
        has = true;
    }
};

// A follow-in-path navigation request (vtable g_unk_7101a59f90).
struct UnkFollowInPathRequest_l6469ac {
    void** vtable;
    UnkOptVec3_l6469ac direction;  // 0x8
    UnkOpt_l6469ac<f32> speed;     // 0x18
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u32 kind;                        // 0x34
    UnkOptPath_l6469ac path;         // 0x38
    UnkOpt_l6469ac<u32> field_0x44;
    u32 field_0x4c;
    bool has_0x4c;  // 0x50: whether field_0x4c is set
    UnkOpt_l6469ac<bool> field_0x51;
    UnkOptVec3_l6469ac start;  // 0x54

    UnkFollowInPathRequest_l6469ac() {
        speed.has = false;
        field_0x20 = 0;
        field_0x28 = 0;
        vtable = g_unk_7101a59f90 + 2;
        direction.Clear();
        field_0x30 = false;
        kind = 0;
        path.has = false;
        field_0x44.has = false;
        has_0x4c = false;
        field_0x51.has = false;
        start.Clear();
    }
};
static_assert(__builtin_offsetof(UnkFollowInPathRequest_l6469ac, start) == 0x54, "layout");

// Keeps a counted reference for as long as it lives.
struct UnkHeldRef_l6469ac {
    WeakHandle* handle;

    explicit UnkHeldRef_l6469ac(WeakHandle* h) : handle(h) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHeldRef_l6469ac() { ResetRef(&handle); }

    UnkWeakTarget* Target() const { return handle ? handle->target : nullptr; }
};

struct UnkPathHolder_l6469ac {
    u8 pad_0x0[0x30];
    u8 path[8];  // 0x30
};

// The Quetzoa AI's path: what holds it and the point it is entered at.
struct UnkPathState_l6469ac {
    WeakHandle* target;
    u8 pad_0x8[0x34 - 0x8];
    Vector3 point;  // 0x34
};

struct UnkQuetzoaAI_l6469ac : ReflectedObject {
    u8 pad_0x8[0x14ac0 - 0x8];
    UnkPathState_l6469ac path;  // 0x14ac0
};

struct UnkQuetzoaOwner_l646760 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x9c[0x240 - 0x38 - sizeof(Transform)];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    void* navigation;  // 0x298
};

struct UnkQuetzoaFollowInPath_l646760 {
    u8 pad_0x0[0x18];
    UnkQuetzoaOwner_l646760* owner;  // 0x18
    u8 pad_0x20[0xc];
    f32 distance;  // 0x2c
    f32 facing;    // 0x30
    bool arrived;  // 0x34
};

void fn_71006469ac(UnkQuetzoaFollowInPath_l646760* self) {
    self->arrived = true;
    auto* ai = static_cast<UnkQuetzoaAI_l6469ac*>(self->owner->ai);
    if (ai && !fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100649630()))
        ai = nullptr;
    void* navigation = self->owner->navigation;
    UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
    if (!ai || !navigation || !target)
        return;

    UnkPathState_l6469ac* state = &ai->path;
    UnkFollowInPathRequest_l6469ac request;
    request.kind = 3;
    if (UnkWeakTarget* holder = UnkHeldRef_l6469ac(state->target).Target()) {
        request.path.Set(reinterpret_cast<u64>(reinterpret_cast<UnkPathHolder_l6469ac*>(holder)->path));
        request.speed.Set(1.0f);
        request.field_0x44.Set(1);
        request.field_0x4c = 1;
        request.has_0x4c = true;
        request.field_0x51.Set(true);
        const Vector3 point = state->point;
        request.start.Set(point);
        f32 side = target->field_0x44 - self->owner->xform.m[0][3] >= 0.0f ? 1.0f : -1.0f;
        request.direction.Set(Vector3{side, 0.0f, 0.0f});
        fn_71006f4b0c(navigation, &request, 1);
    }
}
