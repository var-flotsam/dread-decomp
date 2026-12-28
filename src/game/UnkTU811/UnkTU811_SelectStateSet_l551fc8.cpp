// Unit 811 (CEmmyAIComponent hint): makes the database's state set with the given name the current one and tells
// the listener; nothing happens when there is none or it is already current.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkStateSet_l551fc8 {
    u8 pad_0x0[0xd0];
};

// A dictionary of state sets by name.
struct UnkStateSets_l551fc8 : base::global::CRntSmallDictionary<CStrId, UnkStateSet_l551fc8> {
    bool Has(const CStrId& name) { return Find(name) != End(); }
    UnkStateSet_l551fc8& At(const CStrId& name) {
        u64 i = 0;
        while (i < count && !(keys[i] == name))
            ++i;
        return values[i];
    }
};

struct UnkStateDatabase_l551fc8 {
    u8 pad_0x0[0x16a8];
    UnkStateSets_l551fc8 sets;
};

struct UnkPendingState_l551fc8 {
    u8 pad_0x0[0x20];
    UnkPendingState_l551fc8* next;
};

struct UnkStateMachine_l551fc8 {
    base::global::CRntVector<base::global::CRntVector<void*>> stacks;
    u8 pad_0x28[0x38 - 0x28];
    UnkStateSet_l551fc8* current;  // 0x38
    u32 field_0x40;
    u8 pad_0x44[0x58 - 0x44];
    base::UnkLinkedList<UnkPendingState_l551fc8> pending;  // 0x58
    u8 pad_0x80[0x90 - 0x80];
    void* listener;  // 0x90
    void (*on_change)(void* listener, UnkStateSet_l551fc8* from, UnkStateSet_l551fc8* to);

    void Reset() {
        current = nullptr;
        for (u32 i = 0; i < stacks.count; ++i)
            stacks.data[i].Free();
        stacks.count = 0;
        field_0x40 = 0;
        pending.Clear();
    }
};
static_assert(__builtin_offsetof(UnkStateMachine_l551fc8, listener) == 0x90, "layout");

struct UnkEmmyStates_l551fc8 {
    u8 pad_0x0[0x146d0];
    UnkStateMachine_l551fc8 machine;  // 0x146d0
    u8 pad_0x14770[0x296c0 - 0x14770];
    UnkStateDatabase_l551fc8* database;  // 0x296c0

    void ChangeStateSet(UnkStateSet_l551fc8* from, UnkStateSet_l551fc8* to) {
        machine.Reset();
        machine.current = to;
        if (machine.on_change)
            machine.on_change(machine.listener, from, to);
    }
};
static_assert(__builtin_offsetof(UnkEmmyStates_l551fc8, database) == 0x296c0, "layout");

void fn_7100551fc8(UnkEmmyStates_l551fc8* self, const CStrId& name) {
    UnkStateSet_l551fc8* from = self->machine.current;
    UnkStateDatabase_l551fc8* database = self->database;
    if (!database)
        return;
    if (!database->sets.Has(name))
        return;
    UnkStateSet_l551fc8* to = &database->sets.At(name);
    if (to != from)
        self->ChangeStateSet(from, to);
}
