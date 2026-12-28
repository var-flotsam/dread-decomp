// behaviortree::CHecathonFollowPathAction unit (862): the action's start. After the base start it sends the
// navigation a follow-path request (kind 2) towards the target of the Hecathon AI's path state, and marks
// the state started.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CFlyingFollowPathAction.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

// An optional value: the value, then whether it is set.
template <class T>
struct UnkOpt_l5a5b98 {
    T value;
    bool has;

    void Set(const T& v) {
        value = v;
        has = true;
    }
};

struct UnkOptVec3_l5a5b98 {
    base::math::Vector3 value;
    bool has;

    void Clear() {
        value.x = 0.0f;
        value.y = 0.0f;
        value.z = 0.0f;
        has = false;
    }
};

// An optional path, 4-byte aligned.
struct __attribute__((packed, aligned(4))) UnkOptPath_l5a5b98 {
    u64 value;
    bool has;

    void Set(u64 v) {
        value = v;
        has = true;
    }
};

struct UnkParamSlot_l5a5b98 {
    bool flag;
    u64 field_0x8;
    u64 field_0x10;

    void Clear() {
        flag = false;
        field_0x8 = 0;
        field_0x10 = 0;
    }
};

// A list the request owns, freed through its allocator.
struct UnkParamList_l5a5b98 {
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

// A navigation request (CFlyingFollowPathAction's kind, vtable g_unk_7101a264d0).
struct UnkFollowPathRequest_l5a5b98 {
    void* vtable;
    UnkOptVec3_l5a5b98 field_0x8;
    UnkOpt_l5a5b98<f32> speed;  // 0x18
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u32 kind;                                    // 0x34
    UnkOptPath_l5a5b98 path;                     // 0x38
    UnkOpt_l5a5b98<u32> path_index;              // 0x44
    UnkOpt_l5a5b98<f32> field_0x4c;
    UnkOpt_l5a5b98<f32> hare_distance;            // 0x54
    UnkOpt_l5a5b98<f32> acceleration;            // 0x5c
    UnkOpt_l5a5b98<f32> field_0x64;
    UnkOpt_l5a5b98<f32> field_0x6c;
    UnkOpt_l5a5b98<f32> field_0x74;
    UnkOptVec3_l5a5b98 direction;                // 0x7c
    f32 field_0x8c;
    bool field_0x90;
    UnkOpt_l5a5b98<bool> field_0x91;
    UnkOpt_l5a5b98<bool> field_0x93;
    s32 node;       // 0x98
    bool has_node;  // 0x9c
    UnkOpt_l5a5b98<bool> field_0x9d;
    UnkParamSlot_l5a5b98 field_0xa0[2];
    UnkParamList_l5a5b98 list;                   // 0xd0
    u32 field_0xe8;
    bool field_0xec;
    u32 field_0xf0;
    base::IAllocator* allocator;               // 0xf8
    bool field_0x100;
    UnkOpt_l5a5b98<bool> field_0x101;
    UnkOpt_l5a5b98<bool> field_0x103;
    UnkOpt_l5a5b98<bool> field_0x105;

    UnkFollowPathRequest_l5a5b98() {
        speed.has = false;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = false;
        kind = 0;
        vtable = g_unk_7101a264d0 + 0x10;
        field_0x8.Clear();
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

    ~UnkFollowPathRequest_l5a5b98() {
        vtable = g_unk_7101a264d0 + 0x10;
        if (list.data) {
            list.size = 0;
            allocator->Free(list.data);
            list.capacity = 0;
        }
    }
};
static_assert(__builtin_offsetof(UnkFollowPathRequest_l5a5b98, node) == 0x98, "layout");
static_assert(__builtin_offsetof(UnkFollowPathRequest_l5a5b98, list) == 0xd0, "layout");
static_assert(sizeof(UnkFollowPathRequest_l5a5b98) == 0x108, "layout");

// Keeps a counted reference for as long as it lives.
struct UnkHeldRef_l5a5b98 {
    WeakHandle* handle;

    explicit UnkHeldRef_l5a5b98(WeakHandle* h) : handle(h) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHeldRef_l5a5b98() { ResetRef(&handle); }

    UnkWeakTarget* Target() const { return handle ? handle->target : nullptr; }
};

struct UnkPathHolder_l5a5b98 {
    u8 pad_0x0[0x30];
    u8 path[8];  // 0x30
};

// The Hecathon AI's path state.
struct UnkPathState_l5a5b98 {
    u32 path_index;
    u8 pad_0x4[0xb2 - 0x4];
    u16 field_0xb2;  // 0xb2
    u8 pad_0xb4[0xc0 - 0xb4];
    WeakHandle* target;  // 0xc0
};

struct UnkHecathonAI_l5a5b98 : ReflectedObject {
    u8 pad_0x8[0x14718 - 0x8];
    UnkPathState_l5a5b98 path_state;  // 0x14718
};

struct UnkOwner_l5a5b98 {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    void* navigation;  // 0x298
};

struct UnkHecathonFollowPath_l5a5b98 {
    u8 pad_0x0[0x18];
    UnkOwner_l5a5b98* owner;  // 0x18
};

void fn_71005a5b98(UnkHecathonFollowPath_l5a5b98* self) {
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    auto* component = static_cast<UnkHecathonAI_l5a5b98*>(self->owner->ai);
    if (!component)
        return;
    bool is_hecathon = fn_710009d50c(component->refl_GetDynamicClass(), fn_71005a7e74());
    UnkHecathonAI_l5a5b98* ai = is_hecathon ? component : nullptr;
    if (!is_hecathon)
        return;
    void* navigation = self->owner->navigation;
    if (!navigation)
        return;

    UnkPathState_l5a5b98* state = &ai->path_state;
    UnkFollowPathRequest_l5a5b98 request;
    request.kind = 2;
    UnkWeakTarget* target = UnkHeldRef_l5a5b98(state->target).Target();
    if (target) {
        request.path.Set(reinterpret_cast<u64>(reinterpret_cast<UnkPathHolder_l5a5b98*>(target)->path));
        request.path_index.Set(state->path_index);
        request.speed.Set(1.0f);
        request.field_0x91.Set(false);
        request.field_0x93.Set(true);
        request.field_0x101.Set(true);
        request.hare_distance.Set(300.0f);
        request.acceleration.Set(9999.0f);
        fn_71006f4b0c(navigation, &request, 1);
    }
    state->field_0xb2 = 1;
}
