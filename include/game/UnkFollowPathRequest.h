#pragma once

// The follow-path request the behaviour-tree actions hand to an actor's navigation (fn_71006f4b0c), vtable
// g_unk_7101a264d0: optional values, each with its "set" flag after it. The order in which the constructor clears
// them is the original's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/behaviortree/CFlyingFollowPathAction.h"
#include "types.h"

// An optional value: the value, then whether it is set.
template <class T>
struct UnkRequestValue {
    T value;
    bool has;

    void Set(const T& v) {
        value = v;
        has = true;
    }
};

// An optional vector.
struct UnkRequestVector {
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
struct __attribute__((packed, aligned(4))) UnkRequestPath {
    u64 value;
    bool has;

    void Set(u64 v) {
        value = v;
        has = true;
    }
};

struct UnkRequestSlot {
    bool flag;
    u64 field_0x8;
    u64 field_0x10;

    void Clear() {
        flag = false;
        field_0x8 = 0;
        field_0x10 = 0;
    }
};

// What to call back: the object and the function.
struct UnkRequestCallback {
    void* context;
    void* function;

    void Clear() {
        context = nullptr;
        function = nullptr;
    }
};

// A list the request owns, freed through its allocator.
struct UnkRequestBytes {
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
struct UnkFollowPathRequest {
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
    UnkRequestValue<f32> acceleration;  // 0x5c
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

    UnkFollowPathRequest() {
        speed.has = false;
        kind = 0;
        callback.Clear();
        field_0x8.Clear();
        vtable = g_unk_7101a264d0 + 0x10;
        has_callback = false;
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

    ~UnkFollowPathRequest() {
        vtable = g_unk_7101a264d0 + 0x10;
        if (list.data) {
            list.size = 0;
            allocator->Free(list.data);
            list.capacity = 0;
        }
    }
};
static_assert(__builtin_offsetof(UnkFollowPathRequest, node) == 0x98, "layout");
static_assert(__builtin_offsetof(UnkFollowPathRequest, list) == 0xd0, "layout");
static_assert(sizeof(UnkFollowPathRequest) == 0x108, "layout");
