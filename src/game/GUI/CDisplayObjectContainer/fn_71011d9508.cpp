// Finds a display object by a dotted path: splits the path on '.' and walks child containers by name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CMeleeComponent.h"
#include "game/GUI/CDisplayObjectContainer.h"

using base::global::CStrId;
using base::global::StringPoolEntry;
using base::reflection::CClass;

// A string id built out of line (fn_7100000850) and released like CStrId.
struct UnkIdHolder_71011d9508 {
    StringPoolEntry* data;
    ~UnkIdHolder_71011d9508() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// A token of the split path: a string with inline storage, then the link to the next token.
struct UnkToken_71011d9508 {
    base::global::CRntString str;
    u8 unk_0x30[0x58];
    UnkToken_71011d9508* next;
};

struct UnkTokenList_0x70 {
    void* vtable;
    u32 field_0x8;
    UnkToken_71011d9508* head;
    void* field_0x18;
    void* allocator;
    u32 field_0x28;
    void* vtable2;
    void* field_0x38;
    BlockFreeList field_0x40;
    u32 field_0x68;
    u8 field_0x6c;
};

struct UnkDisplayObject_71011d9508;

struct UnkChildLink_71011d9508 {
    UnkDisplayObject_71011d9508* child;
    UnkChildLink_71011d9508* next;
};

struct UnkDisplayObject_71011d9508 {
    virtual const CClass* vf_0x0();
    u8 unk_0x8[0x128];
    StringPoolEntry* name;
    u8 unk_0x138[0x98];
    UnkChildLink_71011d9508* children;
};

static inline UnkDisplayObject_71011d9508* AsContainer(UnkGuiDisplayObject* object) {
    return reinterpret_cast<UnkDisplayObject_71011d9508*>(object);
}

UnkGuiDisplayObject* fn_71011d9508(UnkGuiDisplayObject* self, const char* const* path) {
    UnkTokenList_0x70 list;
    list.field_0x8 = 0;
    list.head = nullptr;
    list.field_0x18 = nullptr;
    list.allocator = GetDefaultAllocator();
    list.field_0x28 = 0x13;
    list.vtable = g_unk_7101a838c8 + 0x10;
    list.vtable2 = g_block_pool_vtable + 0x10;
    list.field_0x38 = nullptr;
    BlockFreeList_Construct(&list.field_0x40);
    list.field_0x68 = 0;
    list.field_0x6c = 0;
    fn_71009319dc(*path, ".", &list);
    UnkDisplayObject_71011d9508* cur = AsContainer(self);
    for (UnkToken_71011d9508* tok = list.head; tok; tok = tok->next) {
        if (!cur)
            break;
        const CClass* type = cur->vf_0x0();
        fn_71011d7b84();
        if (!fn_710009d50c(type, reinterpret_cast<const base::reflection::CType*>(g_unk_7172a0f120))) {
            cur = nullptr;
            break;
        }
        UnkIdHolder_71011d9508 id;
        CStrId_ConstructFromRntString(reinterpret_cast<base::global::StrIdBase*>(&id), tok->str, true);
        UnkDisplayObject_71011d9508* found = nullptr;
        if (UnkChildLink_71011d9508* l = cur->children) {
            do {
                found = l->child->name == id.data ? l->child : nullptr;
                l = l->next;
            } while (l && !found);
        }
        cur = found;
    }
    fn_7100931c34(&list);
    return reinterpret_cast<UnkGuiDisplayObject*>(cur);
}

// ---- Lookups among a container's children (the list at +0x1d0) ----

// The direct child named `name`, or null.
// NON_MATCHING(functional): Conditions differ from the original (the loop's exit test compares the link before the result, where the original tests the result first in its conditional compare); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
UnkGuiDisplayObject* fn_71011d94d4(UnkGuiDisplayObjectContainer* container, const CStrId& name) {
    UnkChildLink_71011d9508* l = AsContainer(container)->children;
    if (!l)
        return nullptr;
    UnkDisplayObject_71011d9508* found;
    do {
        found = l->child;
        l = l->next;
        if (found->name != name.data)
            found = nullptr;
    } while (!found && l);
    return reinterpret_cast<UnkGuiDisplayObject*>(found);
}

// The direct child whose name's hash is `id`, or null.
// NON_MATCHING(functional): Conditions differ from the original (as fn_71011d94d4, the exit test compares the link first); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
UnkGuiDisplayObject* fn_71011d99ac(UnkGuiDisplayObject* container, u64 id) {
    UnkChildLink_71011d9508* l = AsContainer(container)->children;
    if (!l)
        return nullptr;
    UnkDisplayObject_71011d9508* found;
    do {
        found = l->child;
        l = l->next;
        if (*reinterpret_cast<const u64*>(reinterpret_cast<const char*>(found->name) + 0x30) != id)
            found = nullptr;
    } while (!found && l);
    return reinterpret_cast<UnkGuiDisplayObject*>(found);
}

// The child whose name's hash is `id`: first among the direct children, then, depth first, inside
// the children that are containers themselves.
// NON_MATCHING(functional): Control flow differ from the original (the original walks the first pass through the address of each link and reloads the list's head for the second; Clang keeps the head in a register and walks the links themselves, which lays the passes out differently); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
UnkGuiDisplayObject* fn_71011d98ec(UnkGuiDisplayObjectContainer* container, u64 id) {
    UnkDisplayObject_71011d9508* self = AsContainer(container);
    for (UnkChildLink_71011d9508* l = self->children; l; l = l->next) {
        UnkDisplayObject_71011d9508* child = l->child;
        if (child && *reinterpret_cast<const u64*>(reinterpret_cast<const char*>(child->name) + 0x30) == id)
            return reinterpret_cast<UnkGuiDisplayObject*>(child);
    }
    for (UnkChildLink_71011d9508* l = self->children; l; l = l->next) {
        UnkDisplayObject_71011d9508* child = l->child;
        if (!child)
            continue;
        const CClass* type = child->vf_0x0();
        fn_71011d7b84();
        if (fn_710009d50c(type, reinterpret_cast<const base::reflection::CType*>(g_unk_7172a0f120))) {
            if (UnkGuiDisplayObject* found = fn_71011d98ec(reinterpret_cast<UnkGuiDisplayObjectContainer*>(child), id))
                return found;
        }
    }
    return nullptr;
}
