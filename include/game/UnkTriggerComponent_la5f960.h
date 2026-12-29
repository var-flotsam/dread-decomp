#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "base/global/CStrId.h"
#include "game/UnkTriggerWeakRecord.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

#include <new>

struct UnkTriggerActor_la5f960;

// What an actor has at +0x1e8, as fn_7100a5f960 and fn_7100a5fdcc read it.
struct UnkTriggerBytes_7100a5f960 {
    u8 pad_0x0[0x238];
    bool field_0x238;
    u8 pad_0x239[5];
    u8 field_0x23e;
};

struct UnkTriggerNode_7100a5f960 {
    UnkTriggerActor_la5f960* actor;
    UnkTriggerNode_7100a5f960* next;
};

struct UnkTriggerActor_la5f960 {
    u8 pad_0x0[0x1e8];
    UnkTriggerBytes_7100a5f960* field_0x1e8;
    u8 pad_0x1f0[0x130];
    base::UnkLinkedList<UnkTriggerNode_7100a5f960> triggers;  // 0x320
};
static_assert(__builtin_offsetof(UnkTriggerActor_la5f960, triggers) == 0x320, "layout");

struct UnkTriggerWords_7100a5f960 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
};

// A counted reference to an actor and three words: it drops its reference when destroyed.
struct UnkTriggerRef_7100a5f960 : UnkTriggerWeakRecord {
    ~UnkTriggerRef_7100a5f960() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }

    UnkTriggerActor_la5f960* Actor() const {
        return reinterpret_cast<UnkTriggerActor_la5f960*>(handle ? handle->target : nullptr);
    }
    const UnkTriggerWords_7100a5f960* Words() const {
        return reinterpret_cast<const UnkTriggerWords_7100a5f960*>(&field_0x8);
    }
};

// Raw room for one of them, in words: they are only 4-byte aligned.
struct UnkTriggerRefSlot_7100a5f960 {
    u32 words[sizeof(UnkTriggerRef_7100a5f960) / sizeof(u32)];
};

// The inline array of them: its count and its storage.
struct UnkTriggerRefArray_7100a5f960 {
    u32 count;
    UnkTriggerRefSlot_7100a5f960 slots[16];  // 0x4

    UnkTriggerRef_7100a5f960* begin() { return reinterpret_cast<UnkTriggerRef_7100a5f960*>(slots[0].words); }
    UnkTriggerRef_7100a5f960* end() { return begin() + count; }
    UnkTriggerRef_7100a5f960& operator[](u64 i) { return reinterpret_cast<UnkTriggerRef_7100a5f960&>(slots[i]); }

    void Resize(u32 n) {
        if (n < count) {
            for (u64 i = n; i < count; ++i)
                (*this)[i].~UnkTriggerRef_7100a5f960();
        } else {
            for (u64 i = count; i < n; ++i)
                new (&(*this)[i]) UnkTriggerRef_7100a5f960();
        }
        count = n;
    }

    // Removes `pos`, moving the last one into its place; returns where the next one is.
    UnkTriggerRef_7100a5f960* Erase(UnkTriggerRef_7100a5f960* pos) {
        UnkTriggerRef_7100a5f960* last = end() - 1;
        if (last != pos)
            *pos = *last;
        Resize(count - 1);
        return pos;
    }
};
static_assert(sizeof(UnkTriggerRefArray_7100a5f960) == 0x184, "layout");

struct UnkTriggerComponent_la5f960;

struct UnkTriggerComponentVtable_7100a5f960 {
    void* pad_0x0[0x188 / 8];
    void (*vf_0x188)(UnkTriggerComponent_la5f960* self, UnkTriggerActor_la5f960* actor,
                     const UnkTriggerWords_7100a5f960* words);
    void* pad_0x190[2];
    void (*vf_0x1a0)(UnkTriggerComponent_la5f960* self, UnkTriggerActor_la5f960* actor,
                     const UnkTriggerWords_7100a5f960* words);
};

struct UnkTriggerComponent_la5f960 {
    UnkTriggerComponentVtable_7100a5f960* vtable;
    u8 pad_0x8[0x28];
    UnkTriggerActor_la5f960* owner;  // 0x30
    u8 pad_0x38[0x28];
    UnkTriggerRefArray_7100a5f960 refs;  // 0x60
    u8 pad_0x1e4[4];
    base::global::CStrId field_0x1e8;  // 0x1e8

    void vf_0x188(UnkTriggerActor_la5f960* actor, const UnkTriggerWords_7100a5f960* words) {
        vtable->vf_0x188(this, actor, words);
    }
    void vf_0x1a0(UnkTriggerActor_la5f960* actor, const UnkTriggerWords_7100a5f960* words) {
        vtable->vf_0x1a0(this, actor, words);
    }
};
static_assert(__builtin_offsetof(UnkTriggerComponent_la5f960, field_0x1e8) == 0x1e8, "layout");
