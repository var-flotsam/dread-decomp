// CFlockingSwarmControllerComponent's unit (tools/tu_map.py unit 1158): dispatches on the state at
// +0x390 to one of four virtuals (slots 0x268, 0x278, 0x288, 0x298).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFlockingSwarmSlot.h"

struct UnkFlockingSwarm_b45a2;

void fn_710073d900(UnkFlockingSwarm_b45a2* object) {
    auto* self = reinterpret_cast<UnkFlockingSwarmController*>(object);
    switch (self->mode) {
    case 0:
        CallFlockingSwarmSlot(self, 0x268);
        break;
    case 1:
        CallFlockingSwarmSlot(self, 0x278);
        break;
    case 2:
        CallFlockingSwarmSlot(self, 0x288);
        break;
    case 3:
        CallFlockingSwarmSlot(self, 0x298);
        break;
    }
}
