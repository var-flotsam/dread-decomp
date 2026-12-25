// behaviortree::CBatalloonGoToTargetAction's unit: asks for a new path when it is time to (fn_71003dcd1c) and, when
// there is one to follow, hands it to the owner's navigation: as a kind-4 request with the enemy movement's own
// limits, or as a kind-2 one. Returns whether a path is being followed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkAIComponent.h"
#include "game/UnkFollowPathRequest.h"
#include "game/behaviortree/CFlyingFollowPathAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkBatalloonGoToTarget;
bool fn_71003dcd1c(UnkBatalloonGoToTarget* self);  // Whether it found a new path to the target.
void fn_71003dd2b8(char* p0);                      // The request's callback.

// UnkFollowPathRequest (game/UnkFollowPathRequest.h) with its vtable stored after has_callback is cleared: the
// kind-2 request shows that order, which the other users of the header do not.
struct UnkFollowPathRequest_l3dc89c {
    void* vtable;
    UnkRequestVector field_0x8;
    UnkRequestValue<f32> speed;  // 0x18
    UnkRequestCallback callback;  // 0x20
    bool has_callback;  // 0x30
    u32 kind;  // 0x34
    UnkRequestPath path;  // 0x38
    UnkRequestValue<u32> path_index;  // 0x44
    UnkRequestValue<f32> field_0x4c;
    UnkRequestValue<f32> hare_distance;  // 0x54
    UnkRequestValue<f32> acceleration;   // 0x5c
    UnkRequestValue<f32> field_0x64;
    UnkRequestValue<f32> field_0x6c;
    UnkRequestValue<f32> field_0x74;
    UnkRequestVector direction;  // 0x7c
    f32 field_0x8c;
    bool field_0x90;
    UnkRequestValue<bool> field_0x91;
    UnkRequestValue<bool> field_0x93;
    s32 node;  // 0x98
    bool has_node;  // 0x9c
    UnkRequestValue<bool> field_0x9d;
    bool field_0x9f;  // whether it is set is the first slot's flag
    UnkRequestSlot field_0xa0[2];
    UnkRequestBytes list;  // 0xd0
    u32 field_0xe8;
    bool field_0xec;
    u32 field_0xf0;
    base::IAllocator* allocator;  // 0xf8
    bool field_0x100;
    UnkRequestValue<bool> field_0x101;
    UnkRequestValue<bool> field_0x103;
    UnkRequestValue<bool> field_0x105;

    UnkFollowPathRequest_l3dc89c() {
        speed.has = false;
        kind = 0;
        callback.Clear();
        field_0x8.Clear();
        has_callback = false;
        vtable = g_unk_7101a264d0 + 0x10;
        path.has = false;
        path_index.has = false;
        field_0x4c.has = false;
        hare_distance.has = false;
        acceleration.has = false;
        field_0x64.has = false;
        field_0x6c.has = false;
        field_0x74.has = false;
        field_0x90 = false;
        field_0x91.has = false;
        field_0x93.has = false;
        has_node = false;
        field_0x9d.has = false;
        list.Clear();
        field_0xa0[0].Clear();
        field_0xa0[1].Clear();
        direction.Clear();
        field_0xe8 = 10;
        field_0xec = true;
        field_0xf0 = 15;
        allocator = GetDefaultAllocator();
        field_0x100 = false;
        field_0x101.has = false;
        field_0x103.has = false;
        field_0x105.has = false;
    }

    ~UnkFollowPathRequest_l3dc89c() {
        vtable = g_unk_7101a264d0 + 0x10;
        if (list.data) {
            list.size = 0;
            allocator->Free(list.data);
            list.capacity = 0;
        }
    }
};
static_assert(sizeof(UnkFollowPathRequest_l3dc89c) == 0x108, "layout");

