// Unit 2506: removes a collider entry. While the owner is locked the entry is queued on a pending
// list; otherwise a collider group is detached first, then the object is deleted and its node
// unlinked and freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkSList.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2510.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkStruct_7100861148_Collider : ReflectedObject {
    u8 pad_0x8[0x28];
    void* field_0x30;
};

struct UnkColliderNode_ld46e8c {
    ReflectedObject* object;
    UnkColliderNode_ld46e8c* next;
};

struct UnkPendingTag_ld46e8c;

struct UnkColliderSet_ld46e8c {
    u8 pad_0x0[0x40];
    base::UnkLinkedList<UnkColliderNode_ld46e8c> entries;
    u8 pad_0x68[0xd8];
    bool locked;
    u8 pad_0x141[0x37];
    base::UnkSList<UnkPendingTag_ld46e8c> pending;
};
static_assert(__builtin_offsetof(UnkColliderSet_ld46e8c, locked) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkColliderSet_ld46e8c, pending) == 0x178, "layout");

using EntryList = base::UnkLinkedList<UnkColliderNode_ld46e8c>;

// Unlinks `node` (found from the head) and frees it.
static inline void EraseNode(EntryList& list, UnkColliderNode_ld46e8c* node) {
    UnkColliderNode_ld46e8c* last = nullptr;
    UnkColliderNode_ld46e8c* it = list.head;
    while (it) {
        UnkColliderNode_ld46e8c* prev = last;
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

void fn_7100d46e8c(UnkColliderSet_ld46e8c* self, UnkColliderNode_ld46e8c** handle) {
    if (self->locked) {
        self->pending.PushBack(reinterpret_cast<const u64&>(*handle));
        return;
    }
    if (fn_710009d52c((*handle)->object->refl_GetDynamicClass(), fn_7100d454fc())) {
        ReflectedObject* object = (*handle)->object;
        auto* group = object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100d454fc())
                          ? static_cast<UnkStruct_7100861148_Collider*>(object)
                          : nullptr;
        // fn_7100d47038 is declared with fn_7100d46ca0's views of the owner and the collider.
        fn_7100d47038(reinterpret_cast<UnkTU2506Owner_ld46ca0*>(self), reinterpret_cast<UnkCollider_ld46ca0*>(group));
        if (group->field_0x30)
            fn_7100d5ac50(group->field_0x30, group);
    }
    if (!*handle)
        return;
    delete (*handle)->object;
    EraseNode(self->entries, *handle);
}
