#pragma once

// The collision manager (g_unk_71726a4788, 0x6b0 bytes, constructed by fn_7100d46804) as far as the
// collision component's code touches it: the list of collider groups fn_71008625a0 creates, and the
// flags the groups are allocated with.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "types.h"

struct UnkColliderNode;

// A node of the manager's group list.
struct UnkColliderGroupLink {
    UnkColliderNode* group;
    UnkColliderGroupLink* next;
};

struct UnkManager_7100863a8c {
    u8 unk_0x0[0x40];
    base::UnkLinkedList<UnkColliderGroupLink> groups;  // 0x40
    u32 group_alloc_flags;                             // 0x68
    u8 unk_0x6c[0x644];
};
static_assert(sizeof(UnkManager_7100863a8c) == 0x6b0, "UnkManager_7100863a8c placeholder layout");
static_assert(__builtin_offsetof(UnkManager_7100863a8c, group_alloc_flags) == 0x68,
              "UnkManager_7100863a8c placeholder layout");
