// Unit 2573 of tools/tu_map.py: a shot's impact on a surface. Records where and along which normal it hit,
// scatters one shard, starts the explosion effect and tells the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdlib.h>

#include "base/color/CColor4F.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/Vector3.h"
#include "game/CAbilityEnergyWave.h"
#include "game/UnkIceShard_ovb0122.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2550.h"
#include "types.h"

using base::math::CVector3D;
using base::math::CVector4D;
using base::math::UnkVector4D;
using base::math::Vector3;

struct UnkShotManager_ed64dc;
void CShotManager_StartExplosionEffect(UnkShotManager_ed64dc* self, const void* a, const void* b, u32, u32 type, u32, u32 variant);

typedef void (*StartExplosionEffectFn_lece7fc)(UnkShotManager_ed64dc* self, const Vector3* pos, const Vector3* rotation,
                                               const Vector3* scale, u32 type, u32, u32 variant);

struct UnkImpactHit_lece7fc {
    u8 pad_0x0[0x14];
    Vector3 pos;       // 0x14
    u8 pad_0x20[0xc];
    CVector3D normal;  // 0x2c
};

struct UnkImpactShot_lece7fc;

struct UnkImpactOwner_lece7fc;
struct UnkImpactOwnerVtbl_lece7fc {
    void* pad_0x0[0x158 / 8];
    void (*OnImpact)(UnkImpactOwner_lece7fc* self, u32 flags, const Vector3* pos, u32 arg, UnkImpactShot_lece7fc* shot);  // 0x158
};

struct UnkImpactOwner_lece7fc {
    UnkImpactOwnerVtbl_lece7fc* vtbl;
    u8 pad_0x8[0x1854 - 0x8];
    base::color::CColor4F color;  // 0x1854
};

struct UnkImpactRef_lece7fc {
    u8 pad_0x0[0x10];
    UnkImpactOwner_lece7fc* owner;  // 0x10
};

struct UnkImpactBody_lece7fc {
    u8 pad_0x0[0x10c];
    f32 vel_x;  // 0x10c
    f32 pad_0x110;
    f32 vel_z;  // 0x114
    u8 pad_0x118[0x18c - 0x118];
    CVector3D pos;  // 0x18c
};

struct UnkImpactInner_lece7fc {
    u8 pad_0x0[0x1f0];
    UnkImpactBody_lece7fc* body;  // 0x1f0
};

struct UnkImpactRef2_lece7fc {
    u8 pad_0x0[0x10];
    UnkImpactInner_lece7fc* inner;  // 0x10
};

struct UnkImpactShot_lece7fc {
    u8 pad_0x0[0x8];
    u32 field_0x8;
    s32 field_0xc;
    u8 pad_0x10[0x10];
    u32 flags;  // 0x20
    u8 pad_0x24[0x14];
    s32 field_0x38;
    Vector3 pos;       // 0x3c
    CVector3D normal;  // 0x48
    f32 field_0x54;
    f32 field_0x58;
    f32 field_0x5c;
    f32 field_0x60;
    u32 field_0x64;
    UnkImpactRef_lece7fc* owner;    // 0x68
    UnkImpactRef2_lece7fc* source;  // 0x70
    u8 pad_0x78[0xd0 - 0x78];
    Vector3 cur;   // 0xd0
    Vector3 prev;  // 0xdc
    u8 pad_0xe8[0x28c - 0xe8];
    bool done;  // 0x28c
};

static inline f32 Random01_lece7fc() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 RandomRange_lece7fc(f32 lo, f32 hi) {
    return Random01_lece7fc() * (hi - lo) + lo;
}

static inline UnkGameObject_0x150* Shards_lece7fc() {
    if (!g_unk_7101d47370) {
        UnkGameObject_0x150* p = static_cast<UnkGameObject_0x150*>(AllocateObject(0x150, 0x3f));
        fn_7100dde0c8(p);
        g_unk_7101d47370 = p;
    }
    return g_unk_7101d47370;
}

// Where the effect starts, in a 16-byte vector.
struct UnkEffectPoint_lece7fc {
    Vector3 pos;
    f32 w;  // not set
};

static inline f32 Clamp01_lece7fc(f32 v) {
    return v <= 0.0f ? 0.0f : (v >= 1.0f ? 1.0f : v);
}

static inline f32 Dot_lece7fc(f32 ax, f32 ay, f32 az, f32 bx, f32 by, f32 bz) {
    const f32 xy = ax * bx + ay * by;
    return az * bz + xy;
}

