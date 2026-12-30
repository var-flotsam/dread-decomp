// animtree::CBoneFilterNode's unit (tools/tu_map.py): hands every bone name of the node's definition
// (+0x10) to the filter at +0x28, the names in the list at +0x10 (count +0x18) through fn_710014a92c and
// those in the list at +0x38 (count +0x40) through fn_710014a934, each name passed as the key (CRC-64) of
// the string a copy of its id refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/UnkCopiedStrId.h"
#include "game/UnkTU143.h"
#include "types.h"

using base::global::CStrId;

struct UnkBoneFilterDef_ovb0126 {
    u8 pad_0x0[0x10];
    CStrId* included;  // 0x10
    u32 included_count;
    u8 pad_0x1c[0x1c];
    CStrId* excluded;  // 0x38
    u32 excluded_count;
};

struct UnkBoneFilterNode_ovb0126 {
    u8 pad_0x0[0x10];
    UnkBoneFilterDef_ovb0126* def;
    u8 pad_0x18[0x10];
    UnkBoneFilter_ovb0126* filter;  // 0x28
};

void fn_71002e220c(UnkBoneFilterNode_ovb0126* self) {
    for (CStrId *it = self->def->included, *end = it + self->def->included_count; it != end; ++it) {
        UnkCopiedStrId name(*it);  // a copy of a bone's name id
        fn_710014a92c(self->filter, name.data->Key());
    }
    for (CStrId *it = self->def->excluded, *end = it + self->def->excluded_count; it != end; ++it) {
        UnkCopiedStrId name(*it);  // a copy of a bone's name id
        fn_710014a934(self->filter, name.data->Key());
    }
}
