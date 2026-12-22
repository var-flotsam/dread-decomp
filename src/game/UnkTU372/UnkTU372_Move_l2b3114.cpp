// UnkTU372: moves a navigation-mesh item into raw storage: id, two vectors, the weak-reference
// entries and the event callback, re-bound to the new item. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU372.h"
#include "game/UnkTU39.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

// An entry of the item's list (0x18 bytes): a key, a weak reference to what it names and a value.
struct UnkNavMeshItemEntry {
    CStrId key;
    WeakHandle* handle;
    u32 value;

    UnkNavMeshItemEntry(const UnkNavMeshItemEntry& other) : key(other.key) {
        handle = nullptr;
        AssignRef(&handle, other.handle);
        value = other.value;
    }
};
static_assert(sizeof(UnkNavMeshItemEntry) == 0x18, "UnkNavMeshItemEntry layout");

struct UnkNavMeshItemElem {
    u8 unk_0x0[8];
};

struct UnkNavMeshItem {
    u64 field_0x0;
    CStrId field_0x8;
    s32 field_0x10;
    u8 pad_0x14[4];
    u8 field_0x18[0xb0];  // built by fn_710002f4e4
    base::global::CRntVector<UnkNavMeshItemElem> field_0xc8;
    base::global::CRntVector<UnkNavMeshItemElem> field_0xf0;
    u32 field_0x118;
    u32 field_0x11c;
    u32 field_0x120;
    u32 count;  // +0x124
    UnkNavMeshItemEntry entries[8];  // +0x128
    u16 field_0x1e8;
    u8 field_0x1ea;
    u8 pad_0x1eb;
    u16 field_0x1ec;
    u8 field_0x1ee;
    u8 pad_0x1ef;
    UnkLinkList* field_0x1f0;
    UnkNavMeshItem* field_0x1f8;  // the callback's object
    u32 (*field_0x200)(UnkNavMeshItem* self, void* event);
};
static_assert(__builtin_offsetof(UnkNavMeshItem, field_0x1e8) == 0x1e8, "UnkNavMeshItem placeholder layout");
static_assert(__builtin_offsetof(UnkNavMeshItem, field_0x200) == 0x200, "UnkNavMeshItem placeholder layout");

u32 fn_71002b44fc(UnkNavMeshItem* self, void* event);

void fn_71002b3114(UnkNavMeshItem* self, UnkNavMeshItem* other) {
    self->field_0x0 = other->field_0x0;
    self->field_0x8.data = other->field_0x8.data;
    other->field_0x8.data = &g_string_pool->empty;
    self->field_0x10 = other->field_0x10;
    fn_710002f588(self->field_0x18, other->field_0x18);
    new (&self->field_0xc8) base::global::CRntVector<UnkNavMeshItemElem>(
        static_cast<base::global::CRntVector<UnkNavMeshItemElem>&&>(other->field_0xc8));
    new (&self->field_0xf0) base::global::CRntVector<UnkNavMeshItemElem>(
        static_cast<base::global::CRntVector<UnkNavMeshItemElem>&&>(other->field_0xf0));
    self->field_0x118 = other->field_0x118;
    self->field_0x11c = other->field_0x11c;
    self->field_0x120 = other->field_0x120;
    for (u64 i = 0; i < other->count; ++i) {
        const UnkNavMeshItemEntry& entry = other->entries[i];
        new (&self->entries[i]) UnkNavMeshItemEntry(entry);
    }
    self->count = other->count;
    self->field_0x1e8 = 0;
    self->field_0x1ea = 0;
    self->field_0x1ec = other->field_0x1ec;
    self->field_0x1ee = other->field_0x1ee;
    self->field_0x1f0 = other->field_0x1f0;
    self->field_0x1f8 = other->field_0x1f8;
    self->field_0x200 = other->field_0x200;
    if (other->field_0x1f0) {
        fn_71002b46ec(other->field_0x1f0, &other->field_0x1f0);
        other->field_0x1f0 = nullptr;
    }
    other->field_0x1f8 = nullptr;
    other->field_0x200 = nullptr;
    if (self->field_0x1f0)
        fn_71002b4538(self->field_0x1f0, &self->field_0x1f0);
    self->field_0x1f8 = self;
    self->field_0x200 = fn_71002b44fc;
}
