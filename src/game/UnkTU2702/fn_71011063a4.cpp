// Unit 2702 (hint CAIComponent): an AI component's area box: the player's height as both corners'
// depth and, around the owner's position, the owner's half extents. Zero when there is no player or owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2702.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkBox_l1063a4 {
    base::math::Vector3 min;
    base::math::Vector3 max;
};

struct UnkBoundsOwner_l1063a4 {
    u8 pad_0x0[0x388];
    f32 field_0x388;
    f32 field_0x38c;
    u8 pad_0x390[0x4];
    f32 field_0x394;
};

struct UnkBoundsSelf_l1063a4 {
    u8 pad_0x0[0x30];
    UnkBoundsOwner_l1063a4* owner;  // 0x30
};

void fn_71011063a4(UnkBoundsSelf_l1063a4* self, UnkBox_l1063a4* out) {
    out->min = base::math::Vector3(0.0f, 0.0f, 0.0f);
    out->max = base::math::Vector3(0.0f, 0.0f, 0.0f);
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if ((player == nullptr) | (self->owner == nullptr))
        return;
    const f32 z = reinterpret_cast<const base::math::Vector3*>(fn_7100d7c9f4(player))->z;
    base::math::Vector3 center = *reinterpret_cast<const base::math::Vector3*>(fn_7100d7c9f4(reinterpret_cast<UnkPlayer*>(self->owner)));
    center.y += self->owner->field_0x394;
    center.z = z;
    const base::math::Vector3 half(self->owner->field_0x388 * 0.5f, self->owner->field_0x38c * 0.5f, 0.0f);
    out->min = center - half;
    out->max = center + half;
}
