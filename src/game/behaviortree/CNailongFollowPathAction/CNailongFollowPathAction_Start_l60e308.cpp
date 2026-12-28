// behaviortree::CNailongFollowPathAction's unit (tools/tu_map.py unit 935): the start. After the base start it
// sends the actor's navigation a follow-path request (kind 4) for the Nailong AI's path, with the speeds and
// distances of its char class for the alerted or the calm state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CNailongAIComponent.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkTU365.h"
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
struct UnkFollowPathRequest_l60e308 {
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

    UnkFollowPathRequest_l60e308() {
        speed.has = false;
        field_0x20 = 0;
        field_0x28 = 0;
        kind = 0;
        vtable = g_unk_7101a264d0 + 0x10;
        field_0x8.Clear();
        field_0x30 = false;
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

    ~UnkFollowPathRequest_l60e308() {
        vtable = g_unk_7101a264d0 + 0x10;
        if (list.data) {
            list.size = 0;
            allocator->Free(list.data);
            list.capacity = 0;
        }
    }
};
static_assert(__builtin_offsetof(UnkFollowPathRequest_l60e308, node) == 0x98, "layout");
static_assert(__builtin_offsetof(UnkFollowPathRequest_l60e308, list) == 0xd0, "layout");
static_assert(sizeof(UnkFollowPathRequest_l60e308) == 0x108, "layout");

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

// The Nailong's request (vtable g_unk_7101a264a8).
struct UnkNailongRequest_l60e308 : UnkFollowPathRequest_l60e308 {
    UnkOpt_l5a5b98<f32> field_0x108;
    f32 field_0x110;
    bool has_0x110;
    UnkOpt_l5a5b98<bool> field_0x115;
    UnkOpt_l5a5b98<bool> field_0x117;
    UnkOpt_l5a5b98<bool> field_0x119;
    UnkOpt_l5a5b98<f32> field_0x11c;
    f32 field_0x124;
    bool has_0x124;
    UnkOpt_l5a5b98<bool> field_0x129;
    UnkOpt_l5a5b98<f32> field_0x12c;
    f32 field_0x134;
    bool has_0x134;
    UnkOpt_l5a5b98<bool> field_0x139;
    UnkOpt_l5a5b98<bool> field_0x13b;
    UnkOpt_l5a5b98<f32> field_0x140;
    f32 field_0x148;
    bool has_0x148;
    UnkOpt_l5a5b98<bool> field_0x14d;
    UnkOpt_l5a5b98<bool> field_0x14f;
    UnkOpt_l5a5b98<f32> field_0x154;
    UnkOpt_l5a5b98<f32> field_0x15c;
    f32 field_0x164;
    bool has_0x168;
    UnkOpt_l5a5b98<f32> field_0x16c;

    UnkNailongRequest_l60e308() {
        vtable = g_unk_7101a264a8 + 0x10;
        field_0x108.has = false;
        has_0x110 = false;
        field_0x115.has = false;
        field_0x117.has = false;
        field_0x119.has = false;
        field_0x11c.has = false;
        has_0x124 = false;
        field_0x129.has = false;
        field_0x12c.has = false;
        has_0x134 = false;
        field_0x139.has = false;
        field_0x13b.has = false;
        field_0x140.has = false;
        has_0x148 = false;
        field_0x14d.has = false;
        field_0x14f.has = false;
        field_0x154.has = false;
        field_0x15c.has = false;
        has_0x168 = false;
        field_0x16c.has = false;
    }
};
static_assert(__builtin_offsetof(UnkNailongRequest_l60e308, field_0x139) == 0x139, "layout");
static_assert(__builtin_offsetof(UnkNailongRequest_l60e308, field_0x16c) == 0x16c, "layout");
static_assert(sizeof(UnkNailongRequest_l60e308) == 0x178, "layout");

// The char class: the same six values for the calm and for the alerted state.
struct UnkNailongCharClass_l60e308 : ReflectedObject {
    u8 pad_0x8[0x73c - 0x8];
    f32 calm_0x73c;
    f32 calm_0x740;
    f32 calm_0x744;
    f32 calm_0x748;
    f32 calm_0x74c;
    f32 calm_0x750;
    f32 alerted_0x754;
    f32 alerted_0x758;
    f32 alerted_0x75c;
    f32 alerted_0x760;
    f32 alerted_0x764;
    f32 alerted_0x768;
};
static_assert(__builtin_offsetof(UnkNailongCharClass_l60e308, alerted_0x768) == 0x768, "layout");

struct UnkNailongAI_l60e308 : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x1350 - 0x18];
    u8 part[0x68];   // 0x1350, what fn_71002a76a4 takes
    u32 path_index;  // 0x13b8
    u8 pad_0x13bc[0x14830 - 0x13bc];
    WeakHandle* path;  // 0x14830
};
static_assert(__builtin_offsetof(UnkNailongAI_l60e308, path_index) == 0x13b8, "layout");
static_assert(__builtin_offsetof(UnkNailongAI_l60e308, path) == 0x14830, "layout");

