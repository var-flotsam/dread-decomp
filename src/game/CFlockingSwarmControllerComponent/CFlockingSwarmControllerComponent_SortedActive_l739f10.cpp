// CFlockingSwarmControllerComponent unit: the swarm's active members (0x148 bytes each), nearest the
// player first (fn_7100739e4c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "types.h"

struct UnkObj_710072a110;

bool fn_7100739e4c(UnkObj_710072a110* a, UnkObj_710072a110* b);

// std::sort of a list of object pointers (defined as an alias in fn_7100742750.cpp).
extern "C" void fn_7100742750();
using NearerMember_l739f10 = bool (*)(UnkObj_710072a110* a, UnkObj_710072a110* b);
using SortMembers_l739f10 = void (*)(UnkObj_710072a110** first, UnkObj_710072a110** last,
                                     NearerMember_l739f10* nearer);

struct UnkSwarmMember_l739f10 {
    u8 pad_0x0[0x24];
    bool active;  // +0x24
    u8 pad_0x25[0x123];
};
static_assert(sizeof(UnkSwarmMember_l739f10) == 0x148, "UnkSwarmMember_l739f10 placeholder layout");

struct UnkSwarmMembers_l739f10 {
    u8 pad_0x0[0x50];
    UnkSwarmMember_l739f10* data;
    u8 pad_0x58[0xb8];
    s32 count;  // +0x110

    // Finds member `i`; false when there is none.
    bool Get(s64 i, UnkSwarmMember_l739f10*& member) {
        if (i >= count)
            return false;
        if (!data)
            return false;
        member = &data[i];
        return true;
    }
};

struct UnkSwarmMembersOwner_l739f10 {
    u8 pad_0x0[0x10];
    UnkSwarmMembers_l739f10* members;
};

struct UnkSwarm_l739f10 {
    u8 pad_0x0[0xe8];
    UnkSwarmMembersOwner_l739f10* field_0xe8;

    UnkSwarmMembers_l739f10* Members() { return field_0xe8->members; }
};

// Sorts the list with `nearer`.
static inline void SortMembers(UnkObj_710072a110** first, UnkObj_710072a110** last, NearerMember_l739f10 nearer) {
    reinterpret_cast<SortMembers_l739f10>(fn_7100742750)(first, last, &nearer);
}

base::global::CRntVector<UnkObj_710072a110*> fn_7100739f10(UnkSwarmUpdate_b65a4* update) {
    auto* self = reinterpret_cast<UnkSwarm_l739f10*>(update);
    base::global::CRntVector<UnkObj_710072a110*> result(0xf);
    result.Reserve(self->Members()->count);
    for (s32 i = 0; i < self->Members()->count; ++i) {
        UnkSwarmMember_l739f10* member;
        if (self->Members()->Get(i, member) && member->active)
            result.PushBackCopy(reinterpret_cast<UnkObj_710072a110*>(member));
    }
    SortMembers(result.begin(), result.end(), fn_7100739e4c);
    return result;
}
