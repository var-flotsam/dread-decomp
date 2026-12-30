// CHyperBeamGun's unit (tools/tu_map.py): the beam's step while it fires, and the two functions it hands the hits
// to. From the muzzle's place and direction the step either traces the thin beam's line, or hits whatever the wide
// beam's band covers, and moves the matching effect there. They are in one file as in the original: the step
// is compiled knowing that they do not keep the direction's address.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cmath>
#include <math.h>

#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/global/StringPool.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBreakableTileGroup.h"
#include "game/CDroppableComponent.h"
#include "game/CFXComponent.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkRecord.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSpitVec3_3f3e04.h"
#include "game/UnkSweep2D.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU1119.h"
#include "game/UnkTU133.h"
#include "game/UnkTU134.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2562.h"
#include "game/UnkTU284.h"
#include "game/UnkTU315.h"
#include "game/UnkTileOutline.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkHyperBeamGunHits_ovb0127;
struct UnkBeamHitRecord_ovb0127;
struct UnkRequest;
struct UnkStruct_71008c0c74;
struct UnkBase_71003cc474;
struct UnkQueryObj;
struct UnkBossOwner_b49;
struct UnkBreakableTile;
struct UnkTileGroupC;

void fn_7100c9fe00(UnkBreakableTile* self, s32 kind, s32 mode, bool flag, bool force);
void fn_7100ca35ec(UnkTileGroupC* self, u32 from, u32 kind, s32 a, s32 b);

struct UnkHitObject_l8472d4 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* object;  // 0x10
};

struct UnkHitLink_l8472d4 {
    u8 pad_0x0[0x10];
    UnkHitObject_l8472d4* hit_object;  // 0x10
};

struct UnkBeamHit_l8472d4 {
    UnkHitLink_l8472d4* link;  // 0x0
    u8 pad_0x8[0x8];
    s32 field_0x10;
    UnkSpitVec3_3f3e04 position;  // 0x14
    u8 pad_0x20[0xc];
    UnkSpitVec3_3f3e04 direction;  // 0x2c
    f32 field_0x38;
    u32 flags;  // 0x3c
};
static_assert(__builtin_offsetof(UnkBeamHit_l8472d4, flags) == 0x3c, "layout");

struct UnkDamageRequest_l8472d4 {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    u8 pad_0x10[0x50];
    UnkHitObject_l8472d4* field_0x60;
    s32 field_0x68;
    UnkSpitVec3_3f3e04 position;    // 0x6c
    UnkSpitVec3_3f3e04 field_0x78;  // 0x78
    UnkSpitVec3_3f3e04 direction;   // 0x84
    f32 field_0x90;
    u32 field_0x94;
    UnkHitObject_l8472d4* field_0x98;
    u8 pad_0xa0[0x14];
    u32 flags;  // 0xb4
    u8 pad_0xb8[0x8];
    u32 field_0xc0;
    u32 field_0xc4;
    u8 pad_0xc8[0x38];

    UnkDamageRequest_l8472d4() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkDamageRequest_l8472d4() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkDamageRequest_l8472d4) == 0x100, "request layout");

struct UnkLife_l8472d4;
struct UnkLifeVtable_l8472d4 {
    u8 pad_0x0[0x188];
    void (*take_damage)(UnkLife_l8472d4* self, UnkDamageRequest_l8472d4* request);  // 0x188
};
struct UnkLife_l8472d4 {
    UnkLifeVtable_l8472d4* vtable;
};

struct UnkHitActor_l8472d4 {
    u8 pad_0x0[0x1b8];
    UnkLife_l8472d4* life;  // 0x1b8
};

struct UnkHitComponent_l8472d4 {
    u8 pad_0x0[0x30];
    UnkHitActor_l8472d4* actor;  // 0x30
};

struct UnkTileIndex_l8472d4 {
    u32 index;
};

struct UnkHyperBeamTunable_l8472d4 {
    u8 pad_0x0[0x24];
    f32 damage;  // 0x24
    u8 pad_0x28[0x4];
    u32 field_0x2c;
    u32 field_0x30;
};
extern UnkHyperBeamTunable_l8472d4 g_tunable_hyper_beam;

