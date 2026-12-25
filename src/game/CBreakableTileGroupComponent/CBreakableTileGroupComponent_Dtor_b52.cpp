// The breakable tile group component's destructor (the constructor is fn_71007584c0 in
// CBreakableTileGroupComponent_b46.cpp): the string-id table at +0xd0 (base/UnkStrIdTable.h) is reset
// and its arrays freed, the string id at +0xc8 released, the link at +0xa8 dropped from its list
// (fn_71002b46ec), the word array at +0x78 freed and the member at +0x50 destroyed (fn_71007586b0)
// before the base destructor (fn_71010c4194).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdTable.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBreakableTileGroupComponent.h"
#include "game/UnkComponent.h"
#include "game/UnkTU372.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkLinkList;
void fn_71007586b0(void* member);

struct UnkBreakableTileGroup_b52 : UnkBaseComponent {
    u8 pad_0x40[0x10];
    u8 field_0x50[0x28];
    base::global::CRntVector<u32> list_0x78;
    u64 field_0xa0;
    UnkLinkList* link;  // 0xa8
    void* link_owner;
    void* link_callback;
    u64 field_0xc0;
    StringPoolEntry* field_0xc8;  // CStrId
    UnkOwnedStrIdTable field_0xd0;
};

void fn_71007585b4(UnkBreakableTileGroup_b52* self) {
    self->vtable = reinterpret_cast<void**>(g_unk_7101a6e3d8 + 0x10);
    self->field_0xd0.~UnkOwnedStrIdTable();
    if (StringPool* pool = g_string_pool) {
        StringPoolEntry** id = &self->field_0xc8;
        if (*id && *id != &pool->empty) {
            --(*id)->ref_count;
            if ((*id)->ref_count == 0) {
                StringPool_Release(pool, *id);
                pool = g_string_pool;
            }
        }
        *id = &pool->empty;
    }
    UnkLinkList** slot = &self->link;
    if (*slot) {
        fn_71002b46ec(*slot, slot);
        *slot = nullptr;
    }
    self->link_owner = nullptr;
    self->link_callback = nullptr;
    self->list_0x78.Free();
    fn_71007586b0(self->field_0x50);
    fn_71010c4194(self);
}
