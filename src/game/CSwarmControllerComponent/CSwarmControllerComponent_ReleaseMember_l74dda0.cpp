// CSwarmControllerComponent's unit: clears a member's flags and counts down its group's pending count;
// at zero, removes the group if it is active.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CSwarmControllerComponent.h"
#include "types.h"

struct UnkDaivoSwarm_b0012;
struct UnkSwarmController_ovb6;
struct UnkSwarmGroup_ovb6;
struct UnkSwarmMember_b0012;

struct UnkSwarmPendingGroup_l74dda0 {
    u8 pad_0x0[0x24];
    bool active;  // 0x24
    u8 pad_0x25[0xbb];
    u32 pending;  // 0xe0

    // True once nothing is pending (also when nothing was).
    bool Release() {
        if (pending == 0)
            return true;
        return --pending == 0;
    }
};

struct UnkSwarmPendingMember_l74dda0 {
    u8 pad_0x0[0x10];
    UnkSwarmPendingGroup_l74dda0* group;  // 0x10
    u8 pad_0x18[0xc];
    u16 flags;  // 0x24
};

// CLEANUP(steering): barrier: keeps the test of the release result apart from the count's own test
void fn_710074dda0(UnkDaivoSwarm_b0012* self, UnkSwarmMember_b0012* member) {
    UnkSwarmPendingMember_l74dda0* entry = reinterpret_cast<UnkSwarmPendingMember_l74dda0*>(member);
    entry->flags = 0;
    UnkSwarmPendingGroup_l74dda0* group = entry->group;
    u32 done = group->Release();
    // Keeps the compiler from threading the constant result past the test below.
    asm("" : "+r"(done));
    if (done && group->active)
        fn_7100748234(reinterpret_cast<UnkSwarmController_ovb6*>(self),
                      reinterpret_cast<UnkSwarmGroup_ovb6*>(group));
}
