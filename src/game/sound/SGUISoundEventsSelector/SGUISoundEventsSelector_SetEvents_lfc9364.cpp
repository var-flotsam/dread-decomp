// sound::SGUISoundEventsSelector's unit (tools/tu_map.py unit 2625): sets the events a selector answers to from
// their names, separated by commas. A name after "@" is kept with kind 0 and any other with kind 1, the form
// fn_7100fcbb3c writes them back in.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/BlockFreeList.h"
#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU99.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

// Whether the string starts with `str`.
bool fn_710007fbf8(const base::global::CRntString* self, const char* str);

// The pieces of a text (a list of strings with inline storage, its nodes from a block pool; fn_71000fc570
// fills it, fn_71000fc7cc destroys it).
struct UnkToken_lfc9364 {
    UnkTunableLine text;
    UnkToken_lfc9364* next;  // 0x148
};

struct UnkTokens_lfc9364 {
    char* vtable;
    u32 count;
    UnkToken_lfc9364* head;
    UnkToken_lfc9364* tail;
    base::IAllocator* allocator;
    u32 flags;
    char* pool_vtable;  // 0x30: the node pool (base::BlockPool's layout)
    base::IAllocator* pool_parent;
    BlockFreeList pool_blocks;
    u32 field_0x68;
    bool field_0x6c;

    UnkTokens_lfc9364() {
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
    ~UnkTokens_lfc9364() { fn_71000fc7cc(reinterpret_cast<UnkTunableTokens*>(this)); }
};
static_assert(sizeof(UnkTokens_lfc9364) == 0x70, "layout");

// An event of the selector: a kind and an id. The id is in a union so that a move can build it in place.
struct UnkSelectorEntry_lfc9364 {
    u32 kind;
    union {
        CStrId id;  // 0x8
    };

    UnkSelectorEntry_lfc9364(u32 kind, const CStrId& id) : kind(kind) { new (&this->id) CStrId(id); }
    UnkSelectorEntry_lfc9364(UnkSelectorEntry_lfc9364&& other) : kind(other.kind) {
        CStrId::MoveConstruct(&id, other.id);
    }
    ~UnkSelectorEntry_lfc9364() { id.~CStrId(); }
};
static_assert(sizeof(UnkSelectorEntry_lfc9364) == 0x10, "layout");

struct UnkSoundSelector_lfc9364 {
    u8 pad_0x0[0xd0];
    CRntVector<UnkSelectorEntry_lfc9364> entries;  // 0xd0

    void ClearEntries() {
        for (u64 i = 0; i < entries.count; ++i)
            entries.data[i].~UnkSelectorEntry_lfc9364();
        entries.count = 0;
    }
};
static_assert(sizeof(UnkSoundSelector_lfc9364) == 0xf8, "layout");

// The text from `start` on.
static inline UnkTunableLine TextFrom(const UnkTunableLine& text, u32 start) {
    u32 length = text.Length() - start;
    return UnkTunableLine(text.Data() + start, length);
}

// CLEANUP(steering): union: an entry holds its id in one, so that a move builds it in place and the empty id it leaves is released
void fn_7100fc9364(UnkSoundSelector_lfc9364* self, const CRntString* names) {
    self->ClearEntries();
    UnkTokens_lfc9364 tokens;
    fn_71000fc570(names->data, ",", reinterpret_cast<UnkTunableTokens*>(&tokens));
    for (UnkToken_lfc9364* token = tokens.head; token; token = token->next) {
        u32 kind;
        CStrId id;
        if (fn_710007fbf8(token->text.Str(), "@")) {
            id = CStrId(*TextFrom(token->text, 1).Str(), true);
            kind = 0;
        } else {
            id = CStrId(*token->text.Str(), true);
            kind = 1;
        }
        self->entries.EmplaceBack(UnkSelectorEntry_lfc9364(kind, id));
    }
}
