// behaviortree::CGoToTargetAction (unit 478): starts the walk to the target, handing the navigation object a
// go-to-point block aimed at the target's position. Returns 6 when it cannot start, else 2.
// Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game_s2/UnkParams.h"
#include "reflected/CAIGotoPointNavigationState/SPointTarget.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

extern void* g_unk_7101a25b60[];

struct UnkAIComponent_CAIComponent;
struct UnkAIPathPoint_CAIComponent;
struct UnkAIPathCandidates;
bool fn_7101103080(UnkAIComponent_CAIComponent* self, void* path, UnkAIPathPoint_CAIComponent* point,
                   UnkAIPathCandidates* candidates);

struct UnkGoToSource_l3817f0 {
    u8 pad_0x0[0xc5];
    u8 field_0xc5;
};

struct UnkGoToAI_l3817f0 {
    u8 pad_0x0[0x1610];
    UnkGoToSource_l3817f0* field_0x1610;
    u8 pad_0x1618[0x19c0 - 0x1618];
    bool has_path;  // 0x19c0
    u8 pad_0x19c1[7];
    u8 path[8];  // 0x19c8
};

struct UnkGoToPoint_l3817f0 {
    f32 x;
    f32 y;
    f32 z;
};

// A point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkGoToPointTarget_l3817f0 {
    void** vtable;
    UnkGoToPoint_l3817f0 point;
};

// The go-to-point block (vtable g_unk_7101a25b38) that the navigation object takes.
struct UnkGoToParams_l3817f0 {
    void** vtable;
    UnkGoToPoint_l3817f0 dir;  // 0x8
    bool field_0x14;
    u8 pad_0x15[0x3];
    f32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[0x3];
    void* context;  // 0x20
    void* callback;  // 0x28
    bool has_callback;  // 0x30
    u8 pad_0x31[0x3];
    u32 field_0x34;
    u8 pad_0x38[0x4];
    bool field_0x3c;
    u8 field_0x3d;
    bool field_0x3e;
    bool field_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48[2];
    bool field_0x58;
    u8 pad_0x59[0x7];
    void* path;  // 0x60
    bool field_0x68;
    bool field_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool has_value;      // 0x88

    explicit UnkGoToParams_l3817f0(void* path_) {
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        field_0x14 = false;
        field_0x18 = 1.0f;
        field_0x1c = true;
        context = nullptr;
        callback = nullptr;
        has_callback = false;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3c = false;
        field_0x3e = false;
        field_0x3f = true;
        field_0x40 = true;
        value = base::reflection::refl_EmptyValue();
        field_0x48[0] = 0;
        field_0x48[1] = 0;
        field_0x58 = false;
        path = path_;
        field_0x68 = true;
        field_0x69 = false;
        field_0x6a = true;
        has_value = false;
        field_0x34 = 1;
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
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x10];
    u8 path[0x12abc - 0x30];  // 0x30
    bool follow;              // 0x12abc
};
static_assert(__builtin_offsetof(UnkGoToAction_l3817f0, follow) == 0x12abc, "layout");

s32 fn_71003817f0(UnkGoToAction_l3817f0* self) {
    UnkGoToAI_l3817f0* ai = nullptr;
    UnkNavigation* navigation = nullptr;
    bool has_ai = false;
    if (self->owner) {
        ai = static_cast<UnkGoToAI_l3817f0*>(self->owner->field_0x240);
        if (ai) {
            navigation = fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai));
            has_ai = true;
        }
    }
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!navigation || !target)
        return 6;
    if (!ai->has_path)
        return 6;
    if (self->follow) {
        if (fn_71010cc3a4(self->owner->field_0x218) == 4)
            return 2;
        UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
        if (fn_710117b348(animation, fn_7100d2b3a8()))
            return 2;
    }
    if (self->follow)
        fn_7101103080(reinterpret_cast<UnkAIComponent_CAIComponent*>(ai), self->path, nullptr, nullptr);
    else
        fn_71002ad420(self->path, ai->path);

    UnkGoToParams_l3817f0 params(self->path);
    if (has_ai && ai->field_0x1610) {
        params.field_0x3d = ai->field_0x1610->field_0xc5;
        params.field_0x3e = true;
    }
    UnkGoToPointTarget_l3817f0 point;
    point.vtable = g_unk_7101a25b60 + 2;
    point.point.x = target->field_0x44;
    point.point.y = target->field_0x54;
    point.point.z = target->field_0x64;
    params.has_value = true;
    params.SetValue(CAIGotoPointNavigationState::SPointTarget::refl_GetClass(), &point);
    fn_71006f4b0c(navigation, &params, 1);
    return 2;
}
