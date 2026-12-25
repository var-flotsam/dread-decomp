// A destructor in the CCharClassEmmyValveComponent unit (tools/tu_map.py unit 1212): a record of a
// string id (+0x8) and a string-id table (+0x10, base/UnkStrIdTable.h). The table is reset
// (fn_71004f11f8) and its two arrays freed, then the id is released, as the same members are in
// src/game/CUsableComponent/fn_7100a9e6bc.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdTable.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkValveRecord_b44a2 {
    u64 field_0x0;
    StringPoolEntry* field_0x8;  // CStrId
    UnkOwnedStrIdTable field_0x10;
};

void fn_71007b4578(UnkValveRecord_b44a2* self) {
    self->field_0x10.~UnkOwnedStrIdTable();
    if (StringPool* pool = g_string_pool) {
        StringPoolEntry** id = &self->field_0x8;
        if (*id && *id != &pool->empty) {
            --(*id)->ref_count;
            if ((*id)->ref_count == 0) {
                StringPool_Release(pool, *id);
                pool = g_string_pool;
            }
        }
        *id = &pool->empty;
    }
}
