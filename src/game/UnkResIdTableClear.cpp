// A table of counted resources (at 0) and string ids (at 8) sharing a count, cleared: the ids are
// released, then the resources (fn_710001737c frees one whose count reaches zero), and the count
// is zeroed; the arrays stay. The same code in the CMinimapManager::CTunableMinimapManager unit
// (fn_7100eb346c) and the CCharClass unit (fn_71011ac8e8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/UnkResKey.h"
#include "base/global/CRntSmallDictionary.h"
#include "types.h"
using base::UnkStrIdMember;

struct UnkResIdTable;

static inline void Clear(base::global::CRntSmallDictionary<UnkStrIdMember, UnkResRef>* self) {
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

void fn_7100eb346c(UnkResIdTable* self) {
    Clear(reinterpret_cast<base::global::CRntSmallDictionary<UnkStrIdMember, UnkResRef>*>(self));
}
void fn_71011ac8e8(UnkResIdTable* self) {
    Clear(reinterpret_cast<base::global::CRntSmallDictionary<UnkStrIdMember, UnkResRef>*>(self));
}
