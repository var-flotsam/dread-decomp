// Unit 695: removes a listener from a singly linked list held by the object, then clears the
// object's current-listener slot if it is that one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkSList.h"
#include "types.h"

struct UnkListenerTag_l475434;
using UnkListeners_l475434 = base::UnkSList<UnkListenerTag_l475434>;
using UnkListenerNode_l475434 = UnkListeners_l475434::Node;

struct UnkListenerHost_l475434 {
    u64 field_0x0;
    UnkListeners_l475434 listeners;  // 0x8
    u8 pad_0x38[0x78 - 0x38];
    void* current;  // 0x78
};
static_assert(__builtin_offsetof(UnkListenerHost_l475434, current) == 0x78, "");
static_assert(__builtin_offsetof(UnkListenerHost_l475434, listeners.head) == 0x18, "");

static inline s32 IndexOf(UnkListeners_l475434* list, u64 value) {
    u32 i = 0;
    for (UnkListenerNode_l475434* n = list->head; n; n = n->next, ++i) {
        if (n->value == value)
            return static_cast<s32>(i);
    }
    return -1;
}

static inline UnkListenerNode_l475434* Find(UnkListeners_l475434* list, u64 value) {
    for (UnkListenerNode_l475434* n = list->head; n; n = n->next) {
        if (n->value == value)
            return n;
    }
    return nullptr;
}

static inline void Erase(UnkListeners_l475434* list, UnkListenerNode_l475434* node) {
    UnkListenerNode_l475434* prev = nullptr;
    UnkListenerNode_l475434* it = list->head;
    while (it) {
        UnkListenerNode_l475434* cur = it;
        UnkListenerNode_l475434* next = it->next;
        it = next;
        if (cur != node) {
            prev = cur;
            continue;
        }
        if (prev) {
            prev->next = next;
            if (list->tail == node)
                list->tail = prev;
        } else {
            list->head = next;
        }
        if (--list->count == 0) {
            list->head = nullptr;
            list->tail = nullptr;
        }
        list->allocator->Free(node);
        return;
    }
}

void fn_7100475434(UnkListenerHost_l475434* self, void* listener) {
    UnkListeners_l475434* list = &self->listeners;
    u64 key = reinterpret_cast<u64>(listener);
    if (IndexOf(list, key) < 0)
        return;
    if (UnkListenerNode_l475434* node = Find(list, key))
        Erase(list, node);
    if (self->current == listener)
        self->current = nullptr;
}
