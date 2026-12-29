#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

struct UnkEmmyActor_b55;
struct WeakHandle;

struct UnkEmmyEntry_b55 : base::RefCounted {
    u8 pad_0xc[4];
    UnkEmmyActor_b55* actor;  // 0x10
};

struct __attribute__((packed, aligned(4))) UnkEmmyEntryPtr_b55 {
    base::CountedRef h;
};

template <u32 N>
struct UnkEmmyEntryList_b55 {
    u32 count;
    alignas(4) u8 storage[N * sizeof(UnkEmmyEntryPtr_b55)];

    UnkEmmyEntryPtr_b55* items() { return reinterpret_cast<UnkEmmyEntryPtr_b55*>(storage); }
    const UnkEmmyEntryPtr_b55* items() const { return reinterpret_cast<const UnkEmmyEntryPtr_b55*>(storage); }

    UnkEmmyEntryList_b55(const UnkEmmyEntryList_b55& other) {
        for (u64 i = 0; i < other.count; ++i) {
            items()[i].h.ptr = nullptr;
            items()[i].h.Set(other.items()[i].h.ptr);
        }
        count = other.count;
    }
    UnkEmmyEntryPtr_b55* end() {
        return reinterpret_cast<UnkEmmyEntryPtr_b55*>(reinterpret_cast<u64>(items()) +
                                                       u64(count) * sizeof(UnkEmmyEntryPtr_b55));
    }
    ~UnkEmmyEntryList_b55() {
        for (u64 i = 0; i < count; ++i) {
            base::RefCounted* p = items()[i].h.ptr;
            if (p && --p->ref_count == 0)
                p->Delete();
        }
    }
};

using UnkEmmyList_b55 = UnkEmmyEntryList_b55<2>;

struct UnkEmmyRegistry_b55 {
    void* vtable;
    UnkEmmyList_b55 field_0x8;
    base::snd::SoundHandle field_0x20;
    base::snd::SoundHandle field_0x30;
    s32 field_0x40;
    u8 field_0x44;
    bool field_0x45;
    bool field_0x46;
    bool field_0x47;
    WeakHandle* field_0x48;
    WeakHandle* field_0x50;
    WeakHandle* field_0x58;
    bool field_0x60;
    u32 field_0x64;
    u8 field_0x68[0xb0];
    WeakHandle* field_0x118;
    f32 field_0x120;
    bool field_0x124;
    WeakHandle* field_0x128;
    WeakHandle* field_0x130;
    f32 field_0x138;
};
static_assert(__builtin_offsetof(UnkEmmyRegistry_b55, field_0x138) == 0x138, "layout");
static_assert(sizeof(UnkEmmyRegistry_b55) == 0x140, "layout");
