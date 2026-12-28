// CKraidAIComponent's unit (tools/tu_map.py 921): whether a hit is blocked. With the mouth open (the
// timer at +0x1499c running or the mouth-opened track playing) a hit is blocked when it lies behind
// one node's facing and in front of the other's; otherwise when the part hit is the one with the given
// name. Hits that are not blocked in mode 1 go on to fn_71005feca4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/CCollisionComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAnimationComponent.h"
#include "reflected/CCharClassKraidMouthOpenedTrack.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Matrix44;

extern char g_unk_710164a230[];
extern char g_unk_710164a238[];

struct UnkKraidOwner_l5fea48 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    UnkEntity* model;                  // 0x228
    u8 pad_0x230[0x70];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkHitObject_l5fea48 {
    u8 pad_0x0[0x10];
    void* collider;  // 0x10
};

struct UnkHit_l5fea48 {
    UnkHitObject_l5fea48* object;  // 0x0
    u8 pad_0x8[0xc];
    CVector3D position;  // 0x14
};

struct UnkKraidAI_l5fea48 {
    u8 pad_0x0[0x30];
    UnkKraidOwner_l5fea48* owner;  // 0x30
    u8 pad_0x38[0x1140 - 0x38];
    s32 mode;  // 0x1140
    u8 pad_0x1144[0x1499c - 0x1144];
    f32 mouth_time;  // 0x1499c

    // The matrix of the owner's model node `key` (identity when it has none).
    Matrix44 NodeMatrix(const char* key) {
        Matrix44 m = {};
        m.m[15] = 1.0f;
        m.m[10] = 1.0f;
        m.m[5] = 1.0f;
        m.m[0] = 1.0f;
        fn_71011735e8(owner->model, key, &m, 0);
        return m;
    }
};

struct UnkKraidAI_l5feca4;
bool fn_71005feca4(UnkKraidAI_l5feca4* self, const CVector3D* pos);

static inline CVector3D Translation(const Matrix44& m) {
    return {m.m[3], m.m[7], m.m[11]};
}

// The z axis, flattened to the x-y plane.
static inline CVector3D Facing(const Matrix44& m) {
    return {m.m[2], m.m[6], 0.0f};
}

bool fn_71005fea48(UnkKraidAI_l5fea48* self, UnkHit_l5fea48* hit) {
    u32 blocked;
    if (self->mouth_time != 0.0f ||
        fn_710117b348(self->owner->animation, CCharClassKraidMouthOpenedTrack::refl_GetClass())) {
        Matrix44 front = self->NodeMatrix(g_unk_710164a230);
        Matrix44 back = self->NodeMatrix(g_unk_710164a238);
        const CVector3D from_front = hit->position - Translation(front);
        const f32 behind_front = Dot(-from_front, Facing(front));
        const CVector3D from_back = hit->position - Translation(back);
        const f32 before_back = Dot(from_back, Facing(back));
        blocked = (behind_front > 0.0f) & (before_back > 0.0f);
    } else {
        UnkCollisionContainer* collision = self->owner->collision;
        if (!collision || !hit->object || !hit->object->collider)
            return true;
        CStrId part = *fn_7100864018(collision, hit->object->collider);
        blocked = part.data->Key() == 0x3fdc7cb0960d917dULL;
    }
    bool result = blocked != 0;
    if (blocked == 0 && self->mode == 1)
        result = fn_71005feca4(reinterpret_cast<UnkKraidAI_l5feca4*>(self), &hit->position);
    return result;
}
