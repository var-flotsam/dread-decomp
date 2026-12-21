// CFlockingSwarmControllerComponent unit: the swarm's group at an index, growing the array of groups
// (0x38 bytes: a list of ids, a word and a name) to reach it and value-initialising the new ones.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkRedenkiNamedList_ovb0084;
void fn_710065b430(base::global::CRntVector<UnkRedenkiNamedList_ovb0084>* self, u32 n);

struct UnkSwarmGroup_l7410a4 {
    base::global::CRntVector<u32> members{0xf};
    u32 field_0x28 = 3;
    UnkEmptyStrId name;  // 0x30
};
static_assert(sizeof(UnkSwarmGroup_l7410a4) == 0x38, "UnkSwarmGroup_l7410a4 placeholder layout");

using UnkSwarmGroups_l7410a4 = base::global::CRntVector<UnkSwarmGroup_l7410a4>;

UnkGroup_fs* fn_71007410a4(UnkArray_fs* array, u32 index) {
    auto* v = reinterpret_cast<UnkSwarmGroups_l7410a4*>(array);
    if (v->grow_on_access && v->count <= index) {
        u32 cap = v->capacity;
        if (cap <= index && v->step != 0)
            cap = (index / v->step + 1) * v->step;
        fn_710065b430(reinterpret_cast<base::global::CRntVector<UnkRedenkiNamedList_ovb0084>*>(v), cap);
        u32 n = index + 1;
        fn_710065b430(reinterpret_cast<base::global::CRntVector<UnkRedenkiNamedList_ovb0084>*>(v), n);
        for (u32 i = v->count; i < n; ++i) {
            new (&v->data[i]) UnkSwarmGroup_l7410a4();
            // the group's name is set last, reading the array again
            v->data[i].name.data = &g_string_pool->empty;
        }
        v->count = n;
    }
    return reinterpret_cast<UnkGroup_fs*>(&v->data[index]);
}
