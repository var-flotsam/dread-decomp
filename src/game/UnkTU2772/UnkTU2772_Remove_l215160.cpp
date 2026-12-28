// nn::atk unit 2772: removes an item from the mixer's list (head at +0x890) while holding the lock at
// +0x8a0 of the object fn_71001039f8 returns.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>
#include "game/UnkTU99.h"
#include "types.h"

struct UnkAtkRemLink {
    UnkAtkRemLink* prev;
    UnkAtkRemLink* next;

    void Unlink(UnkAtkRemLink* end) {
        UnkAtkRemLink* last = end->prev;
        prev->next = end;
        end->prev = prev;
        last->next = this;
        prev = last;
    }
    void Unlink() { Unlink(next); }
};

struct UnkAtkRemItem {
    u8 pad_0x0[0x40];
    UnkAtkRemLink link;  // 0x40
};

static inline UnkAtkRemItem* ItemOf(UnkAtkRemLink* link) {
    return reinterpret_cast<UnkAtkRemItem*>(reinterpret_cast<u8*>(link) - __builtin_offsetof(UnkAtkRemItem, link));
}

struct UnkAtkRemIterator {
    UnkAtkRemLink* node;

    bool operator!=(const UnkAtkRemIterator& other) const { return node != other.node; }
    UnkAtkRemItem& operator*() const { return *ItemOf(node); }
    UnkAtkRemIterator& operator++() {
        node = node->next;
        return *this;
    }
};

struct UnkAtkRemList {
    UnkAtkRemLink head;

    UnkAtkRemIterator begin() { return {head.next}; }
    UnkAtkRemIterator end() { return {&head}; }
    void Erase(UnkAtkRemIterator it) {
        if (it != end())
            it.node->Unlink();
    }
    void Remove(const UnkAtkRemItem* item) {
        for (UnkAtkRemIterator it = begin(); it != end(); ++it) {
            if (&*it == item) {
                Erase(it);
                break;
            }
        }
    }
};

struct UnkAtkRemOwner {
    u8 pad_0x0[0x890];
    UnkAtkRemList items;  // 0x890
};

struct UnkAtkRemGlobals {
    u8 pad_0x0[0x8a0];
    nn::os::MutexType lock;  // 0x8a0
};

static inline nn::os::MutexType* AtkRemLock() {
    return &static_cast<UnkAtkRemGlobals*>(fn_71001039f8())->lock;
}

void fn_7101215160(UnkAtkRemOwner* self, UnkAtkRemItem* item) {
    nn::os::LockMutex(AtkRemLock());
    self->items.Remove(item);
    nn::os::UnlockMutex(AtkRemLock());
}
