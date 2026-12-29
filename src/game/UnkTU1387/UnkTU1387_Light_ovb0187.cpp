// Unit 1387 (tools/tu_map.py, no name hint): points the light reached through the owner's +0x138 and +0x78
// (as fn_71008e966c in src/game/UnkTU1386/UnkTU1386_Light_ovb0187.cpp) from one position to another: the unit
// direction from `from` to `to` (unchanged when it has no length) into its vector at +0x30, dirty flag
// (+0x1b8), then updates the +0x138 object (fn_71001bdc3c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkTU251.h"
#include "game/UnkTU290.h"
#include "game/UnkSceneLight_0x140.h"
#include "types.h"

struct UnkLightSelf_b0187j {
    u8 pad_0x0[0x120];
    UnkSceneLight_0x140* owner;  // 0x120
};

void fn_71008ea140(UnkLightSelf_b0187j* self, const f32* from, const f32* to) {
    fn_710020ca64(reinterpret_cast<UnkMatrixNode*>(&self->owner->field_0x20),
                  reinterpret_cast<const base::math::Vector3*>(from));
    f32 dx = to[0] - from[0];
    f32 dy = to[1] - from[1];
    f32 dz = to[2] - from[2];
    f32 lengthSq = dx * dx + dy * dy + dz * dz;
    if (sqrtf(lengthSq) > 0.0f) {
        f32 inv = 1.0f / (sqrtf(lengthSq) + 0.0001f);
        dx *= inv;
        dy *= inv;
        dz *= inv;
    }
    UnkSceneLightHolder* holder = self->owner->field_0x138;
    UnkSceneLightSource* light = holder->field_0x78;
    light->field_0x30.x = dx;
    light->field_0x30.y = dy;
    light->field_0x30.z = dz;
    light->field_0x1b8 = true;
    fn_71001bdc3c(holder);
}
