// CAnimationNavMeshItemStage unit: where the item's animation ends up, in 2D: its motion moved by the
// owner's transform, or the zero point when there is none. Names and layouts are placeholders.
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

struct UnkNavMeshStageObject_l9b8910 {
    u8 pad_0x0[0x30];
    UnkNavMeshStageOwner_l9b8910* owner;  // 0x30
};

struct UnkNavMeshItemStage_l9b8910 {
    u8 pad_0x0[0x8];
    UnkNavMeshStageObject_l9b8910* object;  // 0x8
};

// A transform's rotation rows with no translation part, then its translation row.
struct UnkNavMeshMatrix_l9b8910 {
    f32 m[16];

    explicit UnkNavMeshMatrix_l9b8910(const Matrix44& src) {
        m[0] = src.m[0];
        m[1] = src.m[1];
        m[2] = src.m[2];
        m[3] = 0.0f;
        m[4] = src.m[4];
        m[5] = src.m[5];
        m[6] = src.m[6];
        m[7] = 0.0f;
        m[8] = src.m[8];
        m[9] = src.m[9];
        m[10] = src.m[10];
        m[11] = 0.0f;
        m[12] = src.m[12];
        m[13] = src.m[13];
        m[14] = src.m[14];
        m[15] = src.m[15];
    }
};

// A 2D point, returned through x8.
struct UnkNavMeshEndPoint_l9b8910 : CVector2D {
    explicit UnkNavMeshEndPoint_l9b8910(const CVector3D& v) { fn_710007b430(this, &v); }
    explicit UnkNavMeshEndPoint_l9b8910(const CVector2D& o) {
        x = o.x;
        y = o.y;
    }
    UnkNavMeshEndPoint_l9b8910(const UnkNavMeshEndPoint_l9b8910& o) {
        x = o.x;
        y = o.y;
    }
};

UnkNavMeshEndPoint_l9b8910 fn_71009b8910(UnkNavMeshItemStage_l9b8910* self) {
    CVector3D pos = g_unk_710164779c;
    UnkNavMeshStageObject_l9b8910*& object = self->object;
    if (object && object->owner) {
        CStrId name(g_empty_str_id);
        if (UnkAnimationNavMeshItem_ov110* item = fn_71009b8c78(object->owner)) {
            UnkAnimId_ov110 id = CAnimationNavMeshItemComponent_GetAnimationId(item);
            name.ReleaseAndTake(reinterpret_cast<CStrId&>(id));
        }
        if (UnkWeakTarget* target = fn_71007e4924(object->owner)) {
            u64 key = name.data->Key();
            UnkTimeline* timeline = static_cast<UnkTimeline*>(
                fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(target), reinterpret_cast<void*>(key)));
            if (timeline) {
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
                UnkNavMeshMatrix_l9b8910 world(fn_710002614c(&object->owner->transform));
                if (motion.mode) {
                    const Matrix44& m = fn_710002614c(reinterpret_cast<const Matrix44*>(&motion.xform));
                    pos = CVector3D{m.m[3], m.m[7], m.m[11]};
                    base::math::Vector3 moved = TransformPointByMatrixWithPerspectiveDivide(
                        reinterpret_cast<const UnkMat4f*>(&world), reinterpret_cast<const base::math::Vector3*>(&pos));
                    pos = *reinterpret_cast<const CVector3D*>(&moved);
                    return UnkNavMeshEndPoint_l9b8910(pos);
                }
            }
        }
    }
    return UnkNavMeshEndPoint_l9b8910(g_unk_7101647780);
}
