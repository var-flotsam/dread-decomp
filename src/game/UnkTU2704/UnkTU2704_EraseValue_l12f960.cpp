// CSpawnPointComponent's unit (2704): reflection's erase for the component's voActorBlueprint
// (CRntVector<CSpawnerActorBlueprint>): destroys the element at the index and moves the later ones
// down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CSpawnerActorBlueprint.h"
#include "types.h"

using base::reflection::UnkReflValue;

// A reflected value that is destroyed with its owner.
struct UnkOwnedValue_l12f960 {
    UnkReflValue value;
    ~UnkOwnedValue_l12f960() { fn_71000a1c60(&value); }
};

// CSpawnerActorBlueprint with its value as a member that destroys itself: the element's own destructor
// only releases what the value holds.
struct UnkBlueprint_l12f960 {
    UnkOwnedValue_l12f960 held;

    UnkBlueprint_l12f960(UnkBlueprint_l12f960&& other) { fn_71000a179c(&held.value, &other.held.value); }
    ~UnkBlueprint_l12f960() {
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
static_assert(sizeof(UnkBlueprint_l12f960) == sizeof(CSpawnerActorBlueprint), "element size");

using UnkBlueprints_l12f960 = base::global::CRntVector<UnkBlueprint_l12f960>;

// Destroys the element at `index` and moves the later ones down by one.
static inline void EraseAt_l12f960(UnkBlueprints_l12f960* self, u32 index) {
    if (index < self->count) {
        self->data[index].~UnkBlueprint_l12f960();
        for (u64 i = index; i < self->count - 1; ++i) {
            UnkBlueprint_l12f960* at = &self->data[i];
            new (at) UnkBlueprint_l12f960(static_cast<UnkBlueprint_l12f960&&>(at[1]));
            (&self->data[i])[1].~UnkBlueprint_l12f960();
        }
        self->count = self->count - 1;
    }
}

void fn_710112f960(base::global::CRntVector<CSpawnerActorBlueprint>* self, const u32* index) {
    EraseAt_l12f960(reinterpret_cast<UnkBlueprints_l12f960*>(self), *index);
}
