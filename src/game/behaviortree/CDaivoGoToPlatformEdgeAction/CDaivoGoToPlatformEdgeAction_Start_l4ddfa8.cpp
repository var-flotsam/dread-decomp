// behaviortree::CDaivoGoToPlatformEdgeAction's unit: fn_71004ddfa8 sends the owner to an edge of the platform it
// stands on. The edge is the one on the target's side; while the AI can't reach the target along the ground and
// the target is higher up, it is the one on the side the target moved to. The navigation gets the edge
// as a point target, facing outwards.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/UnkParams.h"
#include "reflected/CAIGotoPointNavigationState/SPointTarget.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::CType;
using base::reflection::UnkReflValue;

extern void* g_unk_7101a25b60[];  // CAIGotoPointNavigationState::SPointTarget's vtable

// The navigation's point target.
struct UnkPointTarget_l4ddfa8 {
    void** vtable;
    Vector3 pos;
};

// The parameter block's options: a value and whether it was given.
template <class T>
struct UnkOption_l4ddfa8 {
    T value;
    bool set;

    UnkOption_l4ddfa8() : set(false) {}
    void Set(T v) {
        value = v;
        set = true;
    }
};

struct UnkOptionVec_l4ddfa8 : Vector3 {
    UnkOptionVec_l4ddfa8() : Vector3(0.0f, 0.0f, 0.0f) {}
    UnkOptionVec_l4ddfa8(const Vector3& o) : Vector3(o) {}
};

struct UnkOptionCallback_l4ddfa8 {
    void* context;
    void (*fn)();

    UnkOptionCallback_l4ddfa8() : context(nullptr), fn(nullptr) {}
};

struct UnkOptionValue_l4ddfa8 : UnkReflValue {
    UnkOptionValue_l4ddfa8() {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        by_reference = 1;
    }

    // Stores the object: in place when the value already holds a compatible type, else by rebuilding it.
    void SetObject(const CType* new_type, const void* object) {
        const CType* current = type;
        if (current && by_reference == 0 &&
            (current == new_type ? new_type->m_copyAssign != nullptr : fn_710009d52c(new_type, current))) {
            fn_71000a1cc8(this, new_type, object);
        } else {
            fn_71000a1c60(this);
            fn_71000a18d4(this, new_type, object, false);
        }
    }
};

// What every kind of block has.
struct UnkParamsBase_l4ddfa8 {
    void** vtable;
    UnkOption_l4ddfa8<UnkOptionVec_l4ddfa8> facing;  // 0x8
    UnkOption_l4ddfa8<f32> field_0x18;
    UnkOptionCallback_l4ddfa8 on_end;  // 0x20
    bool has_on_end;                   // 0x30
    u32 kind;

    explicit UnkParamsBase_l4ddfa8(void** vtable_) : has_on_end(false) { vtable = vtable_; }
};

// A walk to a point: each option with the flag that says whether it was given.
struct UnkGotoParams_l4ddfa8 : UnkParamsBase_l4ddfa8 {
    f32 field_0x38;
    bool has_field_0x38;
    bool field_0x3d;
    bool has_field_0x3d;
    bool field_0x3f;
    bool has_field_0x3f;
    UnkOptionCallback_l4ddfa8 field_0x48;
    bool has_field_0x48;  // 0x58
    u8 pad_0x59[0xf];
    bool has_field_0x60;  // 0x68
    bool field_0x69;
    bool has_field_0x69;
    UnkOption_l4ddfa8<UnkOptionValue_l4ddfa8> target;  // 0x70

    UnkGotoParams_l4ddfa8()
        : UnkParamsBase_l4ddfa8(g_unk_7101a25b38 + 2), has_field_0x38(false), has_field_0x3d(false),
          has_field_0x3f(false), has_field_0x48(false), has_field_0x60(false), has_field_0x69(false) {
        kind = 1;
    }
    ~UnkGotoParams_l4ddfa8() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target.value);
    }
};
static_assert(sizeof(UnkGotoParams_l4ddfa8) == 0x90, "UnkGotoParams_l4ddfa8 layout");

