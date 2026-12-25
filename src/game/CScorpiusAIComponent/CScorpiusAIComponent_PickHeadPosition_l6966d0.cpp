// CScorpiusAIComponent unit: picks the head's next position (1 to 3) from the last three: one that is missing from
// them, else at random one other than the newest; 2 is left out while a track avoids the medium position. The
// poisonous spit always takes 3.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CScorpiusAIComponent.h"
#include "game/CScorpiusAIComponentLayout.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkAttackComponent.h"
#include "reflected/CCharClassScorpiusAvoidMediumHeadPositionTrack.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkHeadPosition_l6966d0 {
    s32 position;
    UnkHeadPosition_l6966d0* next;  // 0x8
};

// The last positions, newest first.
struct UnkHeadHistory_l6966d0 {
    u8 pad_0x0[0x8];
    u32 count;                      // 0x8
    UnkHeadPosition_l6966d0* head;  // 0x10
};

static inline f32 RandomRange(f32 min, f32 max) {
    return static_cast<f32>((rand() & 0x7fff) * (1.0 / 32767.0)) * (max - min) + min;
}

static inline bool FlipCoin() { return RandomRange(0.0f, 1.0f) < 0.5f; }

// Whether one of the last three positions is `position`.
static inline bool Contains(const UnkHeadPosition_l6966d0* entry, s32 position) {
    for (s32 i = 0; i < 3 && entry; ++i, entry = entry->next) {
        if (entry->position == position)
            return true;
    }
    return false;
}

static inline s32 PickLowOrMedium(bool avoid_medium) {
    bool coin = FlipCoin();
    return avoid_medium || coin ? 1 : 2;
}

static inline s32 PickMediumOrHigh(bool avoid_medium) {
    f32 roll = RandomRange(0.0f, 1.0f);
    bool allow_medium = !avoid_medium;
    return roll < 0.5f && allow_medium ? 2 : 3;
}

static inline s32 PickLowOrHigh() { return FlipCoin() ? 1 : 3; }

s32 fn_71006966d0(CScorpiusAIComponent* self, u8* history_bytes) {
    const UnkHeadHistory_l6966d0* history = reinterpret_cast<const UnkHeadHistory_l6966d0*>(history_bytes);
    if (UnkAttackComponent* attacks = self->entity->field_0x278) {
        ReflectedObject* current = static_cast<ReflectedObject*>(attacks->field_0x1a0);
        if (current && fn_710009d50c(current->refl_GetDynamicClass(), fn_710068aaf4()))
            return 3;
    }
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->entity->field_0x220);
    bool avoid_medium =
        animation && fn_710117b348(animation, CCharClassScorpiusAvoidMediumHeadPositionTrack::refl_GetClass());

    const UnkHeadPosition_l6966d0* newest = history->head;
    if (!newest)
        return PickLowOrMedium(avoid_medium);
    bool low = Contains(newest, 1);
    bool medium = Contains(newest, 2);
    bool high = Contains(newest, 3);
    if (low) {
        if (medium) {
            if (!high)
                return 3;
            if (history->count != 0) {
                switch (newest->position) {
                case 3:
                    return PickLowOrMedium(avoid_medium);
                case 2:
                    return PickLowOrHigh();
                case 1:
                    return PickMediumOrHigh(avoid_medium);
                }
            }
        } else if (!high) {
            return PickMediumOrHigh(avoid_medium);
        } else if (!avoid_medium) {
            return 2;
        }
    } else if (medium) {
        if (!high)
            return PickLowOrHigh();
    } else {
        return PickLowOrMedium(avoid_medium);
    }
    return 1;
}
