// behaviortree::CGoToTargetAction's unit: starts the walk to the target: the path is searched for (or copied from
// the AI's), then the navigation gets a goto-point request for the target's position along it. Returns 6 when it
// cannot start, else 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkTU2702.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::CType;
using base::reflection::UnkReflValue;

extern void* g_unk_7101a25b60[];

struct UnkAIComponentVtbl;

// The follower at +0x68 of the component: it is ready when its count is above one, or one with
// its flag clear.
struct UnkAIPathFollower {
    u8 pad_0x0[0x8];
    u32 count;
    u8 pad_0xc[0x20];
    u8 flag;

    bool IsReady() const { return count != (u32)((count != 0) & !flag); }
};

struct UnkAIPathFlags;

// As src/game/CAIComponent.cpp declares it.
struct UnkAIComponent_CAIComponent {
    UnkAIComponentVtbl* vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;
    u8 pad_0x38[0x30];
    UnkAIPathFollower follower;
    u8 pad_0x98[0x1568];
    UnkNavMeshHit last_side;
    u8 pad_0x160c[0x4];
    UnkAIPathFlags* field_0x1610;
};
static_assert(__builtin_offsetof(UnkAIComponent_CAIComponent, field_0x1610) == 0x1610, "UnkAIComponent_CAIComponent placeholder layout");

struct UnkAIPathPoint_CAIComponent;
struct UnkAIPathCandidates;

struct UnkGoToCharClass_l3817f0 {
    u8 pad_0x0[0xc5];
    bool field_0xc5;
};

struct UnkGoToAI_l3817f0 {
    UnkAIComponent_CAIComponent base;
    u8 pad_0x1618[0x19c0 - 0x1618];
    bool has_path;  // 0x19c0
    u8 pad_0x19c1[7];
    u8 path[8];  // 0x19c8
};

struct UnkGoToOwner_l3817f0 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1b0];
    void* movement;                    // 0x218
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkGoToAI_l3817f0* ai;  // 0x240

    Vector3 Position() const { return Vector3(x, y, z); }
};
static_assert(__builtin_offsetof(UnkGoToOwner_l3817f0, ai) == 0x240, "layout");

// The target of a goto-point request: a point (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkGoToPointTarget_l3817f0 {
    void** vtable;
    Vector3 point;  // 0x8

    explicit UnkGoToPointTarget_l3817f0(const Vector3& p) : vtable(g_unk_7101a25b60 + 2), point(p) {}
};

// The goto-point request block handed to fn_71006f4b0c (the vtable-0x7101a25b38 kind).
struct UnkGoToParams_l3817f0 {
    void** vtable;
    f32 direction[3];                // 0x8
    bool has_direction;              // 0x14
    u8 pad_0x15[0x3];
    f32 speed;       // 0x18
    bool has_speed;  // 0x1c
    u8 pad_0x1d[0x3];
    void* context;            // 0x20
    void (*callback)(void*);  // 0x28
    bool has_callback;        // 0x30
    u8 pad_0x31[0x3];
    u32 field_0x34;
    u8 pad_0x38[0x4];
    bool field_0x3c;
    bool field_0x3d;
    bool field_0x3e;
    bool field_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48;
    u64 field_0x50;
    bool field_0x58;
    u8 pad_0x59[0x7];
    void* path;     // 0x60
    bool has_path;  // 0x68
    bool field_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool has_value;      // 0x88

    UnkGoToParams_l3817f0() {
        direction[0] = 0.0f;
        direction[1] = 0.0f;
        direction[2] = 0.0f;
        has_direction = false;
        context = nullptr;
        callback = nullptr;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3c = false;
        field_0x3e = false;
        field_0x40 = false;
        has_path = false;
        field_0x6a = false;
        field_0x58 = false;
        value = base::reflection::refl_EmptyValue();
        has_callback = false;
        has_value = false;
        field_0x34 = 1;
        speed = 1.0f;
        has_speed = true;
        field_0x48 = 0;
        field_0x50 = 0;
    }
    ~UnkGoToParams_l3817f0() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    // Replaces the value with a copy of the object.
    void SetValue(const CType* type, const void* object) {
        fn_71000a1c60(&value);
        fn_71000a18d4(&value, type, object, false);
    }
};

struct UnkGoToAction_l3817f0 {
    u8 pad_0x0[0x18];
    UnkGoToOwner_l3817f0* owner;  // 0x18
    u8 pad_0x20[0x10];
    u8 path[0x12abc - 0x30];  // 0x30
    bool search_path;         // 0x12abc
};
static_assert(__builtin_offsetof(UnkGoToAction_l3817f0, search_path) == 0x12abc, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
s32 fn_71003817f0(UnkGoToAction_l3817f0* self) {
    UnkGoToAI_l3817f0* ai = self->owner ? self->owner->ai : nullptr;
    UnkNavigation* navigation = ai ? fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai)) : nullptr;
    auto* target = reinterpret_cast<UnkGoToOwner_l3817f0*>(fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner)));
    if (!navigation || !target || !ai->has_path)
        return 6;

    if (self->search_path) {
        if (fn_71010cc3a4(self->owner->movement) == 4)
            return 2;
        if (fn_710117b348(self->owner->animation, fn_7100d2b3a8()))
            return 2;
    }
    if (self->search_path) {
        fn_7101103080(&ai->base, self->path, nullptr, nullptr);
    } else {
        const void* path = ai->path;
        fn_71002ad420(self->path, path);
    }

    UnkGoToParams_l3817f0 params;
    params.field_0x3f = true;
    params.field_0x40 = true;
    params.field_0x69 = false;
    params.field_0x6a = true;
    params.path = self->path;
    params.has_path = true;
    if (ai && ai->base.field_0x1610) {
        params.field_0x3d = reinterpret_cast<UnkGoToCharClass_l3817f0*>(ai->base.field_0x1610)->field_0xc5;
        params.field_0x3e = true;
    }
    UnkGoToPointTarget_l3817f0 point(target->Position());
    params.has_value = true;
    params.SetValue(fn_7100701c54(), &point);
    fn_71006f4b0c(navigation, &params, 1);
    return 2;
}
