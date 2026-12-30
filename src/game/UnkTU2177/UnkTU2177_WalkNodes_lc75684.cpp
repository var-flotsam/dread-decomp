// Unit 2177: walks the open nodes from a given one while they stay on its layer and no nearer hit ends the
// walk, keeping the nodes nearest to and farthest from the search's origin, then adds the farthest (and, off the
// edge, the node where its way meets it) to the path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU2177.h"
#include "game/logic/collision/UnkPolygonHit.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkContact_710012be70 : UnkContactPoint {};

inline bool Differs_lc75684(const f32& a, const f32& b) {
    return a - g_unk_7101647774 > b || a + g_unk_7101647774 < b;
}

inline f32 Square_lc75684(f32 v) {
    return v * v;
}

inline f32 DistSq_lc75684(const CVector2D& a, const CVector2D& b) {
    return Square_lc75684(a.x - b.x) + Square_lc75684(a.y - b.y);
}

void fn_7100c75684(UnkNodeSearch_lc75684* self, UnkNode_lc75684* nearest, UnkNode_lc75684* node,
                   const UnkSegment2D* edge, const CVector2D* goal, f32 limit, f32 distance) {
    f32 layer = node->layer;
    UnkNode_lc75684 farthest = *node;
    UnkContact_710012be70 contact = {};
    UnkSegment2D way(self->origin, node->pos);
    bool hit = fn_710012be70(&way, edge, &contact, false, 1.0f);
    f32 current = distance;
    while (limit >= current) {
        if (!IsNear_lc75684(node->layer, layer, 0.001f))
            break;
        if (hit)
            limit = DistSq_lc75684(UnkNodePoint_lc75684(contact.point), self->origin);
        else
            limit = DistSq_lc75684(*goal, self->origin);
        current = DistSq_lc75684(node->pos, self->origin);
        if (current < distance)
            *nearest = *node;
        else if (current > distance)
            farthest = *node;
        self->open.MarkNext();
        *node = self->open.Next();
        {
            UnkSegment2D next(self->origin, node->pos);
            fn_7100125b44(&way, &next);
        }
        hit = fn_710012be70(&way, edge, &contact, false, 1.0f);
        current = DistSq_lc75684(node->pos, self->origin);
    }

    if (!fn_7100125c64(edge, &farthest.pos, true, 0.001f)) {
        bool found = false;
        UnkNode_lc75684 crossing = fn_7100c74e4c(self, farthest.pos, farthest.owner, true, &found);
        if (crossing.field_0x25) {
            if (!self->path.Contains(crossing))
                self->path.AddOnce(crossing);
        }
    }
    if (Differs_lc75684(nearest->pos.x, farthest.pos.x) || Differs_lc75684(nearest->pos.y, farthest.pos.y)) {
        if (!self->path.Contains(farthest))
            self->path.AddOnce(farthest);
    }
}