struct UnkGunOwner_l8472d4 {
    u8 pad_0x0[0x228];
    UnkEntity* model_owner;  // 0x228
};

struct UnkHyperBeamGun_l8472d4 {
    u8 pad_0x0[0x18];
    UnkGunOwner_l8472d4* owner;  // 0x18
    u8 pad_0x20[0x1890 - 0x20];
    UnkFxObject_ovb0041* impact_fx;  // 0x1890
    UnkSwitchObject* beam_fx;        // 0x1898
};

u32 fn_7100867f38(UnkHyperBeamGun_l8472d4* self);

static inline Vector3 Scaled(UnkSpitVec3_3f3e04 v, f32 factor) {
    return Vector3(v.x * factor, v.y * factor, v.z * factor);
}

static inline Vector3 Minus(UnkSpitVec3_3f3e04 a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline void SetAngles(UnkFxObject_ovb0041* fx, const Vector3& angles) {
    fn_7100146d98(fx, &angles);
}

inline void SetAngles(UnkSwitchObject* fx, const Vector3& angles) {
    fn_7100145f3c(fx, &angles);
}

inline void SetScale(UnkSwitchObject* fx, const Vector3& scale) {
    fn_7100207be8(reinterpret_cast<UnkXformNode*>(fx->field_0x28), &scale);
}

// The unit matrix, an element at a time.
static inline void SetIdentity(f32* m) {
    m[0] = m[1] = m[2] = m[3] = 0.0f;
    m[4] = m[5] = m[6] = m[7] = 0.0f;
    m[8] = m[9] = m[10] = m[11] = 0.0f;
    m[12] = m[13] = m[14] = m[15] = 0.0f;
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
}

// The id of the model matrix asked for: the game's id table's slot at +0xd58.
inline u64 MatrixKey_l8472d4() {
    return static_cast<const StringPoolEntry*>(GameManagerIdTable().field_0xd58.data)->Key();
}

void fn_71008472d4(UnkHyperBeamGunHits_ovb0127* gun, UnkBeamHitRecord_ovb0127* record, UnkNoArg, void* impact,
                   bool place_effects) {
    auto* self = reinterpret_cast<UnkHyperBeamGun_l8472d4*>(gun);
    auto* hit = reinterpret_cast<UnkBeamHit_l8472d4*>(record);
    auto* point = static_cast<const UnkSpitVec3_3f3e04*>(impact);
    f32 angle = atan2f(hit->direction.y, hit->direction.x);
    Vector3 at = Minus(hit->position, Scaled(hit->direction, 5.0f));

    if (place_effects) {
        if (UnkEntity* model_owner = self->owner->model_owner) {
            Matrix44 m;
            SetIdentity(m.m);
            u64 key = MatrixKey_l8472d4();
            fn_71011735e8(model_owner, &key, &m, 0);
            Vector3 axis(m.m[0], m.m[4], m.m[8]);
            Vector3 origin(m.m[3], m.m[7], m.m[11]);
            f32 dx = hit->position.x - origin.x;
            f32 dy = hit->position.y - origin.y;
            f32 dz = 0.0f;
            f32 dist = std::sqrt(dx * dx + dy * dy + dz * dz);
            at.x = origin.x + axis.x * dist;
            at.y = origin.y + axis.y * dist;
            at.z = origin.z + axis.z * dist;
            angle = atan2f(-axis.y, -axis.x);
        }
        if (self->impact_fx) {
            fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(self->impact_fx), true);
            fn_7100146d84(self->impact_fx, &at);
            SetAngles(self->impact_fx, Vector3(0.0f, 0.0f, angle));
        }
        if (self->beam_fx) {
            fn_7100145e94(self->beam_fx, true);
            fn_7100145f28(self->beam_fx, &at);
            SetAngles(self->beam_fx, Vector3(3.1415f, 0.0f, angle));
            SetScale(self->beam_fx, Vector3(1.0f, 1.0f, 1.0f));
        }
    }

    if (!hit->link)
        return;
    UnkHitObject_l8472d4* hit_object = hit->link->hit_object;
    if (!hit_object)
        return;
    base::reflection::ReflectedObject* object = hit_object->object;
    if (!object)
        return;

    if (fn_710009d50c(object->refl_GetDynamicClass(), fn_710085fc44())) {
        UnkHitActor_l8472d4* actor = reinterpret_cast<UnkHitComponent_l8472d4*>(object)->actor;
        if (fn_7100d7b184(reinterpret_cast<UnkBossOwner_b49*>(actor)))
            return;
        UnkLife_l8472d4* life = actor ? actor->life : nullptr;
        if (!life)
            return;
        UnkDamageRequest_l8472d4 request;
        fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), g_tunable_hyper_beam.damage);
        request.field_0xc0 = g_tunable_hyper_beam.field_0x2c;
        request.field_0xc4 = g_tunable_hyper_beam.field_0x30;
        request.flags = fn_7100867f38(self) | 0x10400;
        request.field_0x68 = hit->field_0x10;
        request.position = hit->position;
        request.direction = hit->direction;
        request.field_0x90 = hit->field_0x38;
        u32 hit_flags = hit->flags | 0x20;
        request.field_0x78 = *point;
        request.field_0x94 = hit_flags;
        request.field_0x60 = hit_object;
        request.field_0x98 = hit_object;
        AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor)));
        life->vtable->take_damage(life, &request);
    } else if (fn_710009d50c(object->refl_GetDynamicClass(), fn_7100ca0484())) {
        if (!IsPositionOnScreen(g_unk_7101d47300, &at, 0, 0))
            return;
        UnkTileQuery_A3_b64* tile = fn_7100ca1ecc(object, &at, nullptr, true);
        if (!tile)
            return;
        fn_7100c9fe00(reinterpret_cast<UnkBreakableTile*>(tile), 0, 1, false, false);
        if (fn_7100c9e960(reinterpret_cast<UnkQueryObj*>(tile)) == 9)
            fn_7100ca35ec(reinterpret_cast<UnkTileGroupC*>(object),
                          reinterpret_cast<UnkTileIndex_l8472d4*>(tile)->index, 9, 1, 1);
    }
}

