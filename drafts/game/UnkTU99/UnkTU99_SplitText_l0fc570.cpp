// Unit 99 (base::snd::CSoundSystemATK): splits `text` at every `separator` into a list of strings with
// inline storage, after emptying the list and sizing its node pool. Names and layouts are placeholders.
#include <new>
#include <string.h>

#include "base/BlockPool.h"
#include "base/UnkLinkedList.h"
#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU99.h"
#include "types.h"

namespace {

// One piece, linked to the next.
struct UnkToken_l0fc570 : UnkTunableLine {
    UnkToken_l0fc570* next;  // +0x148

    UnkToken_l0fc570() : next(nullptr) {}
};
static_assert(sizeof(UnkToken_l0fc570) == 0x150, "");

// The number of blocks of `elem` bytes the free list's buffer holds.
static inline u64 Capacity(BlockFreeList list, u64 elem) {
    return list.size / elem;
}

struct UnkTokens_l0fc570 {
    char* vtable;
    base::UnkLinkedList<UnkToken_l0fc570> body;  // 0x8
    base::BlockPool pool;  // +0x30: the node pool

    // Gives the node pool room for `n` nodes when it has less, and allocates the nodes from it.
    void Reserve(u32 n) {
        if (n > Capacity(pool.blocks, sizeof(UnkToken_l0fc570))) {
            base::IAllocator* parent = pool.parent ? pool.parent : body.allocator;
            u32 pool_flags = body.flags;
            pool.Release();
            if (n) {
                if (!parent)
                    parent = GetDefaultAllocator();
                pool.parent = parent;
                u64 elem = sizeof(UnkToken_l0fc570);
                u64 size = n * elem;
                BlockFreeList_Init(&pool.blocks, parent->Allocate(size, 8, pool_flags), size, elem);
            }
            body.allocator = &pool;
        }
    }
};

}  // namespace

void fn_71000fc570(const char* text, const char* separator, UnkTunableTokens* out) {
    UnkTokens_l0fc570* tokens = reinterpret_cast<UnkTokens_l0fc570*>(out);
    tokens->body.ClearDestroying();
    u32 text_length = strlen(text);
    u32 separator_length = strlen(separator);

    u32 pieces = 0;
    for (const char* p = text; p;) {
        const char* found = strstr(p, separator);
        ++pieces;
        p = found ? found + separator_length : nullptr;
    }
    tokens->Reserve(pieces);

    if (text_length == 0)
        return;
    const char* p = text;
    for (u32 pos = 0; pos < text_length;) {
        const char* end = strstr(p, separator);
        if (!end) {
            u64 rest = strlen(p);
            if (rest == 0)
                return;
            end = p + rest;
        }
        UnkToken_l0fc570* token = new (tokens->body.allocator->Allocate(sizeof(UnkToken_l0fc570), 8,
                                                                        tokens->body.flags)) UnkToken_l0fc570;
        tokens->body.PushBack(token);
        u32 length = end - p;
        CRntString_AssignPrefix(token->Str(), p, length);
        u32 step = length + separator_length;
        pos += step;
        p += step;
    }
}
