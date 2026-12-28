#pragma once

// A list of 2D points keyed by a string id, with listeners told when the last point moves (unit 45, hint
// nn::time: fn_710006c434 empties it, fn_710006c76c removes one point).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkCloneHelpers.h"
#include "base/UnkVtableList.h"
#include "base/global/CStrId.h"
#include "game/UnkVec2.h"
#include "types.h"

struct UnkKeyedPointNode {
    base::global::CStrId key;
    UnkVec2 point;  // 0x8
    f32 field_0x10;
    UnkKeyedPointNode* next;  // 0x18
};

struct UnkKeyedPointList : base::UnkVtableList<UnkKeyedPointNode> {
    base::DeferredSet<base::DeferredCallback<const void*>> listeners;  // 0x30

    UnkKeyedPointNode* Find(const base::global::CStrId& key) {
        for (UnkKeyedPointNode* n = head; n; n = n->next) {
            if (n->key == key)
                return n;
        }
        return nullptr;
    }
};

// The point used when the list is empty.
__attribute__((visibility("hidden"))) extern const UnkVec2 g_unk_710164768c;

struct UnkClone_fn_710006ca34;
extern template void base::refl_DeferredInvokePtr<UnkClone_fn_710006ca34>(
    base::DeferredSet<base::DeferredCallback<const void*>>*, const void*);

// Empties the list; the listeners hear of it when the last point was not at the origin.
void fn_710006c434(UnkKeyedPointList* self);