// The kind-4 follow-path block (vtable g_unk_7101a264a8): each value with its "set" flag after it.
struct UnkFollowPathParams_l3dc89c : UnkFollowPathRequest_l3dc89c {
    u32 field_0x108;
    bool has_0x108;
    u8 pad_0x10d[3];
    u32 field_0x110;
    bool has_0x110;
    bool field_0x115;
    bool has_0x115;
    bool field_0x117;
    bool has_0x117;
    bool field_0x119;
    bool has_0x119;
    u8 pad_0x11b[1];
    u32 field_0x11c;
    bool has_0x11c;
    u8 pad_0x121[3];
    u32 field_0x124;
    bool has_0x124;
    bool field_0x129;
    bool has_0x129;
    u8 pad_0x12b[1];
    u32 field_0x12c;
    bool has_0x12c;
    u8 pad_0x131[3];
    u32 field_0x134;
    bool has_0x134;
    bool field_0x139;
    bool has_0x139;
    bool field_0x13b;
    bool has_0x13b;
    u8 pad_0x13d[3];
    u32 field_0x140;
    bool has_0x140;
    u8 pad_0x145[3];
    u32 field_0x148;
    bool has_0x148;
    bool field_0x14d;
    bool has_0x14d;
    bool field_0x14f;
    bool has_0x14f;
    u8 pad_0x151[3];
    u32 field_0x154;
    bool has_0x154;
    u8 pad_0x159[3];
    u32 field_0x15c;
    bool has_0x15c;
    u8 pad_0x161[3];
    f32 field_0x164;
    bool has_0x164;
    u8 pad_0x169[3];
    u32 field_0x16c;
    bool has_0x16c;
    u8 pad_0x171[7];

    UnkFollowPathParams_l3dc89c() {
        vtable = g_unk_7101a264a8 + 0x10;
        has_0x108 = false;
        has_0x110 = false;
        has_0x115 = false;
        has_0x117 = false;
        has_0x119 = false;
        has_0x11c = false;
        has_0x124 = false;
        has_0x129 = false;
        has_0x12c = false;
        has_0x134 = false;
        has_0x139 = false;
        has_0x13b = false;
        has_0x140 = false;
        has_0x148 = false;
        has_0x14d = false;
        has_0x14f = false;
        has_0x154 = false;
        has_0x15c = false;
        has_0x164 = false;
        has_0x16c = false;
    }
};
static_assert(__builtin_offsetof(UnkFollowPathParams_l3dc89c, field_0x139) == 0x139, "layout");
static_assert(__builtin_offsetof(UnkFollowPathParams_l3dc89c, field_0x164) == 0x164, "layout");
static_assert(sizeof(UnkFollowPathParams_l3dc89c) == 0x178, "layout");

// The navigation's char class (CCharClassAINavigationComponent).
struct UnkNavigationClass_l3dc89c : ReflectedObject {
    u8 pad_0x8[0x6c];
    bool field_0x74;
};

// The movement's char class (CCharClassEnemyMovement).
struct UnkMovementClass_l3dc89c : ReflectedObject {
    u8 pad_0x8[0x134];
    u32 field_0x13c;
    u32 field_0x140;
};

struct UnkMovement_l3dc89c {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x58];
    CVector3D direction;  // 0x70
};

struct UnkNavigation_l3dc89c {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
};

struct UnkBatalloonOwner_l3dc89c {
    u8 pad_0x0[0x218];
    UnkMovement_l3dc89c* movement;  // 0x218
    u8 pad_0x220[0x20];
    UnkAIComponent* ai;  // 0x240
};

struct UnkPath_l3dc89c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual bool vf_0x20();  // whether it is still being followed
};

