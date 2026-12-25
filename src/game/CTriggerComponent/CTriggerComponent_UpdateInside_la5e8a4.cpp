// CTriggerComponent's unit (tools/tu_map.py unit 1578): brings the records of the actors inside the trigger up to
// date with the actors found there now: the ones still inside are updated, the ones gone leave and the new ones
// enter.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/CTriggerComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

#include <new>

using base::math::Vector3;

struct UnkTriggerActor_la5e8a4;
struct UnkTriggerComponent_la603e4;
struct UnkTriggerArg_la603e4;

void fn_7100a603e4(UnkTriggerComponent_la603e4* self, UnkTriggerArg_la603e4* arg);

// A weak reference and three words after it.
struct UnkTriggerWeakRecord_ovb0067 {
    WeakHandle* handle;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;

    // The copy-assignment, out of line (fn_7100a64a58): the handle of the other's target is taken
    // (created on first use) unless both are the same record.
    UnkTriggerWeakRecord_ovb0067& operator=(const UnkTriggerWeakRecord_ovb0067& other) asm("fn_7100a64a58");
};

// A record of an actor inside the trigger: it drops its reference when destroyed.
struct UnkTriggerRecord_la5e8a4 : UnkTriggerWeakRecord_ovb0067 {
    ~UnkTriggerRecord_la5e8a4() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }

    UnkTriggerActor_la5e8a4* Actor() const {
        return reinterpret_cast<UnkTriggerActor_la5e8a4*>(handle ? handle->target : nullptr);
    }
    // The three words after the reference: the direction the actor was met in.
    Vector3& Direction() { return reinterpret_cast<Vector3&>(field_0x8); }
};

// An actor found inside the trigger now.
struct UnkTriggerFound_la5e8a4 {
    UnkTriggerActor_la5e8a4* actor;
    Vector3 direction;  // 0x8
};
static_assert(sizeof(UnkTriggerFound_la5e8a4) == 0x18, "layout");

// An inline array: its count and its storage (4-byte aligned).
template <class T>
struct UnkTriggerArray_la5e8a4 {
    u32 count;
    u8 storage[16 * sizeof(T)];  // 0x4

    T* begin() { return reinterpret_cast<T*>(&storage); }
    T* end() { return begin() + count; }

    void Resize(u32 n) {
        if (n < count) {
            for (u64 i = n; i < count; ++i)
                begin()[i].~T();
        } else {
            for (u64 i = count; i < n; ++i)
                new (&begin()[i]) T();
        }
        count = n;
    }

    // Removes `pos`, moving the last element into its place; returns where the next one is.
    T* Erase(T* pos) {
        T* last = end() - 1;
        if (last != pos)
            *pos = *last;
        Resize(count - 1);
        return pos;
    }
};

struct UnkTriggerFoundList_la5e8a4 : UnkTriggerArray_la5e8a4<UnkTriggerFound_la5e8a4> {
    UnkTriggerFoundList_la5e8a4() { count = 0; }

    // Where `actor` is, or end().
    UnkTriggerFound_la5e8a4* Find(const UnkTriggerActor_la5e8a4* actor) {
        for (UnkTriggerFound_la5e8a4* it = begin(); it != end(); ++it)
            if (it->actor == actor)
                return it;
        return end();
    }
};
static_assert(sizeof(UnkTriggerFoundList_la5e8a4) == 0x184, "layout");

struct UnkTriggerUpdate_la5e8a4;

struct UnkTriggerUpdateVtbl_la5e8a4 {
    void* pad_0x0[0x190 / 8];
    void (*vf_0x190)(UnkTriggerUpdate_la5e8a4* self, UnkTriggerFoundList_la5e8a4* found);
    void (*vf_0x198)(UnkTriggerUpdate_la5e8a4* self, UnkTriggerActor_la5e8a4* actor);
};

struct UnkTriggerUpdate_la5e8a4 {
    UnkTriggerUpdateVtbl_la5e8a4* vtable;
    u8 pad_0x8[0x60 - 0x8];
    UnkTriggerArray_la5e8a4<UnkTriggerRecord_la5e8a4> records;  // 0x60
};
static_assert(__builtin_offsetof(UnkTriggerUpdate_la5e8a4, records) == 0x60, "layout");

void fn_7100a5e8a4(UnkTriggerUpdate_ovb0067* trigger) {
    UnkTriggerUpdate_la5e8a4* self = reinterpret_cast<UnkTriggerUpdate_la5e8a4*>(trigger);
    UnkTriggerFoundList_la5e8a4 found;
    self->vtable->vf_0x190(self, &found);

    UnkTriggerRecord_la5e8a4* record = self->records.begin();
    while (record != self->records.end()) {
        UnkTriggerActor_la5e8a4* actor = record->Actor();
        if (!actor) {
            record = self->records.Erase(record);
            continue;
        }
        UnkTriggerFound_la5e8a4* inside = found.Find(actor);
        if (inside != found.end()) {
            record->Direction() = inside->direction;
            found.Erase(inside);
            self->vtable->vf_0x198(self, actor);
            ++record;
        } else {
            fn_7100a5fdcc(reinterpret_cast<UnkTrigger_b50a5*>(self), reinterpret_cast<UnkTriggerEntry_b50a5**>(&record));
        }
    }

    for (UnkTriggerFound_la5e8a4* it = found.begin(); it != found.end(); ++it)
        fn_7100a603e4(reinterpret_cast<UnkTriggerComponent_la603e4*>(self), reinterpret_cast<UnkTriggerArg_la603e4*>(it));
}
