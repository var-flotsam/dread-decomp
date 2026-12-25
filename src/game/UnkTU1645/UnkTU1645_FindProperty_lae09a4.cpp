// Unit 1645 (the blackboard properties' registry): finds the property an id of the form "prefix:group:own"
// names, leaving out a trailing "[...]". A property of a group the registry has is looked up there, any other
// among the ungrouped ones.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/UnkParallelFind.h"
#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU57.h"
#include "game/UnkTU99.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// The pieces of a text (a list of strings with inline storage, its nodes from a block pool; fn_71000fc570
// fills it, fn_71000fc7cc destroys it).
struct UnkToken_lae09a4 {
    UnkTunableLine text;
    UnkToken_lae09a4* next;  // 0x148
};

struct UnkTokens_lae09a4 {
    char* vtable;
    u32 count;
    UnkToken_lae09a4* head;
    UnkToken_lae09a4* tail;
    base::IAllocator* allocator;
    u32 flags;
    char* pool_vtable;  // 0x30: the node pool (base::BlockPool's layout)
    base::IAllocator* pool_parent;
    BlockFreeList pool_blocks;
    u32 field_0x68;
    bool field_0x6c;

    UnkTokens_lae09a4() {
        vtable = reinterpret_cast<char*>(g_unk_7101a1bcf0 + 2);
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
        vtable = reinterpret_cast<char*>(g_unk_7101a1bcd0 + 2);
        pool_vtable = g_block_pool_vtable + 0x10;
        pool_parent = nullptr;
        BlockFreeList_Construct(&pool_blocks);
        field_0x68 = 0;
        field_0x6c = false;
    }
    ~UnkTokens_lae09a4() { fn_71000fc7cc(reinterpret_cast<UnkTunableTokens*>(this)); }

    // The node at `index`, or null past the end.
    UnkToken_lae09a4* At(u32 index) {
        if (index >= count)
            return nullptr;
        UnkToken_lae09a4* node = head;
        for (u32 i = 0; i < index; ++i)
            node = node->next;
        return node;
    }

    CStrId IdAt(u32 index) { return CStrId(*reinterpret_cast<const CRntString*>(At(index)), true); }
};
static_assert(sizeof(UnkTokens_lae09a4) == 0x70, "layout");

struct UnkProperty_lae09a4;

// Properties by their names.
struct UnkPropertyMap_lae09a4 {
    UnkProperty_lae09a4** values;
    CStrId* keys;
    u32 count;
};

// Property maps by their groups' names.
struct UnkGroupMap_lae09a4 {
    UnkPropertyMap_lae09a4** values;
    CStrId* keys;
    u32 count;
};

struct UnkRegistry_lae09a4 {
    u8 pad_0x0[0x8];
    UnkGroupMap_lae09a4 groups;  // 0x8
    u8 pad_0x20[0x38 - 0x20];
    UnkPropertyMap_lae09a4 ungrouped;  // 0x38
};
static_assert(__builtin_offsetof(UnkRegistry_lae09a4, ungrouped) == 0x38, "layout");

// The id's string, counting the read.
static inline const CRntString& StringOf(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

void* fn_7100ae09a4(void* registry, CStrId id) {
    UnkRegistry_lae09a4* self = static_cast<UnkRegistry_lae09a4*>(registry);
    if (id.data == &g_string_pool->empty)
        return nullptr;

    CStrId group;
    CStrId name;
    UnkTunableLine text;
    const s32 bracket = CRntString_FindLastChar(&StringOf(id), '[', -1);
    const CRntString& full = StringOf(id);
    if (bracket > 0)
        CRntString_AssignPrefix(text.Str(), full.data, bracket);
    else
        CRntString_Assign(text.Str(), &full);

    UnkTokens_lae09a4 tokens;
    fn_71000fc570(text.Data(), ":", reinterpret_cast<UnkTunableTokens*>(&tokens));
    switch (tokens.count) {
    case 1:
        name = tokens.IdAt(0);
        break;
    case 2:
        group = tokens.IdAt(0);
        name = tokens.IdAt(1);
        break;
    case 3:
        group = tokens.IdAt(1);
        name = tokens.IdAt(2);
        break;
    }

    UnkPropertyMap_lae09a4** found = UnkParallelFindSlot(&self->groups, group);
    if (found != &self->groups.values[self->groups.count])
        return UnkParallelFind(*found, name);
    return UnkParallelFind(&self->ungrouped, name);
}
