// CGrapplePointComponent unit (tools/tu_map.py unit 1278). fn_7100822278: the destructor; as the
// activatable component's (CDemolitionBlockComponent_Dtor_b44.cpp): the vtable, the string-id table at
// +0x58 reset and its arrays freed, the string id at +0x50 released, then the counted reference at
// +0x40 dropped and the component destructor fn_71010c4194.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdTable.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

extern void* g_unk_7101a75660[];

struct UnkGrapplePointComponent_b49a3 : UnkBaseComponent {
    UnkRefObject* ref;  // 0x40
    u8 pad_0x48[0x8];
    StringPoolEntry* id;  // 0x50, a CStrId
    UnkOwnedStrIdTable table;  // 0x58
};

void fn_7100822278(UnkGrapplePointComponent_b49a3* self) {
    self->vtable = g_unk_7101a75660 + 2;
    self->table.~UnkOwnedStrIdTable();
    if (StringPool* pool = g_string_pool) {
        StringPoolEntry** id = &self->id;
        if (*id && *id != &pool->empty) {
            --(*id)->ref_count;
            if ((*id)->ref_count == 0) {
                StringPool_Release(pool, *id);
                pool = g_string_pool;
            }
        }
        *id = &pool->empty;
    }
    if (UnkRefObject* p = self->ref) {
        if (--p->ref_count == 0)
            p->vf_0x10();
    }
    fn_71010c4194(self);
}
