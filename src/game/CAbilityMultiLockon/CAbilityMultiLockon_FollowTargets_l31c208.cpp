// CAbilityMultiLockon's unit (431): keeps the lock-on marks on their targets. Each mark is moved to its
// target's collider; the marks whose target is gone, inactive or off the screen are collected and released
// afterwards.
#include "base/UnkCountedArray.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAbilityMultiLockon.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkMat4f.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU315.h"
#include "game/UnkTU54.h"
#include "game/logic/collision/CCollider.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

void fn_710031a460(UnkMultiLockon_ovb0092* self, UnkActor* actor, bool flag);

// An object seen through its weak handle.
template <class T>
struct UnkWeak_l31c208 {
    WeakHandle* handle;

    T* Get() const { return handle ? reinterpret_cast<T*>(handle->target) : nullptr; }
    T* operator->() const { return reinterpret_cast<T*>(handle->target); }
};

struct UnkTargetState_l31c208 {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70
};

struct UnkTargetActor_l31c208 {
    u8 pad_0x0[0x1a8];
    void* field_0x1a8;
    bool field_0x1b0;
    u8 pad_0x1b1[3];
    bool field_0x1b4;
    u8 pad_0x1b5[3];
    UnkTargetState_l31c208* state;  // 0x1b8
    u8 pad_0x1c0[0x230 - 0x1c0];
    void* field_0x230;

    bool IsActive() const { return field_0x1b4 && (!field_0x1b0 || field_0x1a8); }
};

// A collider's shape: its matrix and, for the sphere (kind 2), its radius.
struct UnkTargetShape_l31c208 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetKind();  // 0x18

    f32 transform[12];  // 0x8, 3x4 row-major: the position is the last column
    u8 pad_0x38[0xa8 - 0x38];
    f32 radius;  // 0xa8

    Vector3 GetPosition() const { return Vector3(transform[3], transform[7], transform[11]); }
};
static_assert(__builtin_offsetof(UnkTargetShape_l31c208, radius) == 0xa8, "layout");

struct UnkTargetCollider_l31c208 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual const UnkMat4f& GetWorldMatrix();  // 0x70

    u8 pad_0x8[0x6a - 0x8];
    bool enabled;  // 0x6a
    u8 pad_0x6b[0x158 - 0x6b];
    UnkTargetShape_l31c208* shape;  // 0x158
};
static_assert(__builtin_offsetof(UnkTargetCollider_l31c208, shape) == 0x158, "layout");

// The actor drawn over a target.
struct UnkMarkActor_l31c208 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x228 - 0x68];
    char* model_updater;  // 0x228
    u8 pad_0x230[0x3b0 - 0x230];
    bool moved;  // 0x3b0

    void SetPosition(const Vector3& position) {
        x = position.x;
        y = position.y;
        z = position.z;
        moved = true;
    }
};

struct UnkAimPair_l31c208 {
    UnkWeak_l31c208<UnkTargetActor_l31c208> target;
    UnkWeak_l31c208<UnkTargetCollider_l31c208> collider;  // 0x8
    u8 pad_0x10[8];
    UnkMarkActor_l31c208* mark;  // 0x18
    u8 pad_0x20[0x10];
};
static_assert(sizeof(UnkAimPair_l31c208) == 0x30, "layout");

struct UnkMultiLockon_l31c208 {
    u8 pad_0x0[0x60c];
    base::UnkCountedArray<UnkAimPair_l31c208, 5> pairs;  // 0x60c
};

struct UnkLostMarks_l31c208 : base::UnkCountedArray<UnkMarkActor_l31c208*, 5> {
    void Add(UnkMarkActor_l31c208* mark) {
        *end() = mark;
        ++count;
    }
};

static inline Vector3 ToScreen(const UnkMat4f& world, const Vector3& point) {
    return TransformPointByMatrixWithPerspectiveDivide(&world, &point);
}

static inline bool IsOnScreen(const Vector3& point) {
    return IsPositionOnScreen(g_unk_7101d47300, &point, 0, 0);
}

void fn_710031c208(UnkMultiLockon_ovb0092* ability) {
    auto* self = reinterpret_cast<UnkMultiLockon_l31c208*>(ability);
    UnkLostMarks_l31c208 lost;
    lost.count = 0;
    for (UnkAimPair_l31c208& pair : self->pairs) {
        UnkTargetActor_l31c208* target = pair.target.Get();
        if (!target) {
            lost.Add(pair.mark);
            continue;
        }
        if (target->field_0x230) {
            if (!target->IsActive()) {
                lost.Add(pair.mark);
                continue;
            }
            UnkTargetCollider_l31c208* collider = pair.collider.Get();
            if (!collider)
                continue;
            if (!collider->enabled) {
                lost.Add(pair.mark);
                continue;
            }
            u32 released = 0;
            UnkTargetShape_l31c208* shape = collider->shape;
            if (shape && shape->GetKind() == 2) {
                Vector3 position = ToScreen(pair.collider->GetWorldMatrix(), pair.collider->shape->GetPosition());
                f32 radius = shape->radius;
                Vector3 top_right(radius + position.x, radius + position.y, position.z);
                if (!IsOnScreen(top_right)) {
                    Vector3 top_left(position.x - radius, radius + position.y, position.z);
                    if (!IsOnScreen(top_left)) {
                        Vector3 bottom_right(radius + position.x, position.y - radius, position.z);
                        if (!IsOnScreen(bottom_right)) {
                            Vector3 bottom_left(position.x - radius, position.y - radius, position.z);
                            if (!IsOnScreen(bottom_left)) {
                                lost.Add(pair.mark);
                                released = 1;
                            }
                        }
                    }
                }
            }
            if (released)
                continue;
        } else {
            bool hidden = target->state && target->state->state == 2;
            if (!target->IsActive() || !pair.collider.Get() || !pair.collider->enabled) {
                lost.Add(pair.mark);
                continue;
            }
            bool visible = fn_7100d7bea0(reinterpret_cast<UnkActor*>(target), 1);
            if (hidden || !visible) {
                lost.Add(pair.mark);
                continue;
            }
        }
        Matrix44 matrix = fn_7100d36a2c(reinterpret_cast<UnkShape*>(pair.collider.Get()));
        Vector3 mark_position(matrix.m[3], matrix.m[7], 0.0f);
        pair.mark->SetPosition(mark_position);
        if (pair.mark->model_updater)
            fn_71011729a8(pair.mark->model_updater);
    }
    for (u64 i = 0; i < lost.count;)
        fn_710031a460(ability, reinterpret_cast<UnkActor*>(lost.begin()[i++]),
                      false);
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
