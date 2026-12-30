// Copy of fn_71011ac8e8 (src/game/UnkResIdTableClear.cpp): a table of counted resources (at 0) and
// string ids (at 8) sharing a count, cleared; the arrays stay.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/UnkResKey.h"
#include "base/global/CRntSmallDictionary.h"
#include "types.h"
using base::UnkStrIdMember;

struct UnkResIdTable2;

void fn_71002f7930(UnkResIdTable2* self_) {
    auto* self = reinterpret_cast<base::global::CRntSmallDictionary<UnkStrIdMember, UnkResRef>*>(self_);
    if (self->keys && self->count)
        for (u64 i = 0; i < self->count; ++i)
            self->keys[i].~UnkStrIdMember();
    if (self->values && self->count)
        for (u64 i = 0; i < self->count; ++i)
            if (base::core::CAsset* p = self->values[i].ptr)
                if (--p->ref_count == 0)
                    fn_710001737c(p);
    self->count = 0;
}
