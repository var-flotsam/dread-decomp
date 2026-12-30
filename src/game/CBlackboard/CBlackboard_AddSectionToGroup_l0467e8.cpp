// CBlackboard's unit: adds a section to a named group, first adding the key to the group's names when
// the group does not have it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkSectionGroup_b0026.h"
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

static inline void Reserve(base::global::CRntSmallDictionary<CStrId, CStrId>& names, u32 capacity) {
    fn_71000d97fc(reinterpret_cast<UnkKeyedArray_b62a1<UnkMovedStrId_b62a1>*>(&names), capacity);
}

static inline void Reserve(UnkSectionArray_b0026& sections, u32 capacity) {
    reinterpret_cast<base::UnkCloneKeyedArray<UnkClone_fn_710104afb4>&>(sections).Reserve(capacity);
}

inline bool HasKey_l0467e8(const base::global::CRntSmallDictionary<CStrId, CStrId>& map, const CStrId& key) {
    return map.Find(key) != map.End();
}

template <class V>
inline void Append_l0467e8(base::global::CRntSmallDictionary<CStrId, V>& map, const CStrId& key, const V& value) {
    if (map.count == map.capacity)
        Reserve(map, map.count + map.step);
    new (&map.keys[map.count]) CStrId(key);
    new (&map.values[map.count]) V(value);
    ++map.count;
}

void fn_71010467e8(UnkSectionGroup_b0026* self, const CStrId& key, CBlackboard::CSection* section) {
    if (!HasKey_l0467e8(self->names, key))
        Append_l0467e8(self->names, key, key);
    section->field_0x10 = self;
    Append_l0467e8(self->sections, key, section);
}
