// Unit 2200: erases the element at an index from an array of 0x40-byte elements (destroys it, moves the
// later ones down). Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2200.h"
#include "types.h"

struct UnkTU2200Elem_lc91f48 {
    base::UnkStrIdMember name;                         // 0x0
    u32 field_0x8;
    base::UnkStrIdMemberOf<g_file_path_pool> path;     // 0x10
    base::UnkStrIdMember ids[3];                       // 0x18
    u64 field_0x30;
    u32 field_0x38;

    UnkTU2200Elem_lc91f48(UnkTU2200Elem_lc91f48&& o)
        : name(static_cast<base::UnkStrIdMember&&>(o.name)),
          field_0x8(o.field_0x8),
          path(static_cast<base::UnkStrIdMemberOf<g_file_path_pool>&&>(o.path)),
          ids{static_cast<base::UnkStrIdMember&&>(o.ids[0]), static_cast<base::UnkStrIdMember&&>(o.ids[1]),
              static_cast<base::UnkStrIdMember&&>(o.ids[2])},
          field_0x30(o.field_0x30),
          field_0x38(o.field_0x38) {}
};

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100c91f48(base::global::CRntVector<UnkTU2200Elem_lc91f48>* self, const u32* index) {
    UnkTU2200Elem_lc91f48* base = self->data;
    u64 offset = (u64)*index * sizeof(UnkTU2200Elem_lc91f48);
    UnkTU2200Elem_lc91f48* p = reinterpret_cast<UnkTU2200Elem_lc91f48*>(reinterpret_cast<char*>(base) + offset);
    u32 first = (u32)(p - base);
    if (first < self->count) {
        u64 i = first;
        // The element's destructor is out of line (game/UnkTU2200.h).
        fn_7100c8a490(&self->data[i]);
        for (; i < (u32)(self->count - 1); ++i) {
            UnkTU2200Elem_lc91f48* next = &self->data[i + 1];
            new (next - 1) UnkTU2200Elem_lc91f48(static_cast<UnkTU2200Elem_lc91f48&&>(*next));
            fn_7100c8a490(&self->data[i + 1]);
        }
        self->count = self->count - 1;
    }
}
