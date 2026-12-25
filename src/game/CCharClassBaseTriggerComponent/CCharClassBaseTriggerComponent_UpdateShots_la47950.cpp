// CCharClassBaseTriggerComponent's unit (tools/tu_map.py unit 1562): brings the list of shots inside the trigger
// up to date with the ones found there now: dead ones are dropped, ones still inside are updated, new ones enter
// and the ones gone leave.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

#include <new>

using base::math::Vector3;

struct UnkTriggerShot_la47950 {
    u8 pad_0x0[0x14a];
    bool alive;  // 0x14a
};

// A shot inside the trigger and where it touches.
struct UnkTriggerContact_la47950 {
    UnkTriggerShot_la47950* shot;
    Vector3 point;  // 0x8

    bool IsDead() const { return shot && !shot->alive; }
};
static_assert(sizeof(UnkTriggerContact_la47950) == 0x18, "layout");

// An inline list: its count and room for 64 contacts (4-byte aligned).
struct UnkTriggerContactList_la47950 {
    u32 count;
    u8 storage[64 * sizeof(UnkTriggerContact_la47950)];  // 0x4

    UnkTriggerContactList_la47950() { count = 0; }

    UnkTriggerContact_la47950* begin() { return reinterpret_cast<UnkTriggerContact_la47950*>(&storage); }
    UnkTriggerContact_la47950* end() { return begin() + count; }
    bool IsFull() const { return count >= 64; }

    void Add(const UnkTriggerContact_la47950& item) {
        new (&begin()[count]) UnkTriggerContact_la47950(item);
        ++count;
    }

    void Resize(u32 n) {
        for (u64 i = count; i < n; ++i)
            new (&begin()[i]) UnkTriggerContact_la47950();
        count = n;
    }

    // Removes `pos`, moving the last contact into its place; returns where the next one is.
    UnkTriggerContact_la47950* Erase(UnkTriggerContact_la47950* pos) {
        UnkTriggerContact_la47950* last = end() - 1;
        if (last != pos)
            *pos = *last;
        Resize(count - 1);
        return pos;
    }

    // Where `shot` is, or end().
    UnkTriggerContact_la47950* Find(const UnkTriggerShot_la47950* shot) {
        for (UnkTriggerContact_la47950* it = begin(); it != end(); ++it)
            if (it->shot == shot)
                return it;
        return end();
    }
};
static_assert(sizeof(UnkTriggerContactList_la47950) == 0x604, "layout");

struct UnkShotTrigger_la47950;

struct UnkShotTriggerVtbl_la47950 {
    void* pad_0x0[0x1a8 / 8];
    void (*OnEnter)(UnkShotTrigger_la47950* self, UnkTriggerShot_la47950* shot, Vector3* point);  // 0x1a8
    void (*OnInside)(UnkShotTrigger_la47950* self, UnkTriggerShot_la47950* shot);                 // 0x1b0
    void (*OnExit)(UnkShotTrigger_la47950* self, UnkTriggerShot_la47950* shot, Vector3* point);   // 0x1b8
    void* pad_0x1c0[(0x1e0 - 0x1c0) / 8];
    void (*FindInside)(UnkShotTrigger_la47950* self, UnkTriggerContactList_la47950* found);  // 0x1e0
};
static_assert(__builtin_offsetof(UnkShotTriggerVtbl_la47950, FindInside) == 0x1e0, "layout");

struct UnkShotTrigger_la47950 {
    UnkShotTriggerVtbl_la47950* vtable;
    u8 pad_0x8[0x3ac - 0x8];
    UnkTriggerContactList_la47950 contacts;  // 0x3ac

    // A shot comes in; it is still told when the list is full.
    void Enter(UnkTriggerContact_la47950* contact) {
        if (!contacts.IsFull())
            contacts.Add(*contact);
        vtable->OnEnter(this, contact->shot, &contact->point);
    }

    void Exit(UnkTriggerContact_la47950* pos) {
        UnkTriggerContact_la47950 gone = *pos;
        contacts.Erase(pos);
        vtable->OnExit(this, gone.shot, &gone.point);
    }
};
static_assert(__builtin_offsetof(UnkShotTrigger_la47950, contacts) == 0x3ac, "layout");

void fn_7100a47950(UnkShotTrigger_la47950* self) {
    UnkTriggerContactList_la47950 found;
    self->vtable->FindInside(self, &found);

    UnkTriggerContactList_la47950 gone;
    for (UnkTriggerContact_la47950* contact = self->contacts.begin(); contact != self->contacts.end();) {
        UnkTriggerShot_la47950* shot = contact->shot;
        if (contact->IsDead()) {
            contact = self->contacts.Erase(contact);
            continue;
        }
        UnkTriggerContact_la47950* inside = found.Find(shot);
        if (inside != found.end()) {
            contact->point = inside->point;
            found.Erase(inside);
            self->vtable->OnInside(self, shot);
        } else {
            gone.Add(*contact);
        }
        ++contact;
    }

    for (UnkTriggerContact_la47950* it = found.begin(); it != found.end(); ++it)
        self->Enter(it);

    for (UnkTriggerContact_la47950* it = gone.begin(); it != gone.end(); ++it)
        self->Exit(self->contacts.Find(it->shot));
}
