// behaviortree::CQuetzoaFollowPathAction unit: the action's start. Resets its state, keeps the owner's
// position, rescales the owner's movement velocity and hands the navigation a follow-path request (kind 2)
// along the CQuetzoaAIComponent's path. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CMovementComponent.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU2523.h"
#include "game/behaviortree/CFlyingFollowPathAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::reflection::ReflectedObject;

template <class T>
struct UnkOpt_l64755c {
    T value;
    bool has;

    void Set(const T& v) {
        value = v;
        has = true;
    }
};

struct UnkOptVec3_l64755c {
    base::math::Vector3 value;
    bool has;

    void Clear() {
        value.x = 0.0f;
        value.y = 0.0f;
        value.z = 0.0f;
        has = false;
    }
    void Set(const base::math::Vector3& v) {
        value = v;
        has = true;
    }
};

struct __attribute__((packed, aligned(4))) UnkOptPath_l64755c {
    void* value;
    bool has;

    void Set(void* v) {
        value = v;
        has = true;
    }
};

struct UnkParamSlot_l64755c {
    bool flag;
    u64 field_0x8;
    u64 field_0x10;

    void Clear() {
        flag = false;
        field_0x8 = 0;
        field_0x10 = 0;
    }
};

struct UnkParamList_l64755c {
    bool flag;
    void* data;
    u32 size;
    u32 capacity;

    void Clear() {
        flag = false;
        data = nullptr;
        size = 0;
        capacity = 0;
    }
};

// A follow-path navigation request (vtable g_unk_7101a264d0).
struct UnkFollowPathRequest_l64755c {
    void* vtable;
    UnkOptVec3_l64755c field_0x8;
    UnkOpt_l64755c<f32> speed;  // 0x18
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u32 kind;                            // 0x34
    UnkOptPath_l64755c path;             // 0x38
    UnkOpt_l64755c<u32> path_index;      // 0x44
    UnkOpt_l64755c<f32> field_0x4c;
    UnkOpt_l64755c<f32> field_0x54;
    UnkOpt_l64755c<f32> field_0x5c;
    UnkOpt_l64755c<f32> field_0x64;
    UnkOpt_l64755c<f32> field_0x6c;
    UnkOpt_l64755c<f32> field_0x74;
    UnkOptVec3_l64755c direction;        // 0x7c
    f32 field_0x8c;
    bool field_0x90;
    UnkOpt_l64755c<bool> field_0x91;
    UnkOpt_l64755c<bool> field_0x93;
    s32 node;       // 0x98
    bool has_node;  // 0x9c
    UnkOpt_l64755c<bool> field_0x9d;
    bool field_0x9f;
    UnkParamSlot_l64755c field_0xa0[2];  // the first flag is field_0x9f's "set"
    UnkParamList_l64755c list;           // 0xd0
    u32 field_0xe8;
    bool field_0xec;
    u32 field_0xf0;
    base::IAllocator* allocator;  // 0xf8
    bool field_0x100;
    UnkOpt_l64755c<bool> field_0x101;
    UnkOpt_l64755c<bool> field_0x103;
    UnkOpt_l64755c<bool> field_0x105;

    UnkFollowPathRequest_l64755c() {
        field_0x8.Clear();
        speed.has = false;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = false;
        kind = 0;
        vtable = g_unk_7101a264d0 + 0x10;
        path.has = false;
        path_index.has = false;
        field_0x4c.has = false;
        field_0x54.has = false;
        field_0x5c.has = false;
        field_0x64.has = false;
        field_0x6c.has = false;
        field_0x74.has = false;
        field_0x90 = false;
        field_0x91.has = false;
        field_0x93.has = false;
        has_node = false;
        field_0x9d.has = false;
        field_0xa0[0].Clear();
        field_0xa0[1].Clear();
        list.Clear();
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

    ~UnkFollowPathRequest_l64755c() {
        vtable = g_unk_7101a264d0 + 0x10;
        if (list.data) {
            list.size = 0;
            allocator->Free(list.data);
            list.capacity = 0;
        }
    }
};
static_assert(__builtin_offsetof(UnkFollowPathRequest_l64755c, node) == 0x98, "layout");
static_assert(__builtin_offsetof(UnkFollowPathRequest_l64755c, list) == 0xd0, "layout");
static_assert(sizeof(UnkFollowPathRequest_l64755c) == 0x108, "layout");

struct UnkPathOwner_l64755c {
    u8 pad_0x0[0x30];
    u8 path[8];  // 0x30
};

// A handle to the path's owner: when its count is zero it is told so (vf_0x10).
struct UnkPathHandle_l64755c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    u32 count;                    // 0x8
    UnkPathOwner_l64755c* owner;  // 0x10
};

