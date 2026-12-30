#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkInputValueList_l872690.h"
#include "types.h"

// Frees the nodes and leaves the list empty.
static inline void Clear(UnkInputValueList_l872690* self) {
    for (UnkInputValueList_l872690::Node* n = self->head; n;) {
        UnkInputValueList_l872690::Node* next = n->next;
        self->allocator->Free(n);
        n = next;
    }
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
}

struct UnkKeyedList_710086f9e0 {
    base::global::CStrId key;  // 0x0
    f32 field_0x8;
    UnkInputValueList_l872690 field_0x10;
    bool field_0x40;
    bool field_0x41;

    explicit UnkKeyedList_710086f9e0(const base::global::CStrId& k) : key(k), field_0x40(false), field_0x41(false) {}

    // Back to -1, no values and no flags; the key stays.
    void Reset() {
        field_0x8 = -1.0f;
        Clear(&field_0x10);
        field_0x40 = false;
        field_0x41 = false;
    }
};
