// CHyperBeamGun's unit: the beam's step while it fires. From the muzzle's place and direction it either traces
// the thin beam's line, or hits whatever the wide beam's band covers, and moves the matching effect there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/CFXComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU1119.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2510.h"
#include "game/UnkTileOutline.h"
#include "game/UnkTimelineComponent.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkHyperBeamGun_l846ec0;
struct UnkHyperBeamGunHits_ovb0127;
struct UnkShape;

struct __attribute__((packed)) UnkBeamHitRecord_ovb0127 {
    UnkRefObject* field_0x0;
    UnkRefObject* field_0x8;
    u8 pad_0x10[0x38];
};

void fn_7100846ec0(UnkHyperBeamGun_l846ec0* self, f32 dt);
void fn_71008472d4(UnkHyperBeamGunHits_ovb0127* self, UnkBeamHitRecord_ovb0127* hit, UnkNoArg, void* arg, bool flag);
void fn_7100847740(UnkNoArg, UnkShape* shape);
void fn_71008481f4(UnkHyperBeamGunHits_ovb0127* self, UnkShape* shape, void* arg);

extern const u64 g_unk_710164acd0;  // sent when the thin beam starts to hit something
extern const u64 g_unk_710164acd8;  // and when it stops

// The gun, as read here.
struct UnkBeamFireGun_l84523c {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x1890 - 0x20];
    UnkSwitchObject* field_0x1890;
    UnkSwitchObject* field_0x1898;
    u32 field_0x18a0;
    u8 pad_0x18a4[0x18f8 - 0x18a4];
    bool thin;     // 0x18f8
    bool hitting;  // 0x18f9: the thin beam hits something
    u8 pad_0x18fa[0x6];
    bool field_0x1900;
    bool field_0x1901;
    bool field_0x1902;

    bool IsFiring() const { return field_0x1900 && field_0x1902 && field_0x18a0 == 0; }
};
static_assert(__builtin_offsetof(UnkBeamFireGun_l84523c, thin) == 0x18f8, "layout");
static_assert(__builtin_offsetof(UnkBeamFireGun_l84523c, field_0x1902) == 0x1902, "layout");

// The effect that shows a beam.
struct UnkBeamPart_l84523c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void SetPosition(const CVector3D& position);  // 0x10
    virtual void SetAngle(const CVector3D& angle);        // 0x18
};

