// CBlackboard's unit: adds a section to a named group, first adding the key to the group's names when
// the group does not have it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/UnkParallelFind.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "types.h"

using base::global::CStrId;

struct UnkClone_fn_710104afb4;
extern template void base::UnkCloneKeyedArray<UnkClone_fn_710104afb4>::Reserve(u32);

template <class T>
struct UnkKeyedArray_b62a1;
template <base::global::StringPool*& Pool>
struct UnkMovedId_b62a1;
using UnkMovedStrId_b62a1 = UnkMovedId_b62a1<g_string_pool>;
void fn_71000d97fc(UnkKeyedArray_b62a1<UnkMovedStrId_b62a1>* self, u32 capacity);

struct UnkSectionGroup_l0467e8 {
    u8 pad_0x0[0x10];
    base::global::CRntSmallDictionary<CStrId, CStrId> names;                   // 0x10
    base::global::CRntSmallDictionary<CStrId, CBlackboard::CSection*> sections;  // 0x38
};

// Constructs a copy of `src` at `dst`; the pointer is stored untyped (the original reloads the
// array after it).
static inline void CopyId(CStrId* dst, const CStrId& src) {
    base::global::StringPoolEntry* data = src.data;
    __builtin_memcpy(dst, &data, sizeof(data));
    if (&g_string_pool->empty != data)
        ++data->ref_count;
}

void fn_71010467e8(UnkSectionGroup_l0467e8* self, const CStrId& key, CBlackboard::CSection* section) {
    if (self->names.Find(key) == self->names.End()) {
        if (self->names.count == self->names.capacity)
            fn_71000d97fc(reinterpret_cast<UnkKeyedArray_b62a1<UnkMovedStrId_b62a1>*>(&self->names),
                          self->names.count + self->names.step);
        new (&self->names.keys[self->names.count]) CStrId(key);
        CopyId(&self->names.values[self->names.count], key);
        ++self->names.count;
    }
    section->field_0x10 = self;
    if (self->sections.count == self->sections.capacity)
        reinterpret_cast<base::UnkCloneKeyedArray<UnkClone_fn_710104afb4>*>(&self->sections)
            ->Reserve(self->sections.count + self->sections.step);
    CopyId(&self->sections.keys[self->sections.count], key);
    self->sections.values[self->sections.count] = section;
    ++self->sections.count;
}
