// Unit 2506: releases an entry of the owner's object list: queued while the owner is busy, otherwise
// a collider is handed back to its owner, the object deleted and its node unlinked and freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkSList.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2510.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkTU2506ObjectTag;
struct UnkTU2506PendingTag;

using UnkObjectList_ld46ca0 = base::UnkSList<UnkTU2506ObjectTag>;
using UnkObjectNode_ld46ca0 = UnkObjectList_ld46ca0::Node;

struct UnkCollider_ld46ca0 : ReflectedObject {
    u8 pad_0x8[0x28];
    void* owner;
};

struct UnkTU2506Owner_ld46ca0 {
    u8 pad_0x0[0x38];
    UnkObjectList_ld46ca0 objects;
    u8 pad_0x68[0xd8];
    bool busy;
    u8 pad_0x141[0x7];
    base::UnkSList<UnkTU2506PendingTag> pending;
};
static_assert(__builtin_offsetof(UnkTU2506Owner_ld46ca0, busy) == 0x140, "UnkTU2506Owner_ld46ca0 layout");
static_assert(__builtin_offsetof(UnkTU2506Owner_ld46ca0, pending) == 0x148, "UnkTU2506Owner_ld46ca0 layout");

static inline ReflectedObject* ObjectOf(UnkObjectNode_ld46ca0* node) {
    return reinterpret_cast<ReflectedObject*>(node->value);
}

// Unlinks a node (found from the head) and frees it.
static inline void EraseNode(UnkObjectList_ld46ca0& list, UnkObjectNode_ld46ca0* node) {
    UnkObjectNode_ld46ca0* last = nullptr;
    UnkObjectNode_ld46ca0* it = list.head;
    while (it) {
        UnkObjectNode_ld46ca0* prev = last;
        last = it;
        it = it->next;
        if (last != node)
            continue;
        if (prev)
            prev->next = it;
        else
            list.head = it;
        if (prev && list.tail == node)
            list.tail = prev;
        if (--list.count == 0) {
            list.head = nullptr;
            list.tail = nullptr;
        }
        list.allocator->Free(node);
        return;
    }
}

void fn_7100d46ca0(UnkTU2506Owner_ld46ca0* self, UnkObjectNode_ld46ca0** entry) {
    if (self->busy) {
        self->pending.PushBack(reinterpret_cast<const u64&>(*entry));
        return;
    }
    if (fn_710009d52c(ObjectOf(*entry)->refl_GetDynamicClass(), fn_7100d361c0())) {
        ReflectedObject* object = ObjectOf(*entry);
        auto* collider = object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100d361c0())
                             ? static_cast<UnkCollider_ld46ca0*>(object)
                             : nullptr;
        fn_7100d47038(self, collider);
        if (collider->owner)
            fn_7100d5abfc(collider->owner, reinterpret_cast<UnkStruct_7100861148_Collider*>(collider));
    }
    UnkObjectNode_ld46ca0* node = *entry;
    if (!node)
        return;
    delete ObjectOf(node);
    EraseNode(self->objects, *entry);
}
