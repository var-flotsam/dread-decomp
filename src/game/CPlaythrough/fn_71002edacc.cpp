// Destructor of a holder of a string id (+0x0) and an owned node (+0x8): the node's own object at +0x30 is
// released through its vtable slot 0x10, the node's string id at +0x8 is released, the node is freed
// (fn_7100083c00) and the holder's id is released like CStrId's destructor does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game_s2/UnkOwnedList.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPool;

struct UnkNode_71002edacc {
    u8 pad_0x0[0x8];
    CStrId field_0x8;
    u8 pad_0x10[0x20];
    UnkOwned* field_0x30;
};

struct UnkHolder_71002edacc {
    CStrId field_0x0;
    UnkNode_71002edacc* field_0x8;
};

void fn_71002edacc(UnkHolder_71002edacc* self) {
    UnkNode_71002edacc* node = self->field_0x8;
    self->field_0x8 = nullptr;
    if (node) {
        UnkOwned* owned = node->field_0x30;
        node->field_0x30 = nullptr;
        if (owned)
            owned->vf_0x10();
        if (StringPool* pool = g_string_pool) {
            if (node->field_0x8.data && node->field_0x8.data != &pool->empty) {
                --node->field_0x8.data->ref_count;
                if (node->field_0x8.data->ref_count == 0)
                    StringPool_Release(pool, node->field_0x8.data);
            }
        }
        fn_7100083c00(node);
    }
    if (StringPool* pool = g_string_pool) {
        if (self->field_0x0.data && self->field_0x0.data != &pool->empty) {
            --self->field_0x0.data->ref_count;
            if (self->field_0x0.data->ref_count == 0) {
                StringPool_Release(pool, self->field_0x0.data);
                pool = g_string_pool;
            }
        }
        self->field_0x0.data = &pool->empty;
    }
}
