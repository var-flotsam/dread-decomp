// CSwarmControllerComponent's unit: sets the delay kept for a group index in the controller's list of
// (index, delay) pairs, adding the pair when the index is not there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <utility>

#include "base/global/CRntVector.h"
#include "game/CSwarmControllerComponent.h"
#include "types.h"

using UnkSwarmDelay_l74bdd4 = std::pair<u32, f32>;

struct UnkSwarmComponent_l74bdd4 {
    u8 pad_0x0[0x168];
    base::global::CRntVector<UnkSwarmDelay_l74bdd4> delays;  // 0x168
};
static_assert(__builtin_offsetof(UnkSwarmComponent_l74bdd4, delays) == 0x168, "layout");

// The pair of the index, or the end of the list.
static inline UnkSwarmDelay_l74bdd4* Find(base::global::CRntVector<UnkSwarmDelay_l74bdd4>& delays, u32 index) {
    UnkSwarmDelay_l74bdd4* end = delays.end();
    for (UnkSwarmDelay_l74bdd4* it = delays.begin(); it != end; ++it)
        if (it->first == index)
            return it;
    return end;
}

void fn_710074bdd4(UnkSwarmController_A5_b68* controller, u32 index, f32 delay) {
    auto& delays = reinterpret_cast<UnkSwarmComponent_l74bdd4*>(controller)->delays;
    UnkSwarmDelay_l74bdd4* found = Find(delays, index);
    if (found != delays.end()) {
        found->second = delay;
        return;
    }
    delays.PushBackCopy(std::make_pair(index, delay));
}
