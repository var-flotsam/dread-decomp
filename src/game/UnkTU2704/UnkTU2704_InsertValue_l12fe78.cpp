// CSpawnPointComponent's unit (2704): reflection's insert for the component's voActorBlueprint
// (CRntVector<CSpawnerActorBlueprint>): copies a value in at the index, moving the later elements up
// one place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkHashStream.h"
#include "base/global/CRntVector.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::reflection::UnkReflValue;

// A reflected value that is destroyed with its owner.
struct UnkOwnedValue_l12fe78 {
    UnkReflValue value;
    ~UnkOwnedValue_l12fe78() { fn_71000a1c60(&value); }
};

// CSpawnerActorBlueprint with its value as a member that destroys itself: the element's own destructor
// only releases what the value holds.
struct UnkBlueprint_l12fe78 {
    UnkOwnedValue_l12fe78 held;

    UnkBlueprint_l12fe78(const UnkBlueprint_l12fe78& other) { fn_71000a179c(&held.value, &other.held.value); }
    ~UnkBlueprint_l12fe78() {
        UnkReflValue& value = held.value;
        if (value.type) {
            bool released = fn_7100deabe4(g_unk_7101d47310);
            void* payload = nullptr;
            if (value.type)
                payload = (value.by_reference == 1 || value.type->m_size > 8) ? value.data : &value;
            if (released) {
                fn_7100232124(static_cast<UnkBoundObj*>(payload));
            } else if (payload) {
                fn_710007c0e4(static_cast<base::global::CRntFile*>(payload));
                fn_7100083c00(payload);
            }
        }
    }
};
static_assert(sizeof(UnkBlueprint_l12fe78) == sizeof(UnkReflValue), "element size");

static inline UnkBlueprint_l12fe78* Elements(base::global::CRntVector<UnkReflValue>* self) {
    return reinterpret_cast<UnkBlueprint_l12fe78*>(self->data);
}

void fn_710112fe78(base::global::CRntVector<UnkReflValue>* self, const UnkBlueprint_l12fe78* value, u32 index) {
    u32 cap = self->capacity;
    u32 n = self->count;
    if (n == index) {
        u32 new_capacity = cap;
        if (cap <= n && self->step != 0)
            new_capacity = (index / self->step + 1) * self->step;
        // A capacity that does not grow past the index hangs, as in the original.
        if ((s32)new_capacity <= (s32)index)
            for (;;) {
            }
        fn_7101130010(self, new_capacity);
        index = self->count;
    } else {
        if (cap <= n && self->step != 0)
            cap = (n / self->step + 1) * self->step;
        fn_7101130010(self, cap);
        for (u32 i = self->count - 1; i >= index; --i) {
            UnkBlueprint_l12fe78* q = &Elements(self)[i];
            new (q + 1) UnkBlueprint_l12fe78(*q);
            Elements(self)[i].~UnkBlueprint_l12fe78();
            if (i == 0)
                break;
        }
    }
    new (&Elements(self)[index]) UnkBlueprint_l12fe78(*value);
    ++self->count;
}
