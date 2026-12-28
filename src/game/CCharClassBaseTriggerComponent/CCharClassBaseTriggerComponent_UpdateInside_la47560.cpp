// CCharClassBaseTriggerComponent's unit (tools/tu_map.py unit 1562): brings the entries of the entities inside the
// trigger up to date with the ones found there now: the ones still inside are updated, the new ones enter and the
// ones gone leave.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/CCharClassBaseTriggerComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

#include <new>

using base::math::Vector3;

struct UnkTriggerActor_la47560;
struct UnkTriggerComponent_la4734c;
struct UnkTriggerArg_la4734c;
struct UnkBaseTrigger_la46b64;
struct UnkTriggerEntry_la46b64;

void fn_7100a4734c(UnkTriggerComponent_la4734c* self, UnkTriggerArg_la4734c* arg);

// A weak reference and three words after it (the same record as CTriggerComponent's, in
// src/game/CTriggerComponent/CTriggerComponent_WeakRecord_ovb0067.cpp).
struct UnkBaseTriggerWeakRecord {
    WeakHandle* handle;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;

    // The copy-assignment, out of line (fn_7100a495e4): the handle of the other's target is taken
    // (created on first use) unless both are the same record.
    UnkBaseTriggerWeakRecord& operator=(const UnkBaseTriggerWeakRecord& other) asm("fn_7100a495e4");
};

// An entry for an entity inside the trigger: a counted reference to its weak handle and where it touches.
struct UnkTriggerRecord_la47560 : UnkBaseTriggerWeakRecord {
    UnkTriggerRecord_la47560() = default;
    UnkTriggerRecord_la47560(const UnkTriggerRecord_la47560& other) {
        handle = nullptr;
        AssignRef(&handle, other.handle);
        new (&Point()) Vector3(other.Point());
    }
    UnkTriggerRecord_la47560& operator=(const UnkTriggerRecord_la47560& other) = default;
    ~UnkTriggerRecord_la47560() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }

    UnkTriggerActor_la47560* Actor() const {
        return reinterpret_cast<UnkTriggerActor_la47560*>(handle ? handle->target : nullptr);
    }
    // The three words after the reference: where the entity touches the trigger.
    Vector3& Point() { return reinterpret_cast<Vector3&>(field_0x8); }
    const Vector3& Point() const { return reinterpret_cast<const Vector3&>(field_0x8); }
};

// An entity found inside the trigger now.
struct UnkTriggerFound_la47560 {
    UnkTriggerActor_la47560* actor;
    Vector3 point;  // 0x8
};
static_assert(sizeof(UnkTriggerFound_la47560) == 0x18, "layout");

// An inline array: its count and its storage (4-byte aligned).
template <class T>
struct UnkTriggerArray_la47560 {
    u32 count;
    u8 storage[32 * sizeof(T)];  // 0x4

    T* begin() { return reinterpret_cast<T*>(&storage); }
    T* end() { return begin() + count; }

    void Add(const T& item) {
        new (&begin()[count]) T(item);
        ++count;
    }

    void Resize(u32 n) {
        if (n < count) {
            T* it = begin() + n;
            for (u64 i = n; i < count; ++i, ++it)
                it->~T();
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

struct UnkTriggerFoundList_la47560 : UnkTriggerArray_la47560<UnkTriggerFound_la47560> {
    UnkTriggerFoundList_la47560() { count = 0; }

    // Where `actor` is, or end().
    UnkTriggerFound_la47560* Find(const UnkTriggerActor_la47560* actor) {
        for (UnkTriggerFound_la47560* it = begin(); it != end(); ++it)
            if (it->actor == actor)
                return it;
        return end();
    }
};
static_assert(sizeof(UnkTriggerFoundList_la47560) == 0x304, "layout");

struct UnkTriggerRecordList_la47560 : UnkTriggerArray_la47560<UnkTriggerRecord_la47560> {
    UnkTriggerRecordList_la47560() { count = 0; }
    ~UnkTriggerRecordList_la47560() {
        for (u64 i = 0; i < count; ++i)
            begin()[i].~UnkTriggerRecord_la47560();
    }

    // The entry of the entity `other` refers to, or end().
    UnkTriggerRecord_la47560* Find(const UnkTriggerRecord_la47560& other) {
        for (UnkTriggerRecord_la47560* it = begin(); it != end(); ++it)
            if (it->Actor() == other.Actor())
                return it;
        return end();
    }
};

struct UnkTriggerUpdate_la47560;

struct UnkTriggerUpdateVtbl_la47560 {
    void* pad_0x0[0x198 / 8];
    void (*vf_0x198)(UnkTriggerUpdate_la47560* self, UnkTriggerActor_la47560* actor);
    void* pad_0x1a0[(0x1d8 - 0x1a0) / 8];
    void (*vf_0x1d8)(UnkTriggerUpdate_la47560* self, UnkTriggerFoundList_la47560* found);
};
static_assert(__builtin_offsetof(UnkTriggerUpdateVtbl_la47560, vf_0x1d8) == 0x1d8, "layout");

struct UnkTriggerUpdate_la47560 {
    UnkTriggerUpdateVtbl_la47560* vtable;
    u8 pad_0x8[0xa8 - 0x8];
    UnkTriggerRecordList_la47560 records;  // 0xa8
};
static_assert(__builtin_offsetof(UnkTriggerUpdate_la47560, records) == 0xa8, "layout");

void fn_7100a47560(UnkTriggerUpdate_la47560* self) {
    UnkTriggerFoundList_la47560 found;
    self->vtable->vf_0x1d8(self, &found);

    UnkTriggerRecordList_la47560 gone;
    UnkTriggerRecord_la47560* record = self->records.begin();
    while (record != self->records.end()) {
        UnkTriggerActor_la47560* actor = record->Actor();
        if (!actor) {
            record = self->records.Erase(record);
            continue;
        }
        UnkTriggerFound_la47560* inside = found.Find(actor);
        if (inside != found.end()) {
            record->Point() = inside->point;
            found.Erase(inside);
            self->vtable->vf_0x198(self, actor);
        } else {
            gone.Add(*record);
        }
        ++record;
    }

    for (UnkTriggerFound_la47560* it = found.begin(); it != found.end(); ++it)
        fn_7100a4734c(reinterpret_cast<UnkTriggerComponent_la4734c*>(self),
                      reinterpret_cast<UnkTriggerArg_la4734c*>(it));

    for (UnkTriggerRecord_la47560* it = gone.begin(); it != gone.end(); ++it) {
        UnkTriggerRecord_la47560* left = self->records.Find(*it);
        fn_7100a47170(reinterpret_cast<UnkBaseTrigger_la46b64*>(self),
                      reinterpret_cast<UnkTriggerEntry_la46b64**>(&left));
    }
}
