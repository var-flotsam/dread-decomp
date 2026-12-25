// The CDropComponent unit: picks one of six drop kinds at random by weight, counts the pick against
// its limit and returns it, or null.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "types.h"

struct UnkDropKind_l7c5754 {
    u8 pad_0x0[0x484];
    f32 weight;
};

struct UnkDropKinds_l7c5754 {
    UnkDropKind_l7c5754* kinds[6];
};

struct UnkDropLimits_l7c5754 {
    u32 max[6];
    u32 count[6];
};

static inline CGameBBPropID& Qid_l7c5754(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid;
}

static inline f32 RandomRange(f32 min, f32 max) {
    f32 t = (rand() & 0x7fff) * (1.0 / 32767.0);
    return min + (max - min) * t;
}

static inline bool IsNearZero(f32 v) { return v - 1e-05f <= 0.0f && v + 1e-05f >= 0.0f; }

// Takes the kind's weight off `left`; picks and counts it when that uses up `left` and it is under its limit.
static inline bool TryPick(const UnkDropKinds_l7c5754* self, UnkDropLimits_l7c5754* limits, s32 i, f32& left,
                           bool ignore_limits) {
    f32 weight = self->kinds[i]->weight;
    if (weight > 0.0f) {
        left -= weight;
        if ((ignore_limits || limits->count[i] < limits->max[i]) && (left < 0.0f || IsNearZero(left))) {
            limits->count[i]++;
            return true;
        }
    }
    return false;
}

UnkDropKind_l7c5754* fn_71007c5754(UnkDropKinds_l7c5754* self, UnkInventory* inventory, UnkDropLimits_l7c5754* limits,
                                   bool ignore_limits) {
    f32 total = self->kinds[0]->weight + self->kinds[1]->weight + self->kinds[2]->weight + self->kinds[3]->weight +
                self->kinds[4]->weight + self->kinds[5]->weight;
    f32 left = RandomRange(0.0f, total);
    if (TryPick(self, limits, 0, left, ignore_limits))
        return self->kinds[0];
    if (TryPick(self, limits, 1, left, ignore_limits))
        return self->kinds[1];
    if (TryPick(self, limits, 2, left, ignore_limits))
        return self->kinds[2];
    if (TryPick(self, limits, 3, left, ignore_limits))
        return self->kinds[3];
    // The last two kinds only with power bombs.
    if (!fn_71011428bc(inventory, Qid_l7c5754(g_unk_717275a818)))
        return nullptr;
    if (TryPick(self, limits, 4, left, ignore_limits))
        return self->kinds[4];
    if (TryPick(self, limits, 5, left, ignore_limits))
        return self->kinds[5];
    return nullptr;
}