struct UnkQuetzoaAI_l64755c : ReflectedObject {
    u8 pad_0x8[0x14a70 - 0x8];
    u32 path_index;  // 0x14a70
    u8 pad_0x14a74[0x14ac8 - 0x14a74];
    UnkPathHandle_l64755c* path;  // 0x14ac8
};

struct UnkMover_l64755c {
    u8 pad_0x0[0x40];
    base::math::Vector3 dir;  // 0x40
    u8 pad_0x4c[0x70 - 0x4c];
    base::math::Vector3 direction;  // 0x70
    u8 pad_0x7c[0x10c - 0x7c];
    base::math::Vector3 velocity;  // 0x10c
    f32 speed;                     // 0x118
};

struct UnkNavKind_l64755c {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkNavEntry_l64755c {
    u8 pad_0x0[0x10];
    UnkNavKind_l64755c* field_0x10;
};

struct UnkNavState_l64755c {
    UnkNavEntry_l64755c* entry;
    u8 pad_0x8[8];
    void* field_0x10;
};

struct UnkNavigation_l64755c {
    u8 pad_0x0[0xb0];
    UnkNavState_l64755c* state;  // 0xb0
};

struct UnkOwner_l64755c {
    u8 pad_0x0[0x1f0];
    UnkMover_l64755c* mover;  // 0x1f0
    u8 pad_0x1f8[0x240 - 0x1f8];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    UnkNavigation_l64755c* navigation;  // 0x298
};

struct UnkQuetzoaFollowPath_l64755c {
    u8 pad_0x0[0x18];
    UnkOwner_l64755c* owner;  // 0x18
    u8 pad_0x20[0x2c - 0x20];
    bool field_0x2c;
    f32 field_0x30;
    u8 pad_0x34[4];
    f32 speed;                       // 0x38
    UnkKraidCreatureVec position;    // 0x3c
};

static inline f32 MoverSpeed_l64755c(UnkMover_l64755c* mover) {
    return fn_71010d0c64(reinterpret_cast<UnkMovement_l6fe9d4*>(mover));
}

// The object as a CQuetzoaAIComponent, or null when it is none.
static inline UnkQuetzoaAI_l64755c* QuetzoaAI_l64755c(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100649630())
               ? static_cast<UnkQuetzoaAI_l64755c*>(object)
               : nullptr;
}

void fn_710064755c(UnkQuetzoaFollowPath_l64755c* self) {
    self->field_0x2c = false;
    self->field_0x30 = 1.0f;
    {
        UnkKraidCreatureVec position = fn_7100d7be08(self->owner);
        self->position.x = position.x;
        self->position.y = position.y;
        self->position.z = position.z;
    }

    UnkQuetzoaAI_l64755c* ai = QuetzoaAI_l64755c(self->owner->ai);
    UnkNavigation_l64755c* navigation;
    UnkMover_l64755c* mover;
    if (!ai || !(navigation = self->owner->navigation) || !(mover = self->owner->mover))
        return;

    f32 ratio = 0.0f;
    if (mover->speed > 0.0f && MoverSpeed_l64755c(mover) > 0.0f) {
        f32 r = mover->speed / MoverSpeed_l64755c(mover);
        ratio = !(r >= 1.0f) ? r : 1.0f;
    }
    f32 scale = MoverSpeed_l64755c(mover);
    f32 x = ratio * (scale * mover->dir.x);
    f32 y = ratio * (scale * mover->dir.y);
    f32 z = ratio * (scale * mover->dir.z);
    mover->velocity.x = x;
    mover->velocity.y = y;
    mover->velocity.z = z;
    mover->speed = sqrtf(x * x + y * y + z * z);

    UnkFollowPathRequest_l64755c request;
    request.kind = 2;
    if (UnkPathHandle_l64755c* handle = ai->path) {
        u32 count = handle->count;
        UnkPathOwner_l64755c* path_owner = handle->owner;
        if (count == 0)
            handle->vf_0x10();
        if (path_owner) {
            request.path.Set(path_owner->path);
            request.path_index.Set(ai->path_index);
            request.direction.Set(mover->direction);
            request.speed.Set(self->speed);
            request.field_0x91.Set(false);
            request.field_0x93.Set(true);
            UnkNavState_l64755c* state = navigation->state;
            bool flag = false;
            if (state->entry && state->entry->field_0x10 && state->entry->field_0x10->kind == 2)
                flag = state->field_0x10 != nullptr;
            request.field_0x9f = flag;
            request.field_0xa0[0].flag = true;
            fn_71006f4b0c(navigation, &request, 1);
        }
    }
}