struct UnkBatalloonGoToTarget_l3dc89c {
    u8 pad_0x0[0x18];
    UnkBatalloonOwner_l3dc89c* owner;  // 0x18
    u8 pad_0x20[0xc];
    f32 fAcceleration;  // 0x2c
    f32 speed;          // 0x30
    f32 fHareDistance;  // 0x34
    bool field_0x38;
    bool field_0x39;
    bool by_movement;   // 0x3a: a kind-4 request
    u8 pad_0x3b[0x1];
    bool keep_direction;  // 0x3c
    u8 pad_0x3d[0x3];
    UnkPath_l3dc89c* path;  // 0x40
    u32 path_index;         // 0x48
    u8 pad_0x4c[0x12ad8 - 0x4c];
    UnkRequestCallback callback;  // 0x12ad8
};
static_assert(__builtin_offsetof(UnkBatalloonGoToTarget_l3dc89c, callback) == 0x12ad8, "layout");

// Sets an optional vector from a plain one, copied as a block.
static inline void SetVector(UnkRequestVector& option, CVector3D value) {
    reinterpret_cast<CVector3D&>(option.value) = value;
    option.has = true;
}

bool fn_71003dc89c(UnkBatalloonGoToTarget_l3dc89c* self) {
    UnkAIComponent* ai = self->owner->ai;
    auto* navigation = ai ? reinterpret_cast<UnkNavigation_l3dc89c*>(fn_71010fccf8(ai)) : nullptr;
    ReflectedObject* object = navigation ? navigation->char_class : nullptr;
    auto* navigation_class = object && fn_710009d50c(object->refl_GetDynamicClass(), fn_71006f5fbc())
                                 ? static_cast<UnkNavigationClass_l3dc89c*>(object)
                                 : nullptr;
    UnkMovement_l3dc89c* movement = self->owner->movement;
    object = movement ? movement->char_class : nullptr;
    auto* movement_class = object && fn_710009d50c(object->refl_GetDynamicClass(), fn_710095629c())
                               ? static_cast<UnkMovementClass_l3dc89c*>(object)
                               : nullptr;

    bool following = false;
    if (ai && navigation_class && movement_class) {
        bool retargeted = fn_71003dcd1c(reinterpret_cast<UnkBatalloonGoToTarget*>(self));
        following = self->path && self->path->vf_0x20();
        if (retargeted && following) {
            if (self->by_movement) {
                UnkFollowPathParams_l3dc89c request;
                request.kind = 4;
                request.path.Set(reinterpret_cast<u64>(self->path));
                request.path_index.Set(self->path_index);
                self->callback.context = self;
                self->callback.function = reinterpret_cast<void*>(fn_71003dd2b8);
                request.speed.Set(self->speed);
                request.acceleration.Set(self->fAcceleration);
                request.field_0x139 = true;
                request.has_0x139 = true;
                request.field_0x13b = true;
                request.has_0x13b = true;
                request.field_0x148 = movement_class->field_0x140;
                request.has_0x148 = true;
                request.field_0x140 = movement_class->field_0x13c;
                request.has_0x140 = true;
                request.hare_distance.Set(self->fHareDistance);
                request.field_0x164 = self->fHareDistance;
                request.has_0x164 = true;
                request.field_0x93.Set(self->field_0x39);
                request.field_0x129 = false;
                request.has_0x129 = true;
                request.field_0x117 = false;
                request.has_0x117 = true;
                fn_71006f4b0c(navigation, &request, 1);
            } else {
                UnkFollowPathRequest_l3dc89c request;
                request.kind = 2;
                self->callback.context = self;
                self->callback.function = reinterpret_cast<void*>(fn_71003dd2b8);
                request.path.Set(reinterpret_cast<u64>(self->path));
                request.path_index.Set(self->path_index);
                request.speed.Set(self->speed);
                request.hare_distance.Set(self->fHareDistance);
                request.acceleration.Set(self->fAcceleration);
                request.field_0x101.Set(self->field_0x38);
                if (self->keep_direction)
                    SetVector(request.direction, movement->direction);
                request.field_0x105.Set(navigation_class->field_0x74);
                request.callback = self->callback;
                request.has_callback = true;
                request.field_0x93.Set(self->field_0x39);
                fn_71006f4b0c(navigation, &request, 1);
            }
        }
    }
    return following;
}
