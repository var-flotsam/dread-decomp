// CSpawnPointComponent's unit (2704): assigns a reflected value to a slot of a value array, growing
// the array to hold the slot and releasing the payload the slot owned.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkHashStream.h"
#include "base/global/CRntVector.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkBoundObj;
struct UnkAssignedRecord_a1ba4;

// Makes a fresh element empty (kind 2, stored through data).
static inline void InitEmpty(UnkReflValue* value) {
    value->data = nullptr;
    value->type = nullptr;
    value->alloc_flags = 2;
    value->by_reference = 1;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710112fb38(base::global::CRntVector<UnkReflValue>* self, const u32* index,
                   const UnkAssignedRecord_a1ba4* value) {
    u32 i = *index;
    if (self->grow_on_access && self->count <= i) {
        u32 grown = self->capacity;
        if (grown <= i && self->step != 0)
            grown = (i / self->step + 1) * self->step;
        fn_7101130010(self, grown);
        u32 n = i + 1;
        fn_7101130010(self, n);
        for (u32 k = self->count; k < n; ++k)
            InitEmpty(&self->data[k]);
        self->count = n;
    }
    UnkReflValue* slot = &self->data[i];
    if (slot->type) {
        bool released = fn_7100deabe4(g_unk_7101d47310);
        void* payload;
        if (!slot->type)
            payload = nullptr;
        else if (slot->by_reference == 1 || slot->type->m_size > 8)
            payload = slot->data;
        else
            payload = slot;
        if (released) {
            fn_7100232124(static_cast<UnkBoundObj*>(payload));
        } else if (payload) {
            fn_710007c0e4(static_cast<base::global::CRntFile*>(payload));
            fn_7100083c00(payload);
        }
    }
    fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(slot), value);
}
