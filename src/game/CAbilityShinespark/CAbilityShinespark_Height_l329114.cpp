// CAbilityShinespark's unit: probes the ground below the actor, switches the actor's timeline ids as the
// height (+0x398) crosses the tunable's threshold, and aims the bone control at the hit point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkActor.h"
#include "game/UnkActorPosition.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU365.h"
#include "game/UnkTU399.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkXformNode.h"
#include "game/animtree/CAnimTreeControl.h"
#include "game/animtree/CBoneControl.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassApplyDC_ShinesparkLogicTrack.h"
#include "types.h"

using base::math::Vector3;

extern const u64 g_unk_7101648f48;
extern const u64 g_unk_7101648f50;
extern const u64 g_unk_7101648f58;
extern const u64 g_unk_7101648f60;
__attribute__((visibility("hidden"))) extern const u64 g_unk_71726b09b0;

struct UnkShinesparkTunable_l329114 {
    u8 pad_0x0[0x50];
    f32 height_threshold;  // 0x50
    f32 probe_length;      // 0x54
};

struct UnkShinesparkMask_l329114 {
    u8 pad_0x0[0x3c8];
    u32 mask;  // 0x3c8
};

struct UnkShinesparkActor_l329114 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x1f8 - 0x94];
    UnkShinesparkMask_l329114* field_0x1f8;
    u8 pad_0x200[0x20];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkShinesparkActor_l329114, animation) == 0x220, "layout");

struct UnkShinesparkLink_l329114 {
    u8 pad_0x0[0x30];
    UnkShinesparkActor_l329114* actor;
};

struct UnkShinespark_l329114 {
    u8 pad_0x0[0xc0];
    UnkShinesparkLink_l329114* link;
    u8 pad_0xc8[0x398 - 0xc8];
    f32 height;  // 0x398
};

struct UnkHitRef_l329114 {
    WeakHandle* ptr;

    UnkHitRef_l329114() : ptr(nullptr) {}
    ~UnkHitRef_l329114() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkHitVec_l329114 {
    f32 x, y, z;
    UnkHitVec_l329114(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l329114 {
    UnkHitRef_l329114 object;
    UnkHitRef_l329114 field_0x8;
    s32 id;
    UnkHitVec_l329114 point;
    UnkHitVec_l329114 field_0x20;
    UnkHitVec_l329114 normal;
    f32 fraction;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l329114()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
};

struct UnkGroundQuery_l329114 {
    void** vtable;
    UnkCollisionHit_l329114 hit;
    bool found;

    UnkGroundQuery_l329114() {
        vtable = g_unk_7101a23590 + 2;
        found = false;
    }
    ~UnkGroundQuery_l329114() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkPoint_l329114 {
    f32 x;
    f32 y;

    UnkPoint_l329114(const f32& x_, const f32& y_) : x(x_), y(y_) {}
    UnkPoint_l329114(const UnkPoint_l329114& o) : x(o.x), y(o.y) {}
};

struct UnkHitSegment_l329114 {
    UnkPoint_l329114 start;
    UnkPoint_l329114 end;
    UnkPoint_l329114 delta;

    UnkHitSegment_l329114(const UnkPoint_l329114& s, const UnkPoint_l329114& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

static inline void PlayTimeline_l329114(UnkShinesparkActor_l329114* actor, const u64* id) {
    fn_7100d7c828(reinterpret_cast<UnkActor*>(actor), id, false);
}

void fn_7100329114(UnkShinespark_l329114* self) {
    UnkShinesparkActor_l329114* actor = self->link->actor;
    UnkAnimationComponent* animation = actor->animation;
    UnkActorPosition point = fn_7100d7b7a8(reinterpret_cast<UnkActor*>(actor));

    const UnkShinesparkTunable_l329114* tunable = reinterpret_cast<const UnkShinesparkTunable_l329114*>(&g_tunable_ability_shinespark);
    UnkShinesparkMask_l329114* move = actor->field_0x1f8;
    const f32 length = tunable->probe_length;
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    const UnkPoint_l329114 start(actor->transform.m[0][3], actor->transform.m[1][3]);
    const UnkPoint_l329114 end(length * 0.0f + start.x, start.y - length);
    UnkHitSegment_l329114 segment(start, end);
    UnkGroundQuery_l329114 query;
    fn_7100d5c518(tree, move->mask, reinterpret_cast<const UnkBox*>(&segment), &query, 1);

    if (!query.found) {
        if (self->height >= tunable->height_threshold)
            PlayTimeline_l329114(actor, &g_unk_7101648f58);
        else if (self->height >= 0.0f)
            PlayTimeline_l329114(actor, &g_unk_7101648f48);
        self->height = -1.0f;
    } else {
        reinterpret_cast<UnkHitVec_l329114&>(point) = query.hit.point;
        f32 fraction = query.hit.fraction;
        f32 height;
        if (fn_710117b348(animation, CCharClassApplyDC_ShinesparkLogicTrack::refl_GetClass())) {
            height = length * fraction;
            f32 threshold = tunable->height_threshold;
            f32 previous = self->height;
            if (height >= threshold) {
                if (previous < threshold) {
                    if (previous >= 0.0f)
                        PlayTimeline_l329114(actor, &g_unk_7101648f48);
                    PlayTimeline_l329114(actor, &g_unk_7101648f50);
                }
            } else if (previous >= threshold) {
                PlayTimeline_l329114(actor, &g_unk_7101648f58);
                PlayTimeline_l329114(actor, &g_unk_7101648f60);
            } else if (previous < 0.0f) {
                PlayTimeline_l329114(actor, &g_unk_7101648f60);
            }
        } else {
            height = -1.0f;
            if (self->height >= tunable->height_threshold)
                PlayTimeline_l329114(actor, &g_unk_7101648f58);
            else if (self->height >= 0.0f)
                PlayTimeline_l329114(actor, &g_unk_7101648f48);
        }
        self->height = height;
    }

    base::reflection::ReflectedObject* entry =
        reinterpret_cast<base::reflection::ReflectedObject*>(fn_71002d57ac(animation->field_0x40, &g_unk_71726b09b0));
    if (entry && !fn_710009d50c(entry->refl_GetDynamicClass(), fn_71002e2544()))
        entry = nullptr;
    fn_71002d60c4(reinterpret_cast<UnkLegNode*>(entry), 1.0f);
    base::math::Matrix44 target =
        fn_71000793c0(reinterpret_cast<const Vector3&>(point), actor->transform.GetAngle());
    fn_71002e28d0(reinterpret_cast<char*>(entry), reinterpret_cast<char*>(&target));
}