struct UnkDaivoState_l4ddfa8 {
    u8 pad_0x0[0xc5];
    bool field_0xc5;
};

struct UnkDaivoAI_l4ddfa8 {
    void** vtable;
    u8 pad_0x8[0x14f8];
    Vector3 field_0x1500;  // an earlier position of the target
    u8 pad_0x150c[0x104];
    UnkDaivoState_l4ddfa8* state;  // 0x1610

    // Its virtual function at 0x448, with nothing added to either position.
    bool CanReachTarget() {
        typedef bool Fn(UnkDaivoAI_l4ddfa8*, s32, const base::math::CVector2D*, const base::math::CVector2D*, s32, s32,
                        void*, void*);
        base::math::CVector2D a = {0.0f, 0.0f};
        base::math::CVector2D b = {0.0f, 0.0f};
        return reinterpret_cast<Fn*>(vtable[0x448 / 8])(this, 1, &a, &b, 3, 1, nullptr, nullptr);
    }
    // The two ends of the ground it stands on.
    bool GetPlatform(Vector3* low, Vector3* high) {
        u32 kind = 2;
        return fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(this),
                             reinterpret_cast<UnkBigFistKind_ovb0050*>(&kind),
                             reinterpret_cast<UnkBigFistLimit_ovb0050*>(low),
                             reinterpret_cast<UnkBigFistLimit_ovb0050*>(high));
    }
};

struct UnkDaivoGoToPlatformEdgeAction_l4ddfa8 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0xc];
    Vector3 goal;    // 0x2c
    Vector3 facing;  // 0x38
    u8 pad_0x44[0x4];
    UnkOptionCallback_l4ddfa8 on_end;  // 0x48
    Vector3 target_move;               // 0x58, how the target moved, kept while it can't be reached
};

static inline bool NearZero_l4ddfa8(const Vector3& v) {
    return IsNear(v.x, 0.0f) && IsNear(v.y, 0.0f) && IsNear(v.z, 0.0f);
}

bool fn_71004ddfa8(UnkDaivoGoToPlatformEdgeAction_l4ddfa8* self) {
    if (!self->owner)
        return false;
    auto* ai = static_cast<UnkDaivoAI_l4ddfa8*>(self->owner->field_0x240);
    void* navigation = self->owner->field_0x298;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!ai || !navigation || !target)
        return false;

    f32 side = target->field_0x44 - self->owner->field_0x44;
    f32 height = target->field_0x54 - self->owner->field_0x54;
    if (ai->CanReachTarget()) {
        self->target_move = Vector3(0.0f, 0.0f, 0.0f);
    } else {
        if (NearZero_l4ddfa8(self->target_move)) {
            Vector3 before = ai->field_0x1500;
            Vector3 now(target->field_0x44, target->field_0x54, target->field_0x64);
            self->target_move = now - before;
        }
        if (height > 0.0f)
            side = self->target_move.x;
    }

    Vector3 low(self->owner->field_0x44, self->owner->field_0x54, self->owner->field_0x64);
    Vector3 high = low;
    if (!ai->GetPlatform(&low, &high))
        return false;

    f32 sign = side > 0.0f ? 1.0f : -1.0f;
    if (sign < 0.0f) {
        self->goal = low;
        self->facing = Vector3(-1.0f, 0.0f, 0.0f);
    } else {
        self->goal = high;
        self->facing = Vector3(1.0f, 0.0f, 0.0f);
    }

    UnkGotoParams_l4ddfa8 params;
    params.field_0x18.Set(1.0f);
    params.facing.Set(self->facing);
    UnkPointTarget_l4ddfa8 point = {g_unk_7101a25b60 + 2, self->goal};
    params.target.set = true;
    params.target.value.SetObject(CAIGotoPointNavigationState::SPointTarget::refl_GetClass(), &point);
    params.field_0x3d = ai->state->field_0xc5;
    params.has_field_0x3d = true;
    params.on_end = self->on_end;
    params.has_on_end = true;
    fn_71006f4b0c(navigation, &params, 1);
    fn_7101105e14(reinterpret_cast<UnkQuetzoaDodgeAI_A3_b76*>(ai), 0.0f);
    return true;
}
