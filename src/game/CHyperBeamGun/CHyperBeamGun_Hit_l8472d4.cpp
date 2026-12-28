// CHyperBeamGun's unit (tools/tu_map.py): handles a beam hit. Optionally places the impact effects (aimed
// along the gun's model matrix when the owner has a model), then damages the actor hit or breaks the tile
// hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cmath>

#include "base/UnkNoArg.h"
#include "base/global/StringPool.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBreakableTileGroup.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU133.h"
#include "game/UnkTU134.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU284.h"
#include "game/UnkTU315.h"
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

// A vector copied a component at a time.
struct UnkVec3_l8472d4 {
    f32 x;
    f32 y;
    f32 z;

    UnkVec3_l8472d4& operator=(const UnkVec3_l8472d4& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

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
    UnkVec3_l8472d4 position;  // 0x14
    u8 pad_0x20[0xc];
    UnkVec3_l8472d4 direction;  // 0x2c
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
    UnkVec3_l8472d4 position;     // 0x6c
    UnkVec3_l8472d4 field_0x78;   // 0x78
    UnkVec3_l8472d4 direction;    // 0x84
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

inline Vector3 Scaled(UnkVec3_l8472d4 v, f32 factor) {
    return Vector3(v.x * factor, v.y * factor, v.z * factor);
}

inline Vector3 Minus(UnkVec3_l8472d4 a, const Vector3& b) {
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
    auto* point = static_cast<const UnkVec3_l8472d4*>(impact);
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