struct UnkNailongActor_l60e308 {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    void* navigation;  // 0x298
};

struct UnkNailongFollowPath_l60e308 {
    u8 pad_0x0[0x18];
    UnkNailongActor_l60e308* actor;  // 0x18
};

// The AI's char class, checked each time it is read.
static inline UnkNailongCharClass_l60e308* CharClass_l60e308(UnkNailongAI_l60e308* ai) {
    ReflectedObject* object = ai->char_class;
    if (!object)
        return nullptr;
    return static_cast<UnkNailongCharClass_l60e308*>(
        fn_710009d50c(object->refl_GetDynamicClass(), fn_7100614184()) ? object : nullptr);
}

void fn_710060e308(UnkNailongFollowPath_l60e308* self) {
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    auto* component = static_cast<UnkNailongAI_l60e308*>(self->actor->ai);
    if (!component)
        return;
    bool is_nailong = fn_710009d50c(component->refl_GetDynamicClass(), fn_710061f464());
    UnkNailongAI_l60e308* ai = is_nailong ? component : nullptr;
    if (!is_nailong)
        return;
    void* navigation = self->actor->navigation;
    if (!navigation)
        return;

    UnkNailongRequest_l60e308 request;
    request.kind = 4;
    UnkBreakableTarget* follow = *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(ai->part));
    if (!follow || !follow->field_0x10)
        return;
    UnkWeakTarget* target = UnkHeldRef_l5a5b98(ai->path).Target();
    request.path.Set(reinterpret_cast<u64>(reinterpret_cast<UnkPathHolder_l5a5b98*>(target)->path));
    request.path_index.Set(static_cast<UnkNailongAI_l60e308*>(self->actor->ai)->path_index);
    request.speed.Set(1.0f);
    request.field_0x91.Set(false);
    request.field_0x93.Set(false);
    request.field_0x139.Set(true);
    request.field_0x13b.Set(true);
    if (fn_7100622194(ai)) {
        request.acceleration.Set(CharClass_l60e308(ai)->alerted_0x764);
        request.field_0x16c.Set(CharClass_l60e308(ai)->alerted_0x760);
        request.field_0x148 = CharClass_l60e308(ai)->alerted_0x768;
        request.has_0x148 = true;
        request.field_0x140.Set(CharClass_l60e308(ai)->alerted_0x758);
        request.field_0x4c.Set(CharClass_l60e308(ai)->alerted_0x754);
        request.field_0x164 = CharClass_l60e308(ai)->alerted_0x75c;
        request.has_0x168 = true;
    } else {
        request.acceleration.Set(CharClass_l60e308(ai)->calm_0x74c);
        request.field_0x16c.Set(CharClass_l60e308(ai)->calm_0x748);
        request.field_0x148 = CharClass_l60e308(ai)->calm_0x750;
        request.has_0x148 = true;
        request.field_0x140.Set(CharClass_l60e308(ai)->calm_0x740);
        request.field_0x4c.Set(CharClass_l60e308(ai)->calm_0x73c);
        request.field_0x164 = CharClass_l60e308(ai)->calm_0x744;
        request.has_0x168 = true;
    }
    fn_71006f4b0c(navigation, &request, 1);
}
