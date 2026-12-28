// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/UnkTU1325.h"
#include "base/UnkPooledStrId.h"

using base::global::CStrId;

struct Unk4_710086f870 {
    u32 field_0x0;                       // 0x0
    Unk4_710086f870* field_0x8;  // 0x8
};

// The list of plain values of a timed entry (its vtable is g_unk_7101a46040 + 2).
struct Unk3_710086f870 {
    void** field_0x0;                     // 0x0
    u32 field_0x8;                        // 0x8
    Unk4_710086f870* field_0x10;  // 0x10
    Unk4_710086f870* field_0x18;  // 0x18
    base::IAllocator* field_0x20;         // 0x20
    u32 field_0x28;                       // 0x28

    Unk3_710086f870()
        : field_0x0(g_unk_7101a46040 + 2), field_0x8(0), field_0x10(nullptr), field_0x18(nullptr),
          field_0x20(GetDefaultAllocator()), field_0x28(0x13) {}
    ~Unk3_710086f870() {
        field_0x0 = g_unk_7101a46040 + 2;
        Clear();
    }
    // Frees the nodes and leaves the list empty.
    void Clear() {
        for (Unk4_710086f870* n = field_0x10; n;) {
            Unk4_710086f870* next = n->field_0x8;
            field_0x20->Free(n);
            n = next;
        }
        field_0x8 = 0;
        field_0x10 = nullptr;
        field_0x18 = nullptr;
    }
};

struct Unk0_710086f870 {
    CStrId field_0x0;                    // 0x0
    f32 field_0x8;                       // 0x8
    Unk3_710086f870 field_0x10;  // 0x10
    u16 field_0x40;                      // 0x40

    explicit Unk0_710086f870(const CStrId& key) : field_0x0(key), field_0x40(0) {}
};

struct Unk2_710086f870 : Unk0_710086f870 {
    Unk2_710086f870* field_0x48;  // 0x48
};

struct UnkTimedList_710086f870 {
    void** field_0x0;                     // 0x0
    u32 field_0x8;                        // 0x8
    Unk2_710086f870* field_0x10;  // 0x10
    Unk2_710086f870* field_0x18;  // 0x18
    base::IAllocator* field_0x20;         // 0x20
    u32 field_0x28;                       // 0x28
};

// Resets the entry of this id (timer -1, no values, flags off), adding it when the list has none.
void fn_710086f870(void* block, void* arg) {
    UnkTimedList_710086f870* list = static_cast<UnkTimedList_710086f870*>(block);
    CStrId* key = static_cast<CStrId*>(arg);
    for (Unk2_710086f870* n = list->field_0x10; n; n = n->field_0x48) {
        if (n->field_0x0 == *key) {
            n->field_0x8 = -1.0f;
            n->field_0x10.Clear();
            n->field_0x40 = 0;
            return;
        }
    }
    Unk0_710086f870 entry(*key);
    entry.field_0x8 = -1.0f;
    fn_710086f9e0(static_cast<UnkTimedList_b0169*>(block), reinterpret_cast<UnkTimedEntry_b0169*>(&entry));
}
