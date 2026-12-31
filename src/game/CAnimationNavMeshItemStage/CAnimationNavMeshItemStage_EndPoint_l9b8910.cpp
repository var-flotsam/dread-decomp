// CAnimationNavMeshItemStage unit: where the item's animation ends up, in 2D: its motion moved by the
// owner's transform, or the zero point when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU54.h"
#include "game/UnkTimeline.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkAnimationNavMeshItem_ov110;

// The id the animation lookup returns: starts as the pool's empty entry (making the pool if there is
// none yet) and is released like a CStrId.
struct UnkAnimId_ov110 {
    StringPoolEntry* data;

    UnkAnimId_ov110() {
        data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
    }
    ~UnkAnimId_ov110() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
    // Takes a reference to `id`, releasing the one held (CStrId::ReleaseAndTake on a copy).
    void Assign(const CStrId& id) {
        CStrId copy(id);
        reinterpret_cast<CStrId*>(this)->ReleaseAndTake(copy);
    }
};

UnkAnimId_ov110 CAnimationNavMeshItemComponent_GetAnimationId(UnkAnimationNavMeshItem_ov110* self);

struct UnkNavMeshStageOwner_l9b8910 {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
};

UnkAnimationNavMeshItem_ov110* fn_71009b8c78(UnkNavMeshStageOwner_l9b8910* owner);

// The stage's component (CNavMeshItemComponent by reflection), under the two types it is read as.
struct UnkNavMeshItemComponent_l9b8910 {
    u8 pad_0x0[0x30];
    UnkNavMeshStageOwner_l9b8910* owner;  // 0x30
};

struct UnkNavMeshStageComponent_l9b8910 {
    u8 pad_0x0[0x30];
    UnkNavMeshStageOwner_l9b8910* owner;  // 0x30
};

struct UnkNavMeshItemStage_l9b8910 {
    u8 pad_0x0[0x8];
    UnkNavMeshItemComponent_l9b8910* component;  // 0x8

    UnkNavMeshStageComponent_l9b8910* Component() const {
        return reinterpret_cast<UnkNavMeshStageComponent_l9b8910*>(component);
    }
};

// A matrix with its translation cleared.
static inline Matrix44 WithoutTranslation(const Matrix44& m) {
    Matrix44 rotation;
    base::math::CopyMatrix(&rotation, m);
    rotation.m[3] = 0.0f;
    rotation.m[7] = 0.0f;
    rotation.m[11] = 0.0f;
    return rotation;
}

// A 2D point, returned through x8.
struct UnkNavMeshEndPoint_l9b8910 : CVector2D {
    UnkNavMeshEndPoint_l9b8910() {}
    UnkNavMeshEndPoint_l9b8910(const UnkNavMeshEndPoint_l9b8910& o) {
        x = o.x;
        y = o.y;
    }
    void Set(const CVector2D& o) {
        x = o.x;
        y = o.y;
    }
};

// Where the item's animation has moved to, turned as the owner is; returns how many points it wrote (none when
// nothing moves it).
static inline s32 AnimationEnd(UnkNavMeshItemStage_l9b8910* self, CVector2D* out) {
    CVector3D pos = g_unk_710164779c;
    if (!self->component || !self->component->owner)
        return 0;
    CStrId name(g_empty_str_id);
    if (UnkAnimationNavMeshItem_ov110* item = fn_71009b8c78(self->Component()->owner)) {
        UnkAnimId_ov110 id = CAnimationNavMeshItemComponent_GetAnimationId(item);
        name.ReleaseAndTake(reinterpret_cast<CStrId&>(id));
    }
    UnkWeakTarget* target = fn_71007e4924(self->component->owner);
    if (!target)
        return 0;
    u64 key = name.data->Key();
    UnkTimeline* timeline = static_cast<UnkTimeline*>(
        fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(target), reinterpret_cast<void*>(key)));
    if (!timeline)
        return 0;
    UnkAnimationComponent* animation = reinterpret_cast<UnkAnimationComponent*>(target);
    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    // Up to how far the animation has played, or over its whole length.
    if (fn_710117ae38(animation, key, false)) {
        f32 end = fn_7101177ea0(animation, 0xf4061ff25a2163d6ull);
        if (end != 0.0f) {
            UnkMotionTracks* tracks = timeline->tracks;
            UnkFlags_71007142e8 flags(2);
            fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, end);
        }
    } else {
        UnkMotionTracks* tracks = timeline->tracks;
        UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
        fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
    }
    Matrix44 world = WithoutTranslation(fn_710002614c(&self->Component()->owner->transform));
    if (!motion.mode)
        return 0;
    const Matrix44& m = fn_710002614c(reinterpret_cast<const Matrix44*>(&motion.xform));
    pos = CVector3D{m.m[3], m.m[7], m.m[11]};
    base::math::Vector3 moved = TransformPointByMatrixWithPerspectiveDivide(
        reinterpret_cast<const UnkMat4f*>(&world), reinterpret_cast<const base::math::Vector3*>(&pos));
    pos = *reinterpret_cast<const CVector3D*>(&moved);
    fn_710007b430(out, &pos);
    return 1;
}

UnkNavMeshEndPoint_l9b8910 fn_71009b8910(UnkNavMeshItemStage_l9b8910* self) {
    UnkNavMeshEndPoint_l9b8910 end;
    if (AnimationEnd(self, &end) == 0)
        end.Set(g_unk_7101647780);
    return end;
}
