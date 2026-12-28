// CCharClassModifyDamageTrack's unit (tools/tu_map.py): sets the string id at +0x18 and refills the id list at
// +0x20 from the comma-separated pieces of the new id's text (the tokenizer fn_71000fc570 as in
// src/base/UnkTunableRegistry.cpp), unless the id is the empty one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/UnkCloneRecords.h"
#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBumpTrack_b0141.h"
#include "game/UnkIdSlot_b0141.h"
#include "game/UnkIdToken_b0141.h"
#include "game/UnkIdTokens_b0141.h"
#include "game/UnkTU99.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkTunableTokens;

static inline void PushBackMove(base::UnkStrIdVec* v, CStrId& id) {
    u32 n = v->count;
    u32 c = v->capacity;
    if (c <= n && v->step != 0)
        c = (n / v->step + 1) * v->step;
    if ((s32)n >= (s32)c)
        for (;;) {
        }
    v->Reserve(c);
    __builtin_memcpy(&v->data[v->count], &id.data, 8);
    id.data = &g_string_pool->empty;
    ++v->count;
}

void fn_7100d22174(UnkBumpTrack_b0141* self, const CStrId* src) {
    self->id = *src;
    for (u32 i = 0; i < self->ids.count; ++i)
        self->ids.data[i].Reset();
    self->ids.count = 0;
    if (src->data == &g_string_pool->empty)
        return;
    UnkIdTokens_b0141 tokens;
    tokens.count = 0;
    tokens.head = nullptr;
    tokens.tail = nullptr;
    tokens.allocator = GetDefaultAllocator();
    tokens.flags = 0x13;
    tokens.vtable = reinterpret_cast<char*>(g_unk_7101a1bcd0 + 2);
    tokens.pool_vtable = g_block_pool_vtable + 0x10;
    tokens.pool_parent = nullptr;
    BlockFreeList_Construct(&tokens.pool_blocks);
    tokens.field_0x68 = 0;
    tokens.field_0x6c = false;
    // The id's text is read with its read count, as StrIdBase::Text does, but with no empty-text fallback.
    ++src->data->reads;
    fn_71000fc570(src->data->string.data, ",", reinterpret_cast<UnkTunableTokens*>(&tokens));
    for (UnkIdToken_b0141* t = tokens.head; t; t = t->next) {
        UnkIdSlot_b0141 slot;
        CStrId_ConstructFromRntString(&slot.id, *reinterpret_cast<const CRntString*>(t), true);
        PushBackMove(&self->ids, slot.id);
        slot.id.~CStrId();
    }
    fn_71000fc7cc(reinterpret_cast<UnkTunableTokens*>(&tokens));
}
