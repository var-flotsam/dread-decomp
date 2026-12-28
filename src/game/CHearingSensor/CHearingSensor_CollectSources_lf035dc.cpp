// CHearingSensor unit (unit 2580 of tools/tu_map.py): refills the sensor's holders (+0x20) with the
// sound sources of a list that the sensor's position (+0x8) lies within the radius of.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/CHearingSensor.h"
#include "game/UnkHearingEvent_b49.h"
#include "types.h"

extern char g_unk_7101caa330[];  // the holder's base vtable

// A counted sound source: its position and radius at +0x10.
struct UnkHearingSource {
    virtual ~UnkHearingSource();
    u8 pad_0x8[0x8];
    base::math::CVector3D position;  // 0x10
    f32 radius;  // 0x1c
    u8 pad_0x20[0x10];
    s32 ref_count;  // 0x30
};
static_assert(__builtin_offsetof(UnkHearingSource, ref_count) == 0x30, "UnkHearingSource layout");

static inline void Release(UnkHearingSource* p) {
    if (p && --p->ref_count == 0)
        delete p;
}

// A counted reference held while a holder is built from it.
struct UnkHearingRef {
    UnkHearingSource* p;

    explicit UnkHearingRef(UnkHearingSource* const& slot) {
        p = nullptr;
        UnkHearingSource* source = slot;
        if (source) {
            ++source->ref_count;
            p = source;
        }
    }
    ~UnkHearingRef() { Release(p); }
};

// A holder's counted reference.
struct UnkHearingSlot {
    UnkHearingSource* p;

    void Assign(UnkHearingSource* source) {
        if (source) {
            ++source->ref_count;
            if (UnkHearingSource* old = p) {
                if (--old->ref_count == 0)
                    delete old;
            }
            p = source;
        }
    }
};

// Signature as src/lifted/lifted_0f0.cpp defines it: builds a holder from a reference.
void fn_7100f04300(char* p0, char* p1);

// The holder (0x18 bytes): a word and a counted source.
struct UnkHearingEntry {
    char* vtable;
    u32 value;
    UnkHearingSlot shared;

    explicit UnkHearingEntry(const UnkHearingRef& source) {
        fn_7100f04300(reinterpret_cast<char*>(this),
                      reinterpret_cast<char*>(const_cast<UnkHearingRef*>(&source)));
    }
    UnkHearingEntry(const UnkHearingEntry& other) {
        vtable = g_unk_7101caa330 + 0x10;
        value = other.value;
        vtable = g_unk_7101caa308 + 0x10;
        shared.p = nullptr;
        shared.Assign(other.shared.p);
    }
    ~UnkHearingEntry() {
        vtable = g_unk_7101caa308 + 0x10;
        Release(shared.p);
    }
    // The virtual destructor (slot 0).
    void Destroy() { reinterpret_cast<void (*)(UnkHearingEntry*)>(*reinterpret_cast<void**>(vtable))(this); }
};
static_assert(sizeof(UnkHearingEntry) == 0x18, "UnkHearingEntry layout");

// Signature as src/game/CHearingSensor/CHearingSensor_Reserve_ovb0129.cpp defines it.
struct UnkHearingHolder_b0129;
void fn_7100f038f8(base::global::CRntVector<UnkHearingHolder_b0129>* self, u32 n);

static inline void Append(base::global::CRntVector<UnkHearingEntry>& list, const UnkHearingEntry& value) {
    u32 n = list.count;
    u32 new_capacity = list.capacity;
    if (new_capacity <= n && list.step != 0)
        new_capacity = list.GrownCapacity(n);
    // A capacity that doesn't grow past the count (no step) hangs, as in the original.
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    fn_7100f038f8(reinterpret_cast<base::global::CRntVector<UnkHearingHolder_b0129>*>(&list), new_capacity);
    new (&list.data[list.count]) UnkHearingEntry(value);
    ++list.count;
}

struct UnkHearingListener_b49 {
    u8 pad_0x0[0x8];
    base::math::CVector3D position;  // 0x8
    u8 pad_0x14[0xc];
    base::global::CRntVector<UnkHearingEntry> entries;  // 0x20
};
static_assert(__builtin_offsetof(UnkHearingListener_b49, entries) == 0x20, "UnkHearingListener_b49 layout");

void fn_7100f035dc(UnkHearingListener_b49* self, UnkHearingEvent_b49* sources) {
    base::global::CRntVector<UnkHearingEntry>& entries = self->entries;
    for (u64 i = 0; i < entries.count; ++i)
        entries.data[i].Destroy();
    entries.count = 0;

    for (UnkHearingSource **it = sources->data, **end = sources->data + sources->count; it != end; ++it) {
        const UnkHearingSource* source = *it;
        const f32 radius = source->radius;
        f32 dx = source->position.x - self->position.x;
        f32 dy = source->position.y - self->position.y;
        f32 dz = source->position.z - self->position.z;
        if (dx * dx + dy * dy + dz * dz < radius * radius)
            Append(entries, UnkHearingEntry(UnkHearingRef(*it)));
    }
}