static inline void ReleaseRef_l84523c(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

// What a line hits, at most ten.
struct __attribute__((packed)) UnkBeamLineHits_l84523c {
    void** vtable;
    u32 count;
    u8 storage[10 * sizeof(UnkBeamHitRecord_ovb0127)];

    UnkBeamHitRecord_ovb0127* begin() { return reinterpret_cast<UnkBeamHitRecord_ovb0127*>(storage); }
    UnkBeamHitRecord_ovb0127* end() { return begin() + count; }

    UnkBeamLineHits_l84523c() {
        vtable = g_unk_7101a6ba70 + 2;
        count = 0;
    }
    ~UnkBeamLineHits_l84523c() {
        vtable = g_unk_7101a6ba70 + 2;
        for (u64 i = 0; i < count; i++) {
            ReleaseRef_l84523c(begin()[i].field_0x8);
            ReleaseRef_l84523c(begin()[i].field_0x0);
        }
        count = 0;
    }
};

// A collection of outlines, as a collision shape.
struct UnkBeamShape_l84523c {
    u8 storage[0x98];
    bool changed;  // 0x98
    u8 pad_0x99[0x120 - 0x99];

    UnkBeamShape_l84523c() { fn_7100d62b04(this); }
    ~UnkBeamShape_l84523c() { fn_7100d62bd8(this); }

    void Add(UnkTileOutline* outline) { fn_7100d62d40(reinterpret_cast<UnkTileOutlines*>(this), outline); }
};

struct UnkBeamPoint_l84523c : CVector3D {
    UnkBeamPoint_l84523c(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

static inline CVector3D Translation_l84523c(const Matrix44& m) {
    return CVector3D{m.m[3], m.m[7], m.m[11]};
}

struct UnkBeamPlanePoint_l84523c : CVector2D {
    explicit UnkBeamPlanePoint_l84523c(const CVector3D& v) { fn_710007b430(this, &v); }
};

static inline void AddCorner_l84523c(UnkTileOutline* outline, const CVector2D& corner) {
    UnkTilePoint point = {corner.x, corner.y, 0.0f};
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

// Everything the line between two points hits.
static inline bool TraceLine_l84523c(const CVector3D& from, const CVector3D& to, UnkBeamLineHits_l84523c* hits) {
    UnkSweep2D line;
    line.start.x = from.x;
    line.start.y = from.y;
    line.end.x = to.x;
    line.end.y = to.y;
    line.delta.x = line.end.x - line.start.x;
    line.delta.y = line.end.y - line.start.y;
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    return fn_7100d5c518(tree, 0x81481, reinterpret_cast<const UnkBox*>(&line), hits, 2);
}

// The angle a beam's effect is drawn at: it points against the beam.
static inline f32 EffectAngle_l84523c(f32 x, f32 y) {
    return atan2f(y, x) + 3.14159274f;
}

static inline UnkBeamPart_l84523c* Effect_l84523c(UnkBeamFireGun_l84523c* self, u64 name) {
    return reinterpret_cast<UnkBeamPart_l84523c*>(
        fn_7101152b90(static_cast<UnkWorld*>(self->owner->field_0x280), name));
}

void fn_710084523c(UnkBeamFireGun_l84523c* self, f32 dt) {
    if (self->IsFiring())
        fn_7100846ec0(reinterpret_cast<UnkHyperBeamGun_l846ec0*>(self), dt);
    if (self->field_0x1890)
        fn_7100146dac(self->field_0x1890, false);
    if (self->field_0x1898)
        fn_7100145e94(self->field_0x1898, false);

    UnkEntity* model = static_cast<UnkEntity*>(self->owner->field_0x228);
    if (!model)
        return;
    Matrix44 muzzle = {};
    muzzle.m[15] = 1.0f;
    muzzle.m[10] = 1.0f;
    muzzle.m[5] = 1.0f;
    muzzle.m[0] = 1.0f;
    {
        u64 key = GameManagerIdTable().field_0xd58.data->Key();
        fn_71011735e8(model, &key, &muzzle, 0);
    }
    const CVector3D place = Translation_l84523c(muzzle);
    const UnkBeamPoint_l84523c position(place.x, place.y, place.z);
    const CVector3D forward = {muzzle.m[0], muzzle.m[4], 0.0f};
    const f32 scale = InvLengthEps(forward);
    const CVector3D aim = {scale * forward.x, scale * forward.y, scale * forward.z};
    CVector3D direction = aim;  // what the hits are told
    const CVector3D reach = aim * 4000.0f;
    const CVector3D across = Cross(aim, CVector3D{0.0f, 0.0f, 1.0f});

    if (self->thin && self->IsFiring()) {
        UnkBeamLineHits_l84523c hits;
        if (TraceLine_l84523c(position, position + reach, &hits)) {
            for (UnkBeamHitRecord_ovb0127* hit = hits.begin(); hit != hits.end(); ++hit)
                fn_71008472d4(reinterpret_cast<UnkHyperBeamGunHits_ovb0127*>(self), hit, UnkNoArg(), &direction,
                              self->thin);
            if (!self->hitting) {
                self->hitting = true;
                fn_7100d7c828(self->owner, &g_unk_710164acd0, false);
            }
        } else if (self->hitting) {
            self->hitting = false;
            fn_7100d7c828(self->owner, &g_unk_710164acd8, false);
        }
        const f32 angle = EffectAngle_l84523c(aim.x, aim.y);
        if (UnkBeamPart_l84523c* part = Effect_l84523c(self, 0x8e260728e9f2b446ull)) {
            part->SetPosition(position + aim * 0.0f);
            part->SetAngle(CVector3D{0.0f, 0.0f, angle});
        }
        return;
    }

    if (self->IsFiring()) {
        UnkTileOutline band;
        const CVector3D side = across * 80.0f;
        const UnkBeamPlanePoint_l84523c left(position + side);
        const UnkBeamPlanePoint_l84523c far_left(position + side + aim * 4000.0f);
        const UnkBeamPlanePoint_l84523c far_right(position - side + aim * 4000.0f);
        const UnkBeamPlanePoint_l84523c right(position - side);
        AddCorner_l84523c(&band, left);
        AddCorner_l84523c(&band, far_left);
        AddCorner_l84523c(&band, far_right);
        AddCorner_l84523c(&band, right);
        fn_7100119f98(&band, true);
        band.field_0x2d = true;
        UnkBeamShape_l84523c shape;
        shape.Add(&band);
        shape.changed = true;
        fn_7100847740(UnkNoArg(), reinterpret_cast<UnkShape*>(&shape));
        fn_71008481f4(reinterpret_cast<UnkHyperBeamGunHits_ovb0127*>(self), reinterpret_cast<UnkShape*>(&shape),
                      &direction);
    }
    const f32 x = direction.x;
    const f32 y = direction.y;
    const f32 angle = EffectAngle_l84523c(x, y);
    if (UnkBeamPart_l84523c* part = Effect_l84523c(self, 0xcbdd11fbf51a09eaull)) {
        part->SetPosition(position + CVector3D{x, y, direction.z} * 0.0f);
        part->SetAngle(CVector3D{0.0f, 0.0f, angle});
    }
}