struct UnkTree;
struct UnkShape;
struct UnkMtx44;

static inline void ReleaseRef(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

// The hits of a collision query (the list of src/game/CLogicDroppedItemManager.cpp).
struct __attribute__((packed)) UnkBeamHitList_ovb0127 {
    void** vtable;
    u32 count;
    u8 storage[32 * sizeof(UnkRecord)];

    UnkRecord* items() { return reinterpret_cast<UnkRecord*>(storage); }

    UnkBeamHitList_ovb0127() {
        vtable = g_unk_7101a70eb0 + 2;
        count = 0;
    }
    ~UnkBeamHitList_ovb0127() {
        vtable = g_unk_7101a70eb0 + 2;
        for (u64 i = 0; i < count; i++) {
            ReleaseRef(items()[i].field_0x8);
            ReleaseRef(items()[i].field_0x0);
        }
        count = 0;
    }
};

void fn_7100e2f10c(void* manager, UnkShape* shape);

static inline void* HitManager() {
    void* instance = g_unk_71726eb3e8;
    if (!instance) {
        instance = AllocateObject(0xa0f8, 0x3f);
        fn_7100e211cc(instance);
        g_unk_71726eb3e8 = instance;
    }
    return instance;
}

void fn_71008481f4(UnkHyperBeamGunHits_ovb0127* self, UnkShape* shape, void* arg) {
    if (!shape)
        return;
    UnkBeamHitList_ovb0127 hits;
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (QueryCollisionTreeForTransformedShapeOverlaps(tree, 0x81481, shape, reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680), &hits, 0)) {
        for (UnkRecord *hit = hits.items(), *end = hit + hits.count; hit != end; ++hit)
            fn_71008472d4(self, reinterpret_cast<UnkBeamHitRecord_ovb0127*>(hit), UnkNoArg(), arg, false);
    }
    fn_7100e2f10c(HitManager(), shape);
}

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkHyperBeamGun_l846ec0;
struct UnkHyperBeamGunHits_ovb0127;
struct UnkShape;

struct __attribute__((packed)) UnkBeamHitRecord_ovb0127 {
    UnkRefObject* field_0x0;
    UnkRefObject* field_0x8;
    u8 pad_0x10[0x38];
};

