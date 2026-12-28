// CHydrogigaAIComponent's unit: the two corners (min, then max) of the box around the owner's position,
// raised by the owner's height offset. The corners' depth is the player's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkGameManager.h"
#include "types.h"

struct UnkPlayer;
struct UnkDropCameraVec3;
UnkPlayer* fn_7100dec788(UnkGameManager*);
const UnkDropCameraVec3* fn_7100d7c9f4(UnkPlayer* player);

struct UnkHydrogigaOwner_l5c042c {
    u8 pad_0x0[0x394];
    f32 field_0x394;
};

struct UnkHydrogigaAI_l5c042c {
    u8 pad_0x0[0x30];
    UnkHydrogigaOwner_l5c042c* owner;
};

struct UnkBoxCorners_l5c042c {
    base::math::Vector3 min;
    base::math::Vector3 max;
};

// Statics of this TU that aren't reconstructed: padding that puts the box's corners at their original
// offsets in the TU's merged globals. The merged block is sorted by size, then by first use: the 12-byte
// one comes before the corners, the 8-byte ones (fn_71005bf13c's two names and their guards are the
// first four) after the corners' guards.
namespace {
alignas(8) char unk_statics_0[0xc];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x8];
alignas(8) char unk_statics_4[0x8];
alignas(8) char unk_statics_5[0x8];
alignas(8) char unk_statics_6[0x8];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 12 bytes of statics just before the box's corners
void refl_UnkStaticsUse_71005c042c(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

inline const base::math::Vector3& PositionOf_l5c042c(void* entity) {
    return *reinterpret_cast<const base::math::Vector3*>(fn_7100d7c9f4(static_cast<UnkPlayer*>(entity)));
}

inline base::math::Vector3 Sum_l5c042c(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

// CLEANUP(steering): padding: the unit's unwritten 60 bytes of statics between the corners' guards and the corners
void fn_71005c042c(UnkHydrogigaAI_l5c042c* self, UnkBoxCorners_l5c042c* out) {
    out->min = base::math::Vector3(0.0f, 0.0f, 0.0f);
    out->max = base::math::Vector3(0.0f, 0.0f, 0.0f);
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    const bool found = player != nullptr;
    const bool owned = self->owner != nullptr;
    if (found & owned) {
        const base::math::Vector3 target = PositionOf_l5c042c(player);
        base::math::Vector3 center = PositionOf_l5c042c(self->owner);
        const f32 height = self->owner->field_0x394;
        static const base::math::Vector3 s_max(200.0f, 60.0f, target.z);
        center.y += height;
        static const base::math::Vector3 s_min(-200.0f, -40.0f, target.z);
        out->min = Sum_l5c042c(center, s_min);
        out->max = Sum_l5c042c(center, s_max);
    }
}

// CLEANUP(steering): padding: the unit's unwritten 48 bytes of statics after the corners' guards
void refl_UnkStaticsUse_71005bf13c(void** out) {
    out[0] = unk_statics_1;
    out[1] = unk_statics_2;
    out[2] = unk_statics_3;
    out[3] = unk_statics_4;
    out[4] = unk_statics_5;
    out[5] = unk_statics_6;
    out[6] = &unk_statics_anchor;
}
