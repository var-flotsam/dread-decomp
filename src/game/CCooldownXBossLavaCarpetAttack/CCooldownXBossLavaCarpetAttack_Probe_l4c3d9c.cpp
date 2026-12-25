// CCooldownXBossLavaCarpetAttack's unit (tools/tu_map.py unit 747): probes the leading edge of the attack's
// box for a floor (a hit whose normal points up) and, when one is found, sets where the carpet started and,
// once that is far enough behind, where it has got to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/spatial/COBox2D.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::spatial::COBox2D;

UnkVec2Result fn_7100110420(const COBox2D* self, u32 index);

struct UnkHitObj_l4c3d9c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
};

struct UnkHitRef_l4c3d9c {
    UnkHitObj_l4c3d9c* ptr;

    UnkHitRef_l4c3d9c() : ptr(nullptr) {}
    ~UnkHitRef_l4c3d9c() {
        if (UnkHitObj_l4c3d9c* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkCollisionHit_l4c3d9c {
    UnkHitRef_l4c3d9c object;
    UnkHitRef_l4c3d9c field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    f32 fraction;  // 0x38
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l4c3d9c()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
};

// The hit query the segment test fills.
struct UnkSegmentQuery_l4c3d9c {
    void** vtable;
    UnkCollisionHit_l4c3d9c hit;
    bool field_0x50;

    UnkSegmentQuery_l4c3d9c() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkSegmentQuery_l4c3d9c() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSegment_l4c3d9c {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSegment_l4c3d9c(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkCarpetStep_l4c3d9c {
    u8 pad_0x0[0x8];
    u32 phase;  // 0x8
};

struct UnkCarpetStepSlot_l4c3d9c {
    UnkCarpetStep_l4c3d9c* step;
};

struct UnkCarpetPattern_l4c3d9c {
    u8 pad_0x0[0x28];
};

UnkCarpetStepSlot_l4c3d9c* fn_71004a8064(UnkCarpetPattern_l4c3d9c* pattern, u32 index);

struct UnkCarpetDef_l4c3d9c {
    u8 pad_0x0[0xec];
    f32 forward;  // 0xec
    u8 pad_0xf0[0x10];
    UnkCarpetPattern_l4c3d9c* patterns;  // 0x100

    UnkCarpetStepSlot_l4c3d9c* StepAt(u32 pattern, u32 step) const { return fn_71004a8064(&patterns[pattern], step); }
};

struct UnkCarpetStretch_l4c3d9c {
    u8 pad_0x0[0x10];
    Vector3 end;  // 0x10
    u8 pad_0x1c[0x14];
};
static_assert(sizeof(UnkCarpetStretch_l4c3d9c) == 0x30, "layout");

struct UnkCarpetStretches_l4c3d9c {
    u32 count;
    // Room for thirty; a stretch is made in place when it is added.
    alignas(UnkCarpetStretch_l4c3d9c) u8 storage[30 * sizeof(UnkCarpetStretch_l4c3d9c)];

    const UnkCarpetStretch_l4c3d9c* Data() const {
        return reinterpret_cast<const UnkCarpetStretch_l4c3d9c*>(storage);
    }
    const UnkCarpetStretch_l4c3d9c& At(u32 index) const { return Data()[index]; }
    const UnkCarpetStretch_l4c3d9c& FromEnd(u32 n) const { return At(count - n); }
};

struct UnkCarpetAttack_l4c3d9c {
    u8 pad_0x0[0x30];
    COBox2D box;      // 0x30
    UnkShape* shape;  // 0x58
    u8 pad_0x60[0x8];
    UnkCarpetDef_l4c3d9c* def;  // 0x68
    u8 pad_0x70[0x28];
    s32 side;  // 0x98
    u8 pad_0x9c[0x124];
    u32 pattern;  // 0x1c0
    u32 step;     // 0x1c4
    u8 pad_0x1c8[0x8];
    UnkCarpetStep_l4c3d9c* current;  // 0x1d0
    UnkCarpetStretches_l4c3d9c stretches;  // 0x1d8
    u8 pad_0x77c[0x784 - 0x77c];
    bool sent;  // 0x784

    // A distance along the way the carpet spreads.
    f32 Along(f32 distance) const { return side == 0 ? distance : -distance; }
};
static_assert(__builtin_offsetof(UnkCarpetAttack_l4c3d9c, stretches) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkCarpetAttack_l4c3d9c, sent) == 0x784, "layout");

// The translation of a transform.
static inline CVector3D Translation(const base::math::Matrix44& m) {
    CVector3D t;
    t.x = m.m[3];
    t.y = m.m[7];
    t.z = m.m[11];
    return t;
}

// Corner `index` of the box, placed at `pos`.
static inline CVector2D Corner(const COBox2D* box, u32 index, const CVector2D& pos) {
    UnkVec2Result c = fn_7100110420(box, index);
    CVector2D r;
    r.x = pos.x + c.x;
    r.y = pos.y + c.y;
    return r;
}

bool fn_71004c3d9c(UnkCarpetAttack_l4c3d9c* self, Vector3* from, f32 min_distance, Vector3* to, bool* started,
                   f32* start_time, f32* last_time, f32 time) {
    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    if (collision) {
        if (UnkTree* tree = static_cast<UnkTree*>(collision->field_0x820)) {
            CVector2D pos;
            CVector3D origin = Translation(fn_7100d36a2c(self->shape));
            fn_710007b430(&pos, &origin);
            CVector2D c0 = Corner(&self->box, 0, pos);
            CVector2D c1 = Corner(&self->box, 1, pos);
            CVector2D c3 = Corner(&self->box, 3, pos);
            CVector2D c2 = Corner(&self->box, 2, pos);

            // The edge that leads on the way the carpet spreads.
            const CVector2D& start = self->side == 0 ? c0 : c3;
            const CVector2D& end = self->side == 0 ? c1 : c2;
            UnkSegmentQuery_l4c3d9c query;
            UnkSegment_l4c3d9c segment(start, end);
            if (fn_7100d5c518(tree, 9, reinterpret_cast<const UnkBox*>(&segment), &query, 2) &&
                query.hit.normal.y >= 0.9f) {
                if (!*started) {
                    *start_time = time;
                    *last_time = time;
                    *started = true;
                    *from = query.hit.point;
                    from->y += 20.0f;
                    if (!self->sent && self->stretches.count >= 2) {
                        // A stretch goes on from the end of the one before.
                        const UnkCarpetStretch_l4c3d9c& previous = self->stretches.FromEnd(2);
                        UnkCarpetStepSlot_l4c3d9c* step = self->def->StepAt(self->pattern, self->step - 2);
                        if (self->current->phase == 4) {
                            f32 offset = self->Along(50.0f);
                            *from = previous.end;
                            from->x = offset + from->x;
                        } else if ((step->step->phase & ~1u) == 2) {
                            *from = previous.end;
                        }
                    }
                    self->sent = false;
                }

                *to = query.hit.point;
                to->x += self->side == 0 ? self->def->forward : -self->def->forward;
                if (fabsf(from->x - to->x) >= min_distance) {
                    f32 ahead = self->Along(min_distance);
                    *to = *from;
                    to->x = ahead + to->x;
                    return true;
                }
            }
        }
    }
    return false;
}
