// SLogicPathNode's unit: the 0x50-byte entry (an array of 0x20-byte elements and a flag) at an index of an
// array of them, growing the array up to it with default entries when the index is past the end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkArrayFill.h"
#include "game_s2/UnkItem50.h"
#include "types.h"

struct UnkPathItem_l05f810 {
    void** vtable;
    u8 unk_0x8[0x18];
};

struct UnkPathEntry_l05f810;

struct UnkPathEntryVtbl_l05f810 {
    void* vf_0x0;
    void (*Destroy)(UnkPathEntry_l05f810* self);
};

// Moving an entry takes over its array; the words at 0x34 start at zero again.
struct UnkPathEntry_l05f810 {
    const UnkPathEntryVtbl_l05f810* vtable = reinterpret_cast<const UnkPathEntryVtbl_l05f810*>(&g_unk_7101cac938[2]);
    base::global::CRntVector<UnkPathItem_l05f810> items{0xf};
    bool field_0x30 = true;
    u32 field_0x34[6];

    UnkPathEntry_l05f810() : field_0x34() {}
    UnkPathEntry_l05f810(UnkPathEntry_l05f810&& other)
        : items(static_cast<base::global::CRntVector<UnkPathItem_l05f810>&&>(other.items)),
          field_0x30(other.field_0x30), field_0x34() {}
    ~UnkPathEntry_l05f810() { vtable->Destroy(this); }
};
static_assert(sizeof(UnkPathEntry_l05f810) == 0x50, "UnkPathEntry_l05f810 layout");

struct UnkIndexedEntry20;
struct UnkIndexedTable20;

UnkIndexedEntry20* fn_710105f810(UnkIndexedTable20* table, u32 index) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkPathEntry_l05f810>*>(table);
    if (self->grow_on_access && self->count <= index) {
        // First to the next multiple of the step, then to exactly index + 1 entries.
        u32 cap = self->capacity;
        if (cap <= index && self->step != 0) {
            u32 grown = self->GrownCapacity(index);
            if (cap < grown) {
                self->Reserve(grown);
                cap = grown;
            }
        }
        u32 n = index + 1;
        if (cap < n)
            self->Reserve(n);
        FillTo(self, n);
    }
    return reinterpret_cast<UnkIndexedEntry20*>(&self->data[index]);
}
