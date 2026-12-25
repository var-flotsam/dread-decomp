#pragma once

// A collider (game::logic::collision::CCollider, vtable g_unk_7101aa85b0) as a 0x188-byte value that a
// base::global::CRntVector holds (unit 2177 grows one, fn_7100c77bcc): fn_7100d36624 constructs one in place,
// fn_7100d36688 moves one over and its vf_0x8 (fn_7100d3b4c8) destroys it. A placeholder layout: only the
// members those functions touch are spelled out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkColliderHandlerNode {
    void* handler;                 // 0x0
    UnkColliderHandlerNode* next;  // 0x8
};

// A singly linked list whose nodes come from its allocator (vtable g_unk_7101aa8660).
struct UnkColliderHandlerList {
    char* vtable;                  // 0x0
    u32 count;                     // 0x8
    UnkColliderHandlerNode* head;  // 0x10
    UnkColliderHandlerNode* tail;  // 0x18
    base::IAllocator* allocator;   // 0x20
    u32 flags;                     // 0x28
};

struct UnkCollider188 {
    char* vtable;  // 0x0
    u8 pad_0x8[0x120];
    UnkColliderHandlerList handlers;  // 0x128
    void* shape;                      // 0x158: released with the collider (deleted when `owns_shape`)
    bool owns_shape;                  // 0x160
    u32 field_0x164;                  // how many of field_0x168 are in use
    void* field_0x168[4];             // 0x168

    // Its vf_0x8: the destructor (fn_7100d3b4c8).
    void Destroy() { reinterpret_cast<void (**)(UnkCollider188*)>(vtable)[1](this); }
};
static_assert(__builtin_offsetof(UnkCollider188, handlers) == 0x128, "UnkCollider188 layout");
static_assert(__builtin_offsetof(UnkCollider188, field_0x164) == 0x164, "UnkCollider188 layout");
static_assert(sizeof(UnkCollider188) == 0x188, "UnkCollider188 layout");