void fn_7100ece7fc(UnkImpactShot_lece7fc* self, const UnkImpactHit_lece7fc* hit, u32 arg) {
    if (self->done)
        return;
    u32 flags = self->flags;
    if ((flags & 0x8001400) == 0x1400)
        return;

    Vector3 pos = hit->pos;
    const f32 nx = hit->normal.x;
    const f32 ny = hit->normal.y;
    f32 up = nx * 0.0f + ny;
    const f32 nz = hit->normal.z;
    up += nz * 0.0f;
    // On a floor-like surface, push the point along the source body's horizontal motion, scaled down with
    // its distance, keeping only the part across the normal.
    if (fabsf(up) > 0.7f && self->source && self->source->inner &&
        self->source->inner->body) {
        const UnkImpactBody_lece7fc* body = self->source->inner->body;
        const CVector3D from = body->pos;
        const f32 vel_x = body->vel_x;
        const f32 vel_z = body->vel_z;
        const f32 dx = from.x - pos.x;
        const f32 dy = from.y - pos.y;
        const f32 dz = from.z - pos.z;
        const f32 dist_sq = dx * dx + dy * dy + dz * dz;
        const f32 k = Clamp01_lece7fc(dist_sq / -10000.0f + 1.0f);
        f32 px = vel_x * 0.1f;
        f32 pz = vel_z * 0.1f;
        px *= k;
        f32 py = k * 0.0f;
        pz *= k;
        const f32 len_sq = Dot_lece7fc(px, py, pz, px, py, pz);
        if (len_sq > 1.0f) {
            const f32 d = Dot_lece7fc(nx, ny, nz, px, py, pz) / len_sq;
            px -= px * d;
            py -= py * d;
            pz -= pz * d;
            pos.x = px + pos.x;
            pos.y = py + pos.y;
            pos.z = pz + pos.z;
        }
    }

    self->field_0x38 = -1;
    self->pos = pos;
    self->normal.x = nx;
    self->normal.y = ny;
    self->normal.z = nz;
    self->field_0x54 = 0.0f;
    self->field_0x58 = 0.0f;
    self->field_0x5c = 0.0f;
    self->field_0x60 = 0.0f;
    self->field_0x64 = 40;
    if (!(flags & 0x1000)) {
        self->prev = self->cur;
        self->cur = pos;
    }

    f32 size = RandomRange_lece7fc(50.0f, 80.0f);
    if (self->flags == 0x400)
        size *= 1.3f;
    Vector3 rotation;
    Vector3 scale;
    UnkIceShard_ovb0122 shard = {};
    shard.angle = Random01_lece7fc() * 6.28f;
    // The shard keeps its direction as the vector's raw words.
    const auto& dir = reinterpret_cast<const UnkIceVec3_ovb0122&>(hit->normal);
    shard.dir.x = dir.x;
    shard.dir.y = dir.y;
    shard.dir.z = dir.z;
    shard.pos_x = pos.x;
    shard.pos_y = pos.y;
    shard.pos_z = RandomRange_lece7fc(0.0f, 15.0f) + pos.z;
    shard.size_a = size;
    shard.size_b = size;
    shard.field_0x24 = 30.0f;
    shard.field_0x4c = 2.5f;
    UnkImpactOwner_lece7fc* owner = self->owner ? self->owner->owner : nullptr;
    {
        UnkVector4D color = fn_7100030878(&owner->color);
        fn_710007b518(reinterpret_cast<CVector4D*>(&shard.field_0x28), &color);
    }
    shard.field_0x38 = 1.0f;
    shard.field_0x3c = 1.0f;
    shard.field_0x40 = 1.0f;
    shard.field_0x44 = 1.0f;
    fn_7100dde3e4(Shards_lece7fc(), &shard);

    f32 angle = atan2f(self->normal.y, self->normal.x);
    u32 variant = self->field_0xc == 1;
    if (self->flags & 0x8000000)
        variant = 2;
    auto* manager = static_cast<UnkShotManager_ed64dc*>(g_unk_71726af0b0);
    UnkEffectPoint_lece7fc at;
    at.pos = self->pos;
    rotation.x = 0.0f;
    rotation.y = 0.0f;
    rotation.z = angle;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    // The callee's fourth argument is the scale (its own file declares a word there).
    reinterpret_cast<StartExplosionEffectFn_lece7fc>(CShotManager_StartExplosionEffect)(
        manager, &at.pos, &rotation, &scale, self->field_0x8, self->field_0xc, variant);

    if (self->owner && self->owner->owner) {
        UnkImpactOwner_lece7fc* o = self->owner->owner;
        const u32 now = self->flags;
        o->vtbl->OnImpact(o, now, &hit->pos, arg, self);
    }
    self->done = true;
}
