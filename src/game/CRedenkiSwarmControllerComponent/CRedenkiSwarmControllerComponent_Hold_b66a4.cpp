// CRedenkiSwarmControllerComponent's unit (tools/tu_map.py): an update step. Takes the position
// fn_710064fef8 answers and the area the component's vf_0x1b8 (mode +0x390 set) or vf_0x1b0 gives;
// while the area contains the position in 2D (its vf_0x50), the time in the area (+0x56c) grows by
// `dt`, else it is cleared; then the base step fn_7100741aa8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/CRedenkiSwarmControllerComponent.h"
#include "game/UnkSwarmArea_b66a4.h"
#include "game/UnkSwarmHold_b66a4.h"
#include "game/UnkVec3Result.h"
#include "types.h"

void fn_710064fe44(UnkSwarmHold_b66a4* self, f32 dt) {
    base::math::CVector2D pos2;
    UnkVec3Result pos = fn_710064fef8(self);
    UnkSwarmArea_b66a4* area = self->mode ? self->Area(0x1b8) : self->Area(0x1b0);
    if (area) {
        fn_710007b430(&pos2, reinterpret_cast<const base::math::CVector3D*>(&pos));
        if (area->Contains(&pos2)) {
            self->area_time += dt;
            fn_7100741aa8(self, dt);
            return;
        }
    }
    self->area_time = 0.0f;
    fn_7100741aa8(self, dt);
}
