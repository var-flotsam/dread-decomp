// CFlockingSwarmControllerComponent's unit: the swarm's group at an index, growing the array of groups
// (0x38 bytes: a list of ids, a word and a name) to reach it and value-initialising the new ones.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/CRedenkiSwarmControllerComponent.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkRedenkiNamedList_ovb0084;

struct UnkSwarmGroup_l7410a4 {
    base::global::CRntVector<u32> members{0xf};
    u32 field_0x28 = 3;
    UnkEmptyStrId name;  // 0x30
};
static_assert(sizeof(UnkSwarmGroup_l7410a4) == 0x38, "UnkSwarmGroup_l7410a4 layout");

struct UnkSwarmGroups_l7410a4 {
    UnkSwarmGroup_l7410a4* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;

    void Reserve(u32 n) {
        fn_710065b430(reinterpret_cast<base::global::CRntVector<UnkRedenkiNamedList_ovb0084>*>(this), n);
    }

    // Grows the array to hold `index`, when it is past the end and the array may grow.
    inline void GrowTo(u32 index) {
        if (grow_on_access && count <= index) {
            u32 n = capacity;
            if (n <= index && step != 0)
                n = (index / step + 1) * step;
            Reserve(n);
            Reserve(index + 1);
            for (u32 i = count; i < index + 1; ++i)
                new (&data[i]) UnkSwarmGroup_l7410a4();
            count = index + 1;
        }
    }
};

UnkGroup_fs* fn_71007410a4(UnkArray_fs* array, u32 index) {
    auto* groups = reinterpret_cast<UnkSwarmGroups_l7410a4*>(array);
    groups->GrowTo(index);
    return reinterpret_cast<UnkGroup_fs*>(&groups->data[index]);
}
