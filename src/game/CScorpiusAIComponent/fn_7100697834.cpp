// CScorpiusAIComponent unit: as the range update next to it (the horizontal range at +0x14cf0 from the first
// and last path point, widened by two tunables), then hands the range out through two pointers; always true.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CCharClassScorpiusAIComponent.h"
#include "game/UnkTUProperty.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkXformNode.h"
#include "types.h"


struct UnkScorpiusTunables_l697834 {
    u8 pad_0x0[0x4c];
    f32 field_0x4c;
    f32 field_0x50;
};

struct UnkScorpiusOwner_l697834 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;  // 0x38
};

struct UnkScorpiusAI_l697834 {
    u8 pad_0x0[0x30];
    UnkScorpiusOwner_l697834* owner;  // 0x30
    u8 pad_0x38[0x30];
    base::math::Vector3* points;  // 0x68
    u32 count;  // 0x70
    u8 pad_0x74[0x20];
    u8 flag;  // 0x94
    u8 pad_0x95[0x14cf0 - 0x95];
    f32 range[2];  // 0x14cf0
};

static inline const UnkScorpiusTunables_l697834* Tunables() {
    return reinterpret_cast<const UnkScorpiusTunables_l697834*>(&g_tunable_char_class_scorpius_ai_component);
}

// The index of the point the range ends at: the count, less one while the flag is clear and there are points.
static inline u32 LastPoint(const UnkScorpiusAI_l697834* self) {
    return self->count - ((self->flag == 0) & (self->count != 0));
}

static inline bool EndsAtFirstPoint(const UnkScorpiusAI_l697834* self) {
    return LastPoint(self) == 0;
}

// The range from the first to that last point, widened by the two tunables; kept when they are the same point.
static inline void UpdateRange(UnkScorpiusAI_l697834* self) {
    if (!EndsAtFirstPoint(self)) {
        f32* out = self->range;
        base::math::Vector3 end = self->points[LastPoint(self)];
        base::math::Vector3 start = self->points[0];
        f32 range_end;
        if (fn_710002614c(&self->owner->xform).m[2] > 0.0f) {
            out[0] = start.x + Tunables()->field_0x50;
            range_end = end.x - Tunables()->field_0x4c;
        } else {
            out[0] = end.x - Tunables()->field_0x50;
            range_end = start.x + Tunables()->field_0x4c;
        }
        out[1] = range_end;
    }
}

bool fn_7100697834(UnkScorpiusAI_l697834* self, f32* outStart, f32* outEnd) {
    UpdateRange(self);
    *outStart = self->range[0];
    *outEnd = self->range[1];
    return true;
}
