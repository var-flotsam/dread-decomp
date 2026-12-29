// Resets a three-state value holder (state at +0x38): state 1 holds an id/value element at
// +0x18, which is destroyed (its base vtable is restored, then its string id released);
// state 2 holds nothing to destroy. Both go back to state 0; any other state is left alone.
// Six copies, one per element type.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkIdValueBase_0x18 {
    char* vtable;
    StringPoolEntry* id;  // CStrId; released in two steps (decrement, then test)

    __attribute__((always_inline)) ~UnkIdValueBase_0x18() {
        vtable = g_unk_7101cab1f8 + 0x10;
        if (StringPool* pool = g_string_pool) {
            if (id && id != &pool->empty) {
                --id->ref_count;
                if (id->ref_count == 0) {
                    StringPool_Release(pool, id);
                    pool = g_string_pool;
                }
            }
            id = &pool->empty;
        }
    }
};

// The value's storage ends where the state begins (+0x38 or +0x40).
template <u32 StateOffset>
struct UnkValueHolder {
    u8 unk_0x0[0x18];
    UnkIdValueBase_0x18 value;
    u8 unk_0x28[StateOffset - 0x28];
    s32 state;
};

template <u32 StateOffset>
static inline void Reset(UnkValueHolder<StateOffset>* self) {
    if (self->state == 1) {
        self->value.~UnkIdValueBase_0x18();
    } else if (self->state != 2) {
        return;
    }
    self->state = 0;
}

void fn_7100f49614(UnkValueHolder<0x38>* self) { Reset(self); }
void fn_7100f49b10(UnkValueHolder<0x38>* self) { Reset(self); }
void fn_7100f53aa0(UnkValueHolder<0x40>* self) { Reset(self); }
void fn_7100f53f18(UnkValueHolder<0x40>* self) { Reset(self); }
void fn_7100f81b88(UnkValueHolder<0x38>* self) { Reset(self); }
void fn_7100f82000(UnkValueHolder<0x38>* self) { Reset(self); }