void fn_7100846ec0(UnkHyperBeamGun_l846ec0* self, f32 dt);
void fn_7100847740(UnkNoArg, UnkShape* shape);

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
    virtual void SetPosition(const Vector3& position);  // 0x10
    virtual void SetAngle(const Vector3& angle);        // 0x18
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

inline Vector3 Forward_l84523c(const Matrix44& m) {
    return Vector3(m.m[0], m.m[4], 0.0f);
}

inline void Normalize_l84523c(Vector3& v) {
    const f32 scale = InvLengthEps(v);
    v = v * scale;
}

struct UnkBeamPlanePoint_l84523c : CVector2D {
    explicit UnkBeamPlanePoint_l84523c(const Vector3& v) { fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v)); }
};

static inline void AddCorner_l84523c(UnkTileOutline* outline, const CVector2D& corner) {
    UnkTilePoint point = {corner.x, corner.y, 0.0f};
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

// A point in the plane, copied component by component.
struct UnkBeamFlat_l84523c {
    f32 x;
    f32 y;

    UnkBeamFlat_l84523c(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkBeamFlat_l84523c(const UnkBeamFlat_l84523c& o) : x(o.x), y(o.y) {}
};

struct UnkBeamRay_l84523c {
    UnkBeamFlat_l84523c start;
    UnkBeamFlat_l84523c end;
    UnkBeamFlat_l84523c delta;

    UnkBeamRay_l84523c(const UnkBeamFlat_l84523c& from, const UnkBeamFlat_l84523c& to)
        : start(from), end(to), delta(to.x - from.x, to.y - from.y) {}
};

inline UnkBeamFlat_l84523c Place_l84523c(const Matrix44& m) {
    return UnkBeamFlat_l84523c(m.m[3], m.m[7]);
}

inline void Copy_l84523c(f32& to, const f32& from) {
    to = from;
}

// The tree of what a line can hit.
static inline UnkTree* HitTree_l84523c() {
    return static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
}

// Everything the line hits.
static inline bool TraceLine_l84523c(UnkTree* tree, const UnkBeamRay_l84523c& line, UnkBeamLineHits_l84523c* hits) {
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

// NON_MATCHING(minor): the place of one spill among the stores that follow the normalisation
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
    const f32 z = muzzle.m[11];
    const UnkBeamFlat_l84523c place = Place_l84523c(muzzle);
    const Vector3 position(place.x, place.y, z);
    const Vector3 forward = Forward_l84523c(muzzle);
    Vector3 direction = forward;  // what the hits are told
    Normalize_l84523c(direction);
    const Vector3 reach = direction * 4000.0f;
    const Vector3 across = Cross(direction, Vector3(0.0f, 0.0f, 1.0f));

    if (self->thin && self->IsFiring()) {
        UnkTree* tree = HitTree_l84523c();
        const UnkBeamFlat_l84523c end(position.x + reach.x, position.y + reach.y);
        UnkBeamLineHits_l84523c hits;
        const UnkBeamFlat_l84523c& start = reinterpret_cast<const UnkBeamFlat_l84523c&>(position);
        if (TraceLine_l84523c(tree, UnkBeamRay_l84523c(start, end), &hits)) {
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
        const f32 angle = EffectAngle_l84523c(direction.x, direction.y);
        if (UnkBeamPart_l84523c* part = Effect_l84523c(self, 0x8e260728e9f2b446ull)) {
            part->SetPosition(position + direction * 0.0f);
            part->SetAngle(Vector3(0.0f, 0.0f, angle));
        }
        return;
    }

    if (self->IsFiring()) {
        UnkTileOutline band;
        const Vector3 side = across * 80.0f;
        const UnkBeamPlanePoint_l84523c left(position + side);
        const UnkBeamPlanePoint_l84523c far_left(position + side + direction * 4000.0f);
        const UnkBeamPlanePoint_l84523c far_right(position - side + direction * 4000.0f);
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
    const f32 angle = EffectAngle_l84523c(direction.x, direction.y);
    if (UnkBeamPart_l84523c* part = Effect_l84523c(self, 0xcbdd11fbf51a09eaull)) {
        part->SetPosition(position + direction * 0.0f);
        part->SetAngle(Vector3(0.0f, 0.0f, angle));
    }
}
