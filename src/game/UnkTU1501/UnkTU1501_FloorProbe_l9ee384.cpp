// Unit 1501 (CSamusMovement's neighbours): probes the collision tree straight down through a point
// for the floor below it, probing again from the hit when it is one of two kinds of object, and gives
// the hit and its height relative to the point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkHit_l9ee384.h"
#include "game/UnkNearestHitQuery.h"
#include "game/UnkTU2510.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkTree;
struct UnkBox;

struct UnkProbeConfig_l9ee384 {
    u8 pad_0x0[0x378];
    u32 mask;
};
struct UnkProbeOwner_l9ee384 {
    u8 pad_0x0[0x30];
    UnkProbeConfig_l9ee384* config;
};

void fn_71009ee384(UnkProbeOwner_l9ee384* self, const CVector3D* pos, UnkHit_l9ee384* out_hit, f32* out_height) {
    *out_height = 0.0f;
    UnkGameManager* gm = g_unk_7101d47310;
    if (!gm->field_0x608)
        return;
    UnkTree* tree = static_cast<UnkTree*>(gm->field_0x608->field_0x820);
    if (!tree)
        return;

    CVector3D start = {pos->x + 0.0f, pos->y + 80.0f, pos->z + 0.0f};
    UnkNearestHitQuery<UnkHit_l9ee384> query(start);
    UnkHitSegment2D segment(CVector2D{start.x, start.y}, CVector2D{pos->x + 0.0f, pos->y + -80.0f});
    if (!fn_7100d5c518(tree, self->config->mask, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
        return;
    *out_hit = query.hit;

    if (out_hit->IsProbedAgain()) {
        query.field_0x50 = false;
        UnkHitSegment2D again(CVector2D{out_hit->point.x + 0.0f, out_hit->point.y + 80.0f},
                              CVector2D{pos->x + 0.0f, pos->y + -80.0f});
        if (fn_7100d5c518(tree, self->config->mask, reinterpret_cast<const UnkBox*>(&again), &query, 2))
            *out_hit = query.hit;
    }
    *out_height = query.hit.point.y - pos->y;
}
