// Unit 2560 (the billboard manager): appends a drop request to the list a string id names in the hashed map of
// drop-request lists, creating an empty list for the id first when there is none.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2560.h"
#include "types.h"

using base::global::CStrId;

struct UnkDrop_le1d620 {
    CStrId id;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    bool field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    f32 field_0x20;

    UnkDrop_le1d620(const UnkDrop_le1d620& other) = default;
};
static_assert(sizeof(UnkDrop_le1d620) == 0x28, "drop layout");

#pragma pack(push, 4)
struct UnkDropList_le1d620 {
    u32 count;
    u8 storage[16 * sizeof(UnkDrop_le1d620)];

    UnkDrop_le1d620* items() { return reinterpret_cast<UnkDrop_le1d620*>(storage); }
    const UnkDrop_le1d620* items() const { return reinterpret_cast<const UnkDrop_le1d620*>(storage); }

    UnkDropList_le1d620() : count(0) {}
    UnkDropList_le1d620(const UnkDropList_le1d620& other) {
        for (u64 i = 0; i < other.count; ++i)
            new (&items()[i]) UnkDrop_le1d620(other.items()[i]);
        count = other.count;
    }
    ~UnkDropList_le1d620() {
        for (u64 i = 0; i < count; ++i)
            items()[i].~UnkDrop_le1d620();
    }
};
#pragma pack(pop)

using UnkDropMap_le1d620 = base::global::CRntDictionary<CStrId, UnkDropList_le1d620>;

UnkDropMap_le1d620::TNode* fn_7100e1d620(UnkDropMap_le1d620* map, const CStrId* key,
                                         const UnkDropList_le1d620* list);

struct UnkBillboardMgr_le1cd34 {
    u8 pad_0x0[0x50];
    UnkDropMap_le1d620 drops;  // 0x50
};

void fn_7100e1cd34(void* manager, UnkDropTarget_ovb0208* target, UnkDropRequest_ovb0208* request) {
    auto* self = static_cast<UnkBillboardMgr_le1cd34*>(manager);
    auto* key = reinterpret_cast<const CStrId*>(target);
    auto* drop = reinterpret_cast<const UnkDrop_le1d620*>(request);
    UnkDropMap_le1d620::TNode* node = self->drops.FindNode(*key);
    if (!node) {
        UnkDropList_le1d620 empty;
        node = fn_7100e1d620(&self->drops, key, &empty);
    }
    if (node) {
        UnkDropList_le1d620& list = node->value;
        new (&list.items()[list.count]) UnkDrop_le1d620(*drop);
        list.count++;
    }
}
