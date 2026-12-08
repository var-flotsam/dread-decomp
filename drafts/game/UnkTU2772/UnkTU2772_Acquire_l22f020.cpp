// nn::atk unit: takes a player from the pool's free list (stealing low-priority active players when none is
// free), sets it up and files it into the active list sorted by priority. Names and layouts are placeholders.
#include "types.h"

// Intrusive doubly linked list node: a lone node links to itself.
struct UnkAtkListNode_l22f020 {
    UnkAtkListNode_l22f020* prev;
    UnkAtkListNode_l22f020* next;

    // Takes this node out of its ring, leaving it linked to itself.
    void Unlink() {
        UnkAtkListNode_l22f020* last = next;
        UnkAtkListNode_l22f020* lastPrev = last->prev;
        prev->next = last;
        last->prev = prev;
        lastPrev->next = this;
        prev = lastPrev;
    }

    // Links a lone node in front of this one.
    void LinkPrev(UnkAtkListNode_l22f020* node) {
        UnkAtkListNode_l22f020* lastPrev = node->prev;
        node->prev = prev;
        lastPrev->next = this;
        prev->next = node;
        prev = lastPrev;
    }
};

struct UnkAtkPlayer_l22f020;
typedef void (*UnkAtkPlayerCallback_l22f020)(UnkAtkPlayer_l22f020* player, s32 reason, void* userData);

struct UnkAtkPlayer_l22f020 {
    u8 pad_0x0[0x1c4];
    s32 handleCount;
    UnkAtkPlayerCallback_l22f020 callback;
    void* userData;
    u8 pad_0x1d8[0x2c];
    s32 priority;
    u8 pad_0x208[0x80];
    UnkAtkListNode_l22f020 node;

    static UnkAtkPlayer_l22f020* FromNode(UnkAtkListNode_l22f020* node) {
        return reinterpret_cast<UnkAtkPlayer_l22f020*>(reinterpret_cast<u8*>(node) -
                                                       __builtin_offsetof(UnkAtkPlayer_l22f020, node));
    }
};
static_assert(__builtin_offsetof(UnkAtkPlayer_l22f020, priority) == 0x204, "priority offset");
static_assert(__builtin_offsetof(UnkAtkPlayer_l22f020, node) == 0x288, "node offset");

bool fn_710122cd08(UnkAtkPlayer_l22f020* self, s32 channels, s32 priority, UnkAtkPlayerCallback_l22f020 callback,
                   void* userData);
void fn_710122ceac(char* p0);
void fn_710122ce20(char* p0);

struct UnkAtkPlayerPool_l22f020 {
    u8 pad_0x0[8];
    UnkAtkListNode_l22f020 active;
    UnkAtkListNode_l22f020 free;

    // Stops active players from the lowest priority up until `channels` handles are released; fails
    // without stopping any when that would take a player of higher priority than `priority`.
    bool Evict(s32 channels, s32 priority) {
        UnkAtkListNode_l22f020* first = active.next;
        if (first == &active)
            return false;

        s32 available = 0;
        for (UnkAtkListNode_l22f020* it = first; available < channels && it != &active; it = it->next) {
            UnkAtkPlayer_l22f020* player = UnkAtkPlayer_l22f020::FromNode(it);
            if (player->priority == 0xff || player->priority > priority)
                return false;
            available += player->handleCount;
        }
        if (available < channels)
            return false;

        s32 released = 0;
        UnkAtkListNode_l22f020* it = first;
        for (;;) {
            UnkAtkPlayer_l22f020* player = UnkAtkPlayer_l22f020::FromNode(it);
            UnkAtkPlayerCallback_l22f020 callback = player->callback;
            void* userData = player->userData;
            released += player->handleCount;
            fn_710122ceac(reinterpret_cast<char*>(player));
            fn_710122ce20(reinterpret_cast<char*>(player));
            if (callback != nullptr)
                callback(player, 2, userData);
            if (released >= channels)
                break;
            it = active.next;
        }
        return released != 0;
    }
};

UnkAtkPlayer_l22f020* fn_710122f020(UnkAtkPlayerPool_l22f020* self, s32 channels, s32 priority,
                                     UnkAtkPlayerCallback_l22f020 callback, void* userData) {
    UnkAtkListNode_l22f020* node = self->free.next;
    if (node == &self->free) {
        if (!self->Evict(channels, priority))
            return nullptr;
        node = self->free.next;
    }

    UnkAtkPlayer_l22f020* player = UnkAtkPlayer_l22f020::FromNode(node);
    if (!fn_710122cd08(player, channels, priority, callback, userData)) {
        if (!self->Evict(channels, priority))
            return nullptr;
        if (!fn_710122cd08(player, channels, priority, callback, userData))
            return nullptr;
    }

    player->priority = static_cast<u8>(priority);
    if (&self->free != &player->node)
        player->node.Unlink();

    // Walk back from the end to the last player whose priority is not above this one's.
    UnkAtkListNode_l22f020* first = self->active.next;
    UnkAtkListNode_l22f020* pos = first;
    for (UnkAtkListNode_l22f020* it = &self->active; first != it; it = it->prev) {
        if (UnkAtkPlayer_l22f020::FromNode(it->prev)->priority <= player->priority) {
            pos = it;
            break;
        }
    }
    pos->LinkPrev(&player->node);
    return player;
}
