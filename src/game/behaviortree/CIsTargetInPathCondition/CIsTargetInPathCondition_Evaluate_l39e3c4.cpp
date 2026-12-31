// behaviortree::CIsTargetInPathCondition: whether the target has ground below it close to the AI's area,
// unless (when asked) it hangs above the actor and faces the same way.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU108.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkHitRef_l39e3c4 {
    base::RefCounted* ptr;

    UnkHitRef_l39e3c4() : ptr(nullptr) {}
    ~UnkHitRef_l39e3c4() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHit_l39e3c4 {
    UnkHitRef_l39e3c4 object;
    UnkHitRef_l39e3c4 field_0x8;
    s32 id;
    CVector3D point;
    CVector3D field_0x20;
    CVector3D normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l39e3c4()
        : id(-1), point{0.0f, 0.0f, 0.0f}, field_0x20{0.0f, 0.0f, 0.0f}, normal{0.0f, 0.0f, 0.0f}, field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l39e3c4) == 0x48, "UnkHit_l39e3c4 layout");

struct UnkSegmentQuery_l39e3c4 {
    void** vtable;
    UnkHit_l39e3c4 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_l39e3c4(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_l39e3c4() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkSegment_l39e3c4 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSegment_l39e3c4(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkPathAI_l39e3c4;

struct UnkPathAIVtable_l39e3c4 {
    u8 pad_0x0[0x3c8];
    f32 (*get_radius)(UnkPathAI_l39e3c4* self);  // 0x3c8
};

struct UnkPathAI_l39e3c4 {
    const UnkPathAIVtable_l39e3c4* vtable;
    u8 pad_0x8[0x60];
    u8 area[0x8];  // 0x68

    f32 GetRadius() { return vtable->get_radius(this); }
};

struct UnkIsTargetInPath_l39e3c4 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0x18];
    f32 fMaxHeight;                        // 0x38
    f32 fHorizontalExtraDistance;          // 0x3c
    bool bWantsFalseIfTargetHangingAbove;  // 0x40
};

static inline const Matrix44& Transform(const UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const Matrix44*>(actor->field_0x38));
}

bool fn_710039e3c4(UnkIsTargetInPath_l39e3c4* self) {
    UnkPathAI_l39e3c4* ai = static_cast<UnkPathAI_l39e3c4*>(self->actor->field_0x240);
    UnkActor* target = fn_7100d7c990(self->actor);
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
    const bool has_target = target != nullptr;

    bool result = false;
    if (ai && has_target && tree) {
        f32 distance;
        CVector2D from;
        from.y = target->field_0x54;
        from.x = target->field_0x44;
        CVector2D up = {0.0f, 1.0f};
        UnkSegment_l39e3c4 segment(from, from - up * self->fMaxHeight);
        const CVector3D origin = {from.x, from.y, target->field_0x64};
        UnkSegmentQuery_l39e3c4 query(origin);
        if (fn_7100d5c518(tree, 0x80401, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
            const CVector3D offset = {0.0f, 5.0f, 0.0f};
            const CVector3D point = query.hit.point;
            CVector3D above;
            above.x = point.x + offset.x;
            above.y = point.y + offset.y;
            above.z = point.z + offset.z;
            f32 fallback = ai->GetRadius();
            f32 radius = self->fHorizontalExtraDistance > -0.001f ? self->fHorizontalExtraDistance : fallback;
            CVector2D at;
            fn_710007b430(&at, &above);
            result = fn_71001176e8(reinterpret_cast<UnkShakernautArea_b65a4*>(ai->area), &at,
                                   reinterpret_cast<u32*>(&distance), nullptr, 1, radius) &&
                     distance < 100.0f;
        }
    }

    if (self->bWantsFalseIfTargetHangingAbove && has_target && target->field_0x208 &&
        fn_71009e12d0(target->field_0x208) &&
        self->actor->field_0x54 < target->field_0x54) {
        const Matrix44& own = Transform(self->actor);
        CVector3D forward = {own.m[2], own.m[6], own.m[10]};
        const Matrix44& other = Transform(target);
        CVector3D other_forward = {other.m[2], other.m[6], other.m[10]};
        if (Dot(forward, other_forward) > -0.001f)
            return false;
    }
    return result;
}
