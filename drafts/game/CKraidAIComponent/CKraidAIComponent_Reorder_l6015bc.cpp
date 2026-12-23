// The CKraidAIComponent unit. fn_71006015bc runs the base handler, then reorders the entries of the other
// object's list according to its track list and the component's state. Names and layouts are placeholders.
#include "base/UnkSList.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkKraidListTag_l6015bc;
using UnkKraidList_l6015bc = base::UnkSList<UnkKraidListTag_l6015bc>;

struct UnkKraidTrackNode_l6015bc {
    u8 pad_0x0[0x8];
    u64 value;  // 0x8
    u8 pad_0x10[0x8];
    UnkKraidTrackNode_l6015bc* next;  // 0x18
};

struct UnkKraidTracks_l6015bc {
    u8 pad_0x0[0x8];
    u32 count;  // 0x8
    u8 pad_0xc[0x4];
    UnkKraidTrackNode_l6015bc* head;  // 0x10
    UnkKraidTrackNode_l6015bc* tail;  // 0x18
};

struct UnkKraidOther_l6015bc {
    u8 pad_0x0[0x20];
    UnkKraidTracks_l6015bc* tracks;  // 0x20
    UnkKraidList_l6015bc list;       // 0x28
};

struct UnkKraidAI_l6015bc {
    u8 pad_0x0[0x1140];
    s32 state;  // 0x1140
    u8 pad_0x1144[0x14a38 - 0x1144];
    u8 entry_0x14a38[0x68];
    u8 entry_0x14aa0[0x38];
    u8 entry_0x14ad8[0xa8];
    u8 entry_0x14b80[0x40];
    u8 entry_0x14bc0[0x8];
};
static_assert(__builtin_offsetof(UnkKraidAI_l6015bc, entry_0x14bc0) == 0x14bc0, "layout");

// Whether `value` is the first track, looking no further than `stop`.
static inline bool IsFirstBefore_l6015bc(UnkKraidTracks_l6015bc* tracks, u64 value, u64 stop) {
    bool found = false;
    u32 index = 0;
    for (UnkKraidTrackNode_l6015bc* n = tracks->head; n && n->value != stop; n = n->next) {
        const bool match = n->value == value;
        found |= match;
        index += !match;
        if (match)
            break;
    }
    return found && index == 0;
}

static inline s32 IndexOf_l6015bc(UnkKraidList_l6015bc& list, u64 v) {
    u32 i = 0;
    for (UnkKraidList_l6015bc::Node* n = list.head; n; n = n->next, ++i)
        if (n->value == v)
            return static_cast<s32>(i);
    return -1;
}

// Unlinks and frees the node holding `v`; nothing when it is not there.
static inline void Remove_l6015bc(UnkKraidList_l6015bc& list, u64 v) {
    UnkKraidList_l6015bc::Node* n = list.head;
    while (n && n->value != v)
        n = n->next;
    if (n)
        list.Remove(n);
}

void fn_71006015bc(UnkKraidAI_l6015bc* self, UnkKraidOther_l6015bc* other, u32 id, bool flag) {
    fn_710110bb4c(reinterpret_cast<UnkQuetzoaXAI_ovb0134*>(self), reinterpret_cast<UnkQuetzoaOther_ovb0134*>(other),
                  id, flag);
    if (IsFirstBefore_l6015bc(other->tracks, reinterpret_cast<u64>(self->entry_0x14bc0),
                              reinterpret_cast<u64>(self->entry_0x14b80))) {
        u64 entry = reinterpret_cast<u64>(self->entry_0x14aa0);
        if (IndexOf_l6015bc(other->list, entry) >= 0) {
            Remove_l6015bc(other->list, entry);
            other->list.PushFront(entry);
        }
    }
    if (self->state == 1) {
        // The tracks at the head of the list that are +0x14aa0 or +0x14a38.
        u32 leading = 0;
        for (UnkKraidTrackNode_l6015bc* n = other->tracks->head; n; n = n->next) {
            bool ours = n->value == reinterpret_cast<u64>(self->entry_0x14aa0) ||
                        n->value == reinterpret_cast<u64>(self->entry_0x14a38);
            leading += ours;
            if (!ours)
                break;
        }
        if (leading >= 3) {
            u64 entry = reinterpret_cast<u64>(self->entry_0x14ad8);
            if (IndexOf_l6015bc(other->list, entry) >= 0) {
                Remove_l6015bc(other->list, entry);
                other->list.PushFront(entry);
            }
        }
    } else if (other->tracks->count == 1) {
        u64 only = other->tracks->tail->value;
        if (only == reinterpret_cast<u64>(self->entry_0x14a38) && IndexOf_l6015bc(other->list, only) >= 0) {
            Remove_l6015bc(other->list, only);
            other->list.PushBack(only);
        }
    }
}
