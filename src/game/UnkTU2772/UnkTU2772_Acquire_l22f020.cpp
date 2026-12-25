// nn::atk unit: takes a player from the pool's free list (stealing low-priority active players when none is
// free), sets it up and files it into the active list sorted by priority.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
        return reinterpret_cast<UnkAtkPlayer_l22f020*>(reinterpret_cast<u64>(node) -
                                                       __builtin_offsetof(UnkAtkPlayer_l22f020, node));
    }
};
static_assert(__builtin_offsetof(UnkAtkPlayer_l22f020, priority) == 0x204, "priority offset");
static_assert(__builtin_offsetof(UnkAtkPlayer_l22f020, node) == 0x288, "node offset");

bool fn_710122cd08(UnkAtkPlayer_l22f020* self, s32 channels, s32 priority, UnkAtkPlayerCallback_l22f020 callback,
                   void* userData);
struct UnkAtkChannel_b0148;
void fn_710122ceac(UnkAtkChannel_b0148* channel);
void fn_710122ce20(UnkAtkChannel_b0148* channel);

struct UnkAtkPlayerPool_l22f020 {
    u8 pad_0x0[8];
    UnkAtkListNode_l22f020 active;
    UnkAtkListNode_l22f020 free;

    // Stops active players from the lowest priority up until `channels` handles are released; stops
    // none when that would take a player of higher priority than `priority`. Returns the handles released.
    s32 Evict(s32 channels, s32 priority) {
        UnkAtkListNode_l22f020* it = active.next;
        if (it == &active)
            return 0;

        s32 available = 0;
        while (available < channels && it != &active) {
            UnkAtkPlayer_l22f020* player = UnkAtkPlayer_l22f020::FromNode(it);
            if (player->priority == 0xff || player->priority > priority)
                return 0;
            available += player->handleCount;
            it = it->next;
        }
        if (available < channels)
            return 0;

        s32 released = 0;
        while (released < channels) {
            UnkAtkPlayer_l22f020* player = UnkAtkPlayer_l22f020::FromNode(active.next);
            released += player->handleCount;
            UnkAtkPlayerCallback_l22f020 callback = player->callback;
            void* userData = player->userData;
            fn_710122ceac(reinterpret_cast<UnkAtkChannel_b0148*>(player));
            fn_710122ce20(reinterpret_cast<UnkAtkChannel_b0148*>(player));
            if (callback != nullptr)
                callback(player, 2, userData);
        }
        return released;
    }

    // The node an iterator is at, as the member of its player.
    static UnkAtkListNode_l22f020* NodeAt(UnkAtkListNode_l22f020* it) {
        return &UnkAtkPlayer_l22f020::FromNode(it)->node;
    }

    // Files a player into the active list, behind the last one whose priority is not above its own.
    void Insert(UnkAtkPlayer_l22f020* player) {
        UnkAtkListNode_l22f020* first = active.next;
        UnkAtkListNode_l22f020* it = &active;
        while (NodeAt(it) != first) {
            if (UnkAtkPlayer_l22f020::FromNode(NodeAt(it)->prev)->priority <= player->priority)
                break;
            it = it->prev;
        }
        // Links the (lone) node in front of the place found.
        UnkAtkListNode_l22f020* place = NodeAt(it);
        UnkAtkListNode_l22f020* node = &player->node;
        UnkAtkListNode_l22f020* last = node->prev;
        node->prev = it->prev;
        last->next = place;
        place->prev->next = node;
        place->prev = last;
    }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkAtkPlayer_l22f020* fn_710122f020(UnkAtkPlayerPool_l22f020* self, s32 channels, s32 priority,
                                     UnkAtkPlayerCallback_l22f020 callback, void* userData) {
    if (self->free.next == &self->free) {
        if (self->Evict(channels, priority) == 0)
            return nullptr;
    }

    UnkAtkPlayer_l22f020* player = UnkAtkPlayer_l22f020::FromNode(self->free.next);
    if (!fn_710122cd08(player, channels, priority, callback, userData)) {
        if (self->Evict(channels, priority) == 0)
            return nullptr;
        if (!fn_710122cd08(player, channels, priority, callback, userData))
            return nullptr;
    }

    player->priority = priority & 0xff;
    if (&self->free != &player->node)
        player->node.Unlink();
    self->Insert(player);
    return player;
}
