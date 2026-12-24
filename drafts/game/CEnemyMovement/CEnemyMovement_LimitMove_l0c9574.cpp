// CEnemyMovement unit: limits a move from `from` to `to`, stopping at the path's ends, at the
// player's collision or where the navigation's rule says.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CLifeComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkAIComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU365.h"
#include "reflected/CCharClassIgnoreCantFallTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPlayerMovementCache;
base::math::Vector3 fn_71010fc154(base::reflection::ReflectedObject* component);
base::math::Vector3 fn_71010fc1f4(base::reflection::ReflectedObject* component);
struct UnkLayered_58e24;
struct UnkBox_58e24;
bool fn_7100d58e24(UnkLayered_58e24* obj, const UnkBox_58e24* box, void* arg, u32 flags);

// The path's settings: whether the end may be passed, and the margin kept from it.
struct UnkPathSettings_l0c9574 {
    u8 pad_0x0[0xb0];
    bool open_ends;  // 0xb0
    f32 margin;      // 0xb4
};

// The owner's path component: its point count and whether it closes on itself.
struct UnkPath_l0c9574 {
    u8 pad_0x0[0x70];
    u32 count;  // 0x70
    u8 pad_0x74[0x20];
    u8 closed;  // 0x94
    u8 pad_0x95[0x1610 - 0x95];
    UnkPathSettings_l0c9574* settings;  // 0x1610

    bool HasSegment() const {
        u32 n = count;
        bool open = closed == 0;
        return n != ((n != 0) & open);
    }
};

struct UnkEnemyOwner_l0c9574 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkPath_l0c9574* path;  // 0x240
};

struct UnkEnemyMovement_l0c9574 {
    u8 pad_0x0[0x30];
    UnkEnemyOwner_l0c9574* owner;  // 0x30
    u8 pad_0x38[0x6fc - 0x38];
    bool limited;  // 0x6fc
};

struct UnkPlayer_l0c9574 {
    u8 pad_0x0[0x1b8];
    void* life;  // 0x1b8
    u8 pad_0x1c0[0x40];
    UnkPlayerMovementCache* movement;  // 0x200
};

// The navigation's rule for a move: may change the target and says whether it was left alone.
struct UnkMoveRule_l0c9574 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual bool Adjust(const CVector3D* from, const CVector3D* to, CVector3D* target);  // vf_0x58
};
struct UnkMoveRuleSlot_l0c9574 {
    u8 pad_0x0[0x10];
    UnkMoveRule_l0c9574* rule;  // 0x10
};

// What the collision queries call back into: the closest hit so far, and whether there is one.
struct UnkHitQuery_l0c9574 {
    void** vtable;
    UnkHit_ld5b268 hit;
    bool found;       // 0x50
    u32 field_0x54;

    UnkHitQuery_l0c9574() : vtable(g_unk_7101a20ed8 + 2), found(false) {}
    ~UnkHitQuery_l0c9574() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment query's: with the segment's origin.
struct UnkSegmentQuery_l0c9574 : UnkHitQuery_l0c9574 {
    base::math::Vector3 origin;  // 0x58
    u64 field_0x68;

    explicit UnkSegmentQuery_l0c9574(const base::math::Vector3& o) : origin(o), field_0x68(0) {
        vtable = g_unk_7101a20fa8 + 2;
    }
};
static_assert(sizeof(UnkSegmentQuery_l0c9574) == 0x70, "layout");

// The segment probed: its two ends and the vector between them.
struct UnkHitSegment_l0c9574 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l0c9574(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

static inline void Assign(CVector3D& to, const CVector3D& from) {
    to.x = from.x;
    to.y = from.y;
    to.z = from.z;
}

static inline bool IgnoresCantFallTrack(UnkEnemyOwner_l0c9574* owner) {
    UnkAnimationComponent* animation = owner->animation;
    return animation && fn_710117b348(animation, CCharClassIgnoreCantFallTrack::refl_GetClass());
}

static inline base::reflection::ReflectedObject* AsComponent(UnkPath_l0c9574* path) {
    return reinterpret_cast<base::reflection::ReflectedObject*>(path);
}

// Stops `target` at the path's end when the move passes it; whether it did.
static inline bool StopAtPathEnd(UnkEnemyMovement_l0c9574* self, const CVector3D* from, const CVector3D* to,
                                 CVector3D& target) {
    if (IgnoresCantFallTrack(self->owner))
        return false;
    UnkPath_l0c9574* path = self->owner->path;
    if (!path || !path->settings || path->settings->open_ends ||
        fn_71010d0e38(reinterpret_cast<UnkMovement_71010d0e38*>(self)) || !path->HasSegment())
        return false;
    UnkPath_l0c9574* current = self->owner->path;
    f32 margin = 0.0f;
    if (current && current->settings)
        margin = current->settings->margin;
    f32 dx = to->x - from->x;
    if (dx > 0) {
        base::math::Vector3 end = fn_71010fc154(AsComponent(current));
        end.x = margin + end.x;
        if (to->x > end.x) {
            if (to->x > from->x)
                Assign(target, *from);
            else
                Assign(target, *to);
            return true;
        }
    } else if (dx < 0) {
        base::math::Vector3 start = fn_71010fc1f4(AsComponent(current));
        start.x = start.x - margin;
        if (to->x < start.x) {
            if (to->x < from->x)
                Assign(target, *from);
            else
                Assign(target, *to);
            return true;
        }
    }
    return false;
}


bool fn_71010c9574(UnkEnemyMovement_l0c9574* self, const CVector3D* from, const CVector3D* to, CVector3D* out) {
    if (!self->limited)
        return true;
    CVector3D target;
    Assign(target, *to);

    bool unchanged = false;
    if (!StopAtPathEnd(self, from, to, target)) {
        // Move the target back to where the player's collision cuts the move from `from`.
        UnkPlayer_l0c9574* player = reinterpret_cast<UnkPlayer_l0c9574*>(fn_7100dec788(g_unk_7101d47310));
        if (player && player->life && !fn_7101161088(player->life) && player->movement) {
            if (void* body = fn_71010d7a6c(player->movement)) {
                CVector2D wanted = {target.x, target.y};
                CVector2D start;
                fn_710007b430(&start, from);
                CVector2D end;
                fn_710007b430(&end, &target);
                UnkSegment2D line(start, end);
                UnkHitSegment_l0c9574 segment(start, end);
                UnkSegmentQuery_l0c9574 query(base::math::Vector3(start.x, start.y, 0.0f));
                if (fn_7100d58e24(static_cast<UnkLayered_58e24*>(body),
                                  reinterpret_cast<const UnkBox_58e24*>(&segment), &query, 2)) {
                    if (query.found)
                        Assign(target, CVector3D{query.hit.point.x, query.hit.point.y, from->z});
                    else
                        Assign(target, CVector3D{wanted.x, wanted.y, from->z});
                }
            }
        }
        unchanged = true;
        if (UnkPath_l0c9574* path = self->owner->path) {
            if (UnkNavigation* navigation = fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(path))) {
                UnkMoveRuleSlot_l0c9574* slot = *static_cast<UnkMoveRuleSlot_l0c9574**>(navigation->field_0xb0);
                if (slot && slot->rule)
                    unchanged = slot->rule->Adjust(from, to, &target);
            }
        }
    }
    Assign(*out, target);
    return unchanged;
}
