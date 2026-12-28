// CCooldownXBossAIComponent's unit (tools/tu_map.py unit 754): runs the base handler, then reorders the
// component's attacks in the other object's list (+0x28): one goes to the front in state 2, and another to the
// back or the front by the owner's distance.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkSList.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkCooldownListTag_l4d4ec4;
using UnkCooldownList_l4d4ec4 = base::UnkSList<UnkCooldownListTag_l4d4ec4>;
using UnkCooldownNode_l4d4ec4 = UnkCooldownList_l4d4ec4::Node;

struct UnkQueueNode_l4d4ec4 {
    u8 pad_0x0[0x8];
    u64 value;  // 0x8
    u8 pad_0x10[0x8];
    UnkQueueNode_l4d4ec4* next;  // 0x18
};

// The attacks used last, the newest first.
struct UnkQueue_l4d4ec4 {
    u8 pad_0x0[0x10];
    UnkQueueNode_l4d4ec4* head;  // 0x10

    // How many entries come before `v`.
    u32 PositionOf(u64 v) const {
        u32 i = 0;
        for (UnkQueueNode_l4d4ec4* n = head; n; n = n->next) {
            bool before = n->value != v;
            i += before;
            if (!before)
                break;
        }
        return i;
    }

    // Whether `v` is none of the first `depth` entries.
    bool IsOlderThan(u64 v, u32 depth) const {
        bool older = true;
        u32 i = 0;
        for (UnkQueueNode_l4d4ec4* n = head; n && i < depth; n = n->next, ++i) {
            const bool match = n->value == v;
            older &= !match;
            if (match)
                break;
        }
        return older;
    }
};

struct UnkCooldownOther_l4d4ec4 {
    u8 pad_0x0[0x20];
    UnkQueue_l4d4ec4* queue;       // 0x20
    UnkCooldownList_l4d4ec4 list;  // 0x28
};

struct UnkRangeComponent_l4d4ec4 {
    u8 pad_0x0[0x54];
    f32 distance;  // 0x54
};

struct UnkCooldownOwner_l4d4ec4 {
    u8 pad_0x0[0x1b8];
    UnkRangeComponent_l4d4ec4* range;  // 0x1b8
};

struct UnkCooldownAI_l4d4ec4 {
    u8 pad_0x0[0x30];
    UnkCooldownOwner_l4d4ec4* owner;  // 0x30
    u8 pad_0x38[0x1108];
    s32 state;  // 0x1140
    u8 pad_0x1144[0x15130 - 0x1144];
    u8 attack_0x15130[0x3e0];  // 0x15130
    u8 attack_0x15510[0x98];   // 0x15510
    u8 attack_0x155a8[0x274];  // 0x155a8
    f32 value;                 // 0x1581c
    u8 pad_0x15820[0x14];
    bool flag;  // 0x15834
};
static_assert(__builtin_offsetof(UnkCooldownAI_l4d4ec4, attack_0x155a8) == 0x155a8, "layout");
static_assert(__builtin_offsetof(UnkCooldownAI_l4d4ec4, flag) == 0x15834, "layout");

static inline s32 IndexOf(UnkCooldownList_l4d4ec4* list, u64 v) {
    u32 i = 0;
    for (UnkCooldownNode_l4d4ec4* n = list->head; n; n = n->next, ++i)
        if (n->value == v)
            return static_cast<s32>(i);
    return -1;
}

static inline UnkCooldownNode_l4d4ec4* Find(UnkCooldownList_l4d4ec4* list, u64 v) {
    for (UnkCooldownNode_l4d4ec4* n = list->head; n; n = n->next)
        if (n->value == v)
            return n;
    return nullptr;
}

static inline void Erase(UnkCooldownList_l4d4ec4* list, UnkCooldownNode_l4d4ec4* pos) {
    UnkCooldownNode_l4d4ec4* prev = nullptr;
    for (UnkCooldownNode_l4d4ec4* it = list->head; it;) {
        UnkCooldownNode_l4d4ec4* next = it->next;
        if (it == pos) {
            if (prev) {
                prev->next = next;
                if (list->tail == pos)
                    list->tail = prev;
            } else {
                list->head = next;
            }
            if (--list->count == 0) {
                list->head = nullptr;
                list->tail = nullptr;
            }
            list->allocator->Free(pos);
            return;
        }
        prev = it;
        it = next;
    }
}

static inline void MoveToFront(UnkCooldownList_l4d4ec4* list, u64 v) {
    if (UnkCooldownNode_l4d4ec4* n = Find(list, v))
        Erase(list, n);
    list->PushFront(v);
}

static inline void MoveToBack(UnkCooldownList_l4d4ec4* list, u64 v) {
    if (UnkCooldownNode_l4d4ec4* n = Find(list, v))
        Erase(list, n);
    list->PushBack(v);
}

void fn_71004d4ec4(UnkCooldownAI_l4d4ec4* self, UnkCooldownOther_l4d4ec4* other, u32 id, bool flag) {
    fn_710110bb4c(reinterpret_cast<UnkQuetzoaXAI_ovb0134*>(self), reinterpret_cast<UnkQuetzoaOther_ovb0134*>(other),
                  id, flag);
    UnkCooldownList_l4d4ec4* list = &other->list;

    if (self->state == 2 && !self->flag) {
        if (other->queue->PositionOf(reinterpret_cast<u64>(self->attack_0x15130)) != 0 || self->value > 0.0f) {
            u64 first = reinterpret_cast<u64>(self->attack_0x15510);
            if (IndexOf(list, first) >= 0)
                MoveToFront(list, first);
        }
    }

    if (!(self->value > 0.0f))
        return;
    UnkRangeComponent_l4d4ec4* range = self->owner->range;
    bool medium = range && range->distance < 6500.0f && range->distance > 2500.0f;
    bool close = false;
    if (range && range->distance <= 2500.0f)
        close = true;
    u64 ranged = reinterpret_cast<u64>(self->attack_0x155a8);
    UnkCooldownNode_l4d4ec4* n = list->head;
    for (u32 i = 0; i < list->count; ++i) {
        if (n->value == ranged) {
            if (medium) {
                MoveToBack(list, ranged);
                return;
            }
            if (close) {
                if (i != 0 && other->queue->IsOlderThan(ranged, 2))
                    MoveToFront(list, ranged);
                return;
            }
        }
        close = close && n->value != ranged;
        n = n->next;
    }
}
