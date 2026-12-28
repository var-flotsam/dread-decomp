// CCharClassDropItemOverwriteProbabilitiesEvent's unit: sets the event's item string and splits it at
// '|' into a list of item ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/UnkCloneRecords.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CMeleeComponent.h"
#include "types.h"

using base::global::CStrId;

// A piece of the split string: a string with inline storage, and the next piece.
struct UnkItemPiece {
    u8 text[0x88];  // a base::global::CRntString with its storage
    UnkItemPiece* next;
};

// The list the pieces are collected in, over a block pool.
struct UnkItemPieceList {
    char* vtable;
    u32 count;
    UnkItemPiece* head;
    UnkItemPiece* tail;
    base::IAllocator* allocator;
    u32 flags;
    char* pool_vtable;  // 0x30
    base::IAllocator* pool_parent;
    BlockFreeList blocks;  // 0x40
    u32 field_0x68;
    bool field_0x6c;
};
static_assert(__builtin_offsetof(UnkItemPieceList, blocks) == 0x40, "UnkItemPieceList placeholder layout");

struct UnkDropItemEvent {
    u8 pad_0x0[0x88];
    CStrId items_text;                                // 0x88
    base::global::CRntVector<CStrId> items;           // 0x90
};
static_assert(__builtin_offsetof(UnkDropItemEvent, items) == 0x90, "UnkDropItemEvent placeholder layout");

struct UnkTokenList_0x70;

// Appends a built id, moving it in; the array grows by its step (out of line).
inline void AppendMoved(base::global::CRntVector<CStrId>& ids, CStrId& id) {
    u32 n = ids.count;
    u32 cap = ids.capacity;
    if (cap <= n && ids.step != 0)
        cap = (n / ids.step + 1) * ids.step;
    if ((s32)n >= (s32)cap)
        for (;;) {
        }
    fn_710000542c(reinterpret_cast<base::UnkStrIdVec*>(&ids), cap);
    CStrId::MoveConstruct(&ids.data[ids.count], id);
    ++ids.count;
}

void fn_7100cb7d50(UnkDropItemEvent* self, const CStrId& text) {
    self->items_text = text;
    self->items.Clear();
    if (self->items_text.data == &g_string_pool->empty)
        return;
    UnkItemPieceList list;
    list.count = 0;
    list.head = nullptr;
    list.tail = nullptr;
    list.allocator = GetDefaultAllocator();
    list.flags = 0x13;
    list.vtable = g_unk_7101a838c8 + 0x10;
    list.pool_vtable = g_block_pool_vtable + 0x10;
    list.pool_parent = nullptr;
    BlockFreeList_Construct(&list.blocks);
    list.field_0x68 = 0;
    list.field_0x6c = false;
    UnkTokenList_0x70* tokens = reinterpret_cast<UnkTokenList_0x70*>(&list);
    fn_71009319dc(base::reflection::refl_RntStringOf(self->items_text).data, "|", tokens);
    for (UnkItemPiece* piece = list.head; piece; piece = piece->next) {
        CStrId id(*reinterpret_cast<const base::global::CRntString*>(piece), true);
        AppendMoved(self->items, id);
    }
    fn_7100931c34(tokens);
}
