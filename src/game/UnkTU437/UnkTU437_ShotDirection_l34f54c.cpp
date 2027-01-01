// UnkTU437 (tools/tu_map.py unit 437, the CAimComponent unit): the direction a shot leaves in: the fixed one,
// the DC_Shot node's while an orientation track plays, or the aim direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU437.h"
#include "game/UnkTU1501.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

// The x and y of the five aim directions, from straight up to straight down in steps of 45 degrees.
__attribute__((visibility("hidden"))) extern const f32 g_unk_7101649104[5];
__attribute__((visibility("hidden"))) extern const f32 g_unk_7101649118[5];

namespace {

struct UnkShotPlayerState_l34f54c {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkShotPlayer_l34f54c {
    void** vtable;
    u8 pad_0x8[0x2d08 - 0x8];
    UnkShotPlayerState_l34f54c* state;  // 0x2d08

    UnkNavMeshCell* Cell() {
        return reinterpret_cast<UnkNavMeshCell* (*)(UnkShotPlayer_l34f54c*)>(vtable[0x2d0 / 8])(this);
    }
    bool vf_0x3b8() { return reinterpret_cast<bool (*)(UnkShotPlayer_l34f54c*)>(vtable[0x3b8 / 8])(this); }
};

struct UnkShotOwner_l34f54c {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x208 - 0x94];
    UnkShotPlayer_l34f54c* player;  // 0x208
    u8 pad_0x210[0x220 - 0x210];
    UnkAnimationComponent* animation;  // 0x220
    UnkEntity* model;                  // 0x228
};

struct UnkShotAim_l34f54c {
    u8 pad_0x0[0x30];
    UnkShotOwner_l34f54c* owner;  // 0x30
    u8 pad_0x38[0x984 - 0x38];
    Vector3 fixed_direction;   // 0x984
    bool has_fixed_direction;  // 0x990
};

// The record a CCharClassUseDC_ShotOrientationTrack query resolves to.
struct UnkShotOrientation_l34f54c {
    u8 pad_0x0[0x18];
    bool flat;  // 0x18: keep the direction in the xy plane
};

}  // namespace

// Whether the player stands in a navmesh cell that lets it shoot freely while "2mb" plays.
static inline bool InFreeShotCell(UnkShotAim_l34f54c* self) {
    UnkShotPlayer_l34f54c* player = self->owner->player;
    if (!player || !player->state || player->state->kind != 3)
        return false;
    UnkNavMeshCell* cell = player->Cell();
    return cell && fn_71002b005c(cell);
}

// The matrix's first column: where its x axis points.
inline Vector3 XAxis(const base::math::Matrix44& m) {
    return Vector3(m.m[0], m.m[4], m.m[8]);
}

// Divides each component by the vector length plus 0.0001.
static inline void Normalize(Vector3& v) {
    f32 inv = 1.0f / (__builtin_sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    v.x *= inv;
    v.y *= inv;
    v.z *= inv;
}

// The direction for an aim of 1 (up) to 5 (down); any other aim gives straight ahead.
static inline void SetAimDirection(Vector3* out, u32 aim) {
    *out = Vector3(1.0f, 0.0f, 0.0f);
    s32 index = aim - 1;
    if (static_cast<u32>(index) < 5)
        *out = Vector3(g_unk_7101649104[index], g_unk_7101649118[index], 0.0f);
}

// Flips the direction sideways when the owner faces left.
static inline void MirrorWhenFacingLeft(UnkShotAim_l34f54c* self, Vector3* out) {
    if (self->owner->transform.GetAngle().y < 0.0f)
        out->x = -out->x;
}

void fn_710034f54c(void* object, u32 id, UnkBeamVec_ovb0138* dir) {
    UnkShotAim_l34f54c* self = static_cast<UnkShotAim_l34f54c*>(object);
    Vector3* out = reinterpret_cast<Vector3*>(dir);
    UnkAnimationComponent* animation = self->owner->animation;
    UnkShotPlayer_l34f54c* player = self->owner->player;
    UnkTrackQuery query = {fn_7100d34f18(), nullptr, -1.0f};
    if (animation)
        fn_710117b08c(animation, &query);

    static const CStrId s_2mb("2mb", true);
    if (self->has_fixed_direction &&
        CAnimationComponent_IsPlayingActionNameContaining(
            reinterpret_cast<UnkStruct_710117af10*>(animation),
            reinterpret_cast<UnkCls_710117af10**>(const_cast<CStrId*>(&s_2mb)), false) &&
        !InFreeShotCell(self)) {
        if (self->has_fixed_direction)
            *out = self->fixed_direction;
        return;
    }

    if (query.result) {
        base::math::Matrix44 m = {};
        m.m[15] = 1.0f;
        m.m[10] = 1.0f;
        m.m[5] = 1.0f;
        m.m[0] = 1.0f;
        UnkEntity* model = self->owner->model;
        u64 key = GameManagerIdTable().field_0xd58.data->Key();
        if (fn_71011735e8(model, &key, &m, 0)) {
            *out = XAxis(m);
            if (out->z < 1.0f && reinterpret_cast<UnkShotOrientation_l34f54c*>(query.result)->flat) {
                Vector3 flat = *out;
                flat.z = 0.0f;
                Normalize(flat);
                out->x = flat.x;
                out->y = flat.y;
                out->z = flat.z;
            }
        }
        return;
    }

    if (player && fn_71009e12d0(player) && !player->vf_0x3b8()) {
        *out = Vector3(1.0f, 0.0f, 0.0f);
        MirrorWhenFacingLeft(self, out);
    } else {
        SetAimDirection(out, id);
        MirrorWhenFacingLeft(self, out);
    }
}
