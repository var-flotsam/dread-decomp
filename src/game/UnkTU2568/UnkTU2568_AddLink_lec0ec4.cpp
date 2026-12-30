// Unit 2568: appends a node to the manager's list of smart-link resources and resolves into it the
// resource the name's path refers to (category g_unk_71727b9930).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAssetResRef.h"
#include "base/UnkLinkedList.h"
#include "base/UnkResKey.h"
#include "base/animation/CBlendSpace1D.h"
#include "base/file/UnkPathId_ovb0109.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2527.h"
#include "game/UnkTU27.h"
#include "types.h"

using base::global::CStrId;

struct UnkLinkNode_lec0ec4 {
    u32 field_0x0;
    UnkAssetResRef resource;  // 0x8
    UnkLinkNode_lec0ec4* next;  // 0x10

    UnkLinkNode_lec0ec4() : field_0x0(0), next(nullptr) {}
};

using UnkLinkList_lec0ec4 = base::UnkLinkedList<UnkLinkNode_lec0ec4>;

struct UnkNavLinks_lec0ec4 {
    u8 pad_0x0[0x62e60];
    UnkLinkList_lec0ec4 links;  // 0x62e60
};
static_assert(__builtin_offsetof(UnkNavLinks_lec0ec4, links) == 0x62e60, "layout");

// Appends a new node (nothing when the allocator has no memory).
static inline void AddNode(UnkLinkList_lec0ec4* list) {
    void* memory = list->allocator->Allocate(sizeof(UnkLinkNode_lec0ec4), 8, list->flags);
    if (memory)
        list->PushBack(new (memory) UnkLinkNode_lec0ec4);
}

// The resource the registry has for the key. This caller passes 0x57 as the third argument, which the
// registry does not read and declares as a bool.
static inline UnkAssetResRef Resolve(const UnkResKey& key) {
    using Lookup = UnkAssetResRef (*)(UnkRegistry_7100d92158*, const base::core::AssetID*, s32, void*);
    return reinterpret_cast<Lookup>(&MakeResourceFromRegistryFactory)(
        g_unk_7101d4bbc0, reinterpret_cast<const base::core::AssetID*>(&key), 0x57, nullptr);
}

UnkLinkNode_lec0ec4* fn_7100ec0ec4(UnkNavLinks_lec0ec4* self, const CStrId* name) {
    AddNode(&self->links);
    UnkLinkNode_lec0ec4* node = self->links.tail;
    ++name->data->reads;
    UnkResKey key(*reinterpret_cast<const CStrId*>(&g_unk_71727b9930),
                  UnkPathId_ovb0109(name->data->String()).id);
    node->resource = Resolve(key);
    return node;
}
