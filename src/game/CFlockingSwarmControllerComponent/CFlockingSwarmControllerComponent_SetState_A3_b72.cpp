// CFlockingSwarmControllerComponent unit (tools/tu_map.py, the name from reflection): fn_710073f7bc changes
// the state at +0x390. Leaving state 3 calls vf_0x2a0 first; entering states 0-3 calls vf_0x260, vf_0x270,
// vf_0x280 or vf_0x290.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/UnkFlockingSwarmSlot.h"
#include "types.h"

struct UnkFlockingSwarm_A3_b72;

void fn_710073f7bc(UnkFlockingSwarm_A3_b72* object, s32 state) {
    auto* self = reinterpret_cast<UnkFlockingSwarmController*>(object);
    if (self->mode == state)
        return;
    if (self->mode == 3)
        CallFlockingSwarmSlot(self, 0x2a0);
    self->mode = state;
    switch (state) {
    case 0:
        CallFlockingSwarmSlot(self, 0x260);
        break;
    case 1:
        CallFlockingSwarmSlot(self, 0x270);
        break;
    case 2:
        CallFlockingSwarmSlot(self, 0x280);
        break;
    case 3:
        CallFlockingSwarmSlot(self, 0x290);
        break;
    }
}
