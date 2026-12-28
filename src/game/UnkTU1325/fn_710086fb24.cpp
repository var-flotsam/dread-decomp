// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/UnkTU1325.h"
#include "base/UnkPooledStrId.h"

using base::global::CStrId;

struct Unk3_710086fb24 {
    u32 field_0x0;                       // 0x0
    Unk3_710086fb24* field_0x8;  // 0x8, the next node
};

// The singly linked list with a vtable, a count and its allocator.
template <class T>
struct UnkList_710086fb24 {
    void** field_0x0;              // 0x0, the vtable
    u32 field_0x8;                 // 0x8, the number of nodes
    T* field_0x10;                 // 0x10, the first node
    T* field_0x18;                 // 0x18, the last node
    base::IAllocator* field_0x20;  // 0x20
    u32 field_0x28;                // 0x28, the allocation flags
};

// Frees the nodes of a value list and leaves it empty.
static inline void FreeValues(UnkList_710086fb24<Unk3_710086fb24>& list) {
    for (Unk3_710086fb24* n = list.field_0x10; n;) {
        Unk3_710086fb24* next = n->field_0x8;
        list.field_0x20->Free(n);
        n = next;
    }
    list.field_0x8 = 0;
    list.field_0x10 = nullptr;
    list.field_0x18 = nullptr;
}

struct Unk1_710086fb24 {
    CStrId field_0x0;                                        // 0x0
    f32 field_0x8;                                           // 0x8, the timer
    UnkList_710086fb24<Unk3_710086fb24> field_0x10;  // 0x10
    u16 field_0x40;                                          // 0x40
    u8 pad_0x42[6];

    explicit Unk1_710086fb24(const CStrId& key) : field_0x0(key) {
        field_0x10.field_0x0 = g_unk_7101a46040 + 2;
        field_0x10.field_0x8 = 0;
        field_0x10.field_0x10 = field_0x10.field_0x18 = nullptr;
        field_0x10.field_0x20 = GetDefaultAllocator();
        field_0x10.field_0x28 = 0x13;
        field_0x40 = 0;
    }
    ~Unk1_710086fb24() {
        field_0x10.field_0x0 = g_unk_7101a46040 + 2;
        FreeValues(field_0x10);
    }

    // Back to an entry with no timer and no values.
    void Reset() {
        field_0x8 = -1.0f;
        FreeValues(field_0x10);
        field_0x40 = 0;
    }
};

struct Unk2_710086fb24 : Unk1_710086fb24 {
    Unk2_710086fb24* field_0x48;  // 0x48, the next node
};
static_assert(sizeof(Unk2_710086fb24) == 0x50, "Unk2_710086fb24 layout");

// Restarts the entry named `key` with the given time, adding it when the list has none.
void fn_710086fb24(UnkList_710086fb24<Unk2_710086fb24>* self, const CStrId& key, f32 time) {
    for (Unk2_710086fb24* node = self->field_0x10; node; node = node->field_0x48) {
        if (node->field_0x0 == key) {
            node->Reset();
            node->field_0x8 = time;
            return;
        }
    }
    Unk1_710086fb24 entry(key);
    entry.field_0x8 = time;
    fn_710086f9e0(reinterpret_cast<UnkTimedList_b0169*>(self), reinterpret_cast<UnkTimedEntry_b0169*>(&entry));
}
