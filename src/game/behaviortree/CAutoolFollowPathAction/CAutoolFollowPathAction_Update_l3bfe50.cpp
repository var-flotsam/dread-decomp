// behaviortree::CAutoolFollowPathAction unit (tools/tu_map.py unit 568): runs the node. While the Autool AI's
// movement target is in mode 2 and has a path, it hands the movement a follow-path request (vtable
// g_unk_7101a264d0, kind 2) built from the AI's path state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/behaviortree/CFlyingFollowPathAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::reflection::ReflectedObject;

extern base::reflection::UnkTunable g_tunable_char_class_autool_ai_component;

// CTunableCharClassAutoolAIComponent's speed limit (+0x3c).
struct UnkAutoolPathTunable_l3bfe50 {
    u8 pad_0x0[0x3c];
    f32 speed_limit;  // 0x3c
};

// An optional value: the value, then whether it is set.
template <class T>
struct UnkOpt_l3bfe50 {
    T value;
    bool has;

    void Set(const T& v) {
        value = v;
        has = true;
    }
};

struct UnkOptVec3_l3bfe50 {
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

// An optional path, 4-byte aligned.
struct __attribute__((packed, aligned(4))) UnkOptPath_l3bfe50 {
    u64 value;
    bool has;
};

struct UnkParamSlot_l3bfe50 {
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
struct UnkParamList_l3bfe50 {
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

// A movement request (CFlyingFollowPathAction's kind, vtable g_unk_7101a264d0).
struct UnkFollowPathRequest_l3bfe50 {
    void* vtable;
    UnkOptVec3_l3bfe50 position;  // 0x8
    UnkOpt_l3bfe50<f32> speed;    // 0x18
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u32 kind;                         // 0x34
    UnkOptPath_l3bfe50 path;          // 0x38
    UnkOpt_l3bfe50<u32> path_index;   // 0x44
    UnkOpt_l3bfe50<f32> field_0x4c;
    UnkOpt_l3bfe50<f32> hare_distance;  // 0x54
    UnkOpt_l3bfe50<f32> acceleration;  // 0x5c
    UnkOpt_l3bfe50<f32> field_0x64;
    UnkOpt_l3bfe50<f32> field_0x6c;
    UnkOpt_l3bfe50<f32> field_0x74;
    UnkOptVec3_l3bfe50 direction;  // 0x7c
    f32 field_0x8c;
    bool field_0x90;
    UnkOpt_l3bfe50<bool> field_0x91;
    UnkOpt_l3bfe50<bool> field_0x93;
    s32 node;       // 0x98
    bool has_node;  // 0x9c
    UnkOpt_l3bfe50<bool> field_0x9d;
    UnkParamSlot_l3bfe50 field_0xa0[2];
    UnkParamList_l3bfe50 list;  // 0xd0
    u32 field_0xe8;
    bool field_0xec;
    u32 field_0xf0;
    base::IAllocator* allocator;  // 0xf8
    bool field_0x100;
    UnkOpt_l3bfe50<bool> field_0x101;
    UnkOpt_l3bfe50<bool> field_0x103;
    UnkOpt_l3bfe50<bool> field_0x105;

    UnkFollowPathRequest_l3bfe50() {
        speed.has = false;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = false;
        kind = 0;
        vtable = g_unk_7101a264d0 + 0x10;
        position.Clear();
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

    ~UnkFollowPathRequest_l3bfe50() {
        vtable = g_unk_7101a264d0 + 0x10;
        if (list.data) {
            list.size = 0;
            allocator->Free(list.data);
            list.capacity = 0;
        }
    }
};
static_assert(__builtin_offsetof(UnkFollowPathRequest_l3bfe50, node) == 0x98, "layout");
static_assert(__builtin_offsetof(UnkFollowPathRequest_l3bfe50, list) == 0xd0, "layout");
static_assert(sizeof(UnkFollowPathRequest_l3bfe50) == 0x108, "layout");

struct UnkAutoolPathState_l3bfe50 {
    f32 speed;  // 0x0
    u8 pad_0x4[4];
    f32 request_speed;             // 0x8
    f32 acceleration;              // 0xc
    base::math::Vector3 position;  // 0x10
};

struct UnkAutoolAI_l3bfe50 : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x14778 - 0x18];
    UnkAutoolPathState_l3bfe50 path;  // 0x14778
};

struct UnkPathMode_l3bfe50 {
    u8 pad_0x0[0x10];
    u32 mode;  // 0x10
};

struct UnkPathSource_l3bfe50 {
    u8 pad_0x0[0x10];
    UnkPathMode_l3bfe50* mode;  // 0x10
};

struct UnkPathTarget_l3bfe50 {
    UnkPathSource_l3bfe50* source;  // 0x0
    u8 pad_0x8[0x8];
    void* path;  // 0x10
};

struct UnkMovement_l3bfe50 {
    u8 pad_0x0[0xb0];
    UnkPathTarget_l3bfe50* target;  // 0xb0
};

struct UnkAutoolOwner_l3bfe50 {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x50];
    UnkMovement_l3bfe50* movement;  // 0x298
};

struct UnkAutoolFollowPath_l3bfe50 {
    u8 pad_0x0[0x18];
    UnkAutoolOwner_l3bfe50* owner;  // 0x18
};

s32 fn_71003bfe50(UnkAutoolFollowPath_l3bfe50* self) {
    auto* component = static_cast<UnkAutoolAI_l3bfe50*>(self->owner->ai);
    if (!component)
        return 6;
    bool is_autool = fn_710009d50c(component->refl_GetDynamicClass(), fn_71003c2a94());
    UnkAutoolAI_l3bfe50* ai = is_autool ? component : nullptr;
    UnkMovement_l3bfe50* movement = self->owner->movement;
    if (!is_autool || !movement)
        return 6;
    // The character class is checked but not used.
    if (ReflectedObject* char_class = ai->char_class)
        fn_710009d50c(char_class->refl_GetDynamicClass(), fn_71003c855c());
    UnkPathTarget_l3bfe50* target = movement->target;
    if (target->source && target->source->mode && target->source->mode->mode == 2 && target->path) {
        UnkAutoolPathState_l3bfe50* state = &ai->path;
        UnkFollowPathRequest_l3bfe50 request;
        request.kind = 2;
        request.acceleration.Set(state->acceleration);
        const base::math::Vector3 position = state->position;
        request.position.Set(position);
        request.speed.Set(state->request_speed);
        f32 limit = reinterpret_cast<UnkAutoolPathTunable_l3bfe50*>(&g_tunable_char_class_autool_ai_component)->speed_limit;
        if (state->speed <= limit) {
            request.speed.Set(0.0f);
            request.acceleration.Set(100.0f);
        }
        fn_71006f4b0c(movement, &request, 0);
    }
    return 2;
}
