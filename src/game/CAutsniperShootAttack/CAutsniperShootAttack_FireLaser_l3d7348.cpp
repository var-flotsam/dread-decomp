// CAutsniperShootAttack unit (tools/tu_map.py unit 576): fires the laser. Traces the shot, damages the target it
// reaches unless the target is speed boosting or shinesparking, plays the muzzle and beam effects along the shot
// and sends the shoot action.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkDestructors.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityShinespark.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CAutsniperShootAttack.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkGameManager.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU285.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/COBoxShape2D.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkSelf_3d69b0;
struct UnkSniperShoot_A2_b71;

// The effects' path hashes: the impact and the beam.
extern const u64 g_unk_71726bf840 __attribute__((visibility("hidden")));
extern const u64 g_unk_71726bf848 __attribute__((visibility("hidden")));

struct UnkAutsniperLaser_l3d7348 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x48];
    Vector3 origin;  // 0x58: the muzzle
};
static_assert(__builtin_offsetof(UnkAutsniperLaser_l3d7348, origin) == 0x58, "layout");

// A point in the plane, copied component by component.
struct UnkLaserPoint_l3d7348 {
    f32 x;
    f32 y;

    UnkLaserPoint_l3d7348(const UnkLaserPoint_l3d7348& o) : x(o.x), y(o.y) {}
    // The projection of a point in space.
    explicit UnkLaserPoint_l3d7348(const Vector3& v) {
        fn_710007b430(reinterpret_cast<CVector2D*>(this), reinterpret_cast<const CVector3D*>(&v));
    }
    UnkLaserPoint_l3d7348& operator=(const UnkLaserPoint_l3d7348& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

// Traces the shot: whether it reaches the target, its direction, and where it ends. The original's unit defines it,
// so the compiler knows it keeps neither pointer; noescape says so here.
UnkLaserPoint_l3d7348 fn_71003d7c70(UnkAutsniperLaser_l3d7348* self, bool* __attribute__((noescape)) hit,
                                    UnkLaserPoint_l3d7348* __attribute__((noescape)) direction);
void CAutsniperShootAttack_SendLaserDamageRequest(UnkSniperShoot_A2_b71* self);

// ---- the target's abilities ----

struct UnkAbilityState_l3d7348 {
    u8 pad_0x0[0x10];
    s32 state;  // 0x10
};

struct UnkAbility_l3d7348 {
    u8 pad_0x0[0x20];
    UnkAbilityState_l3d7348* state_holder;  // 0x20
    u8 pad_0x28[0xb4 - 0x28];
    s32 state;  // 0xb4

    bool InState(s32 s) const {
        s32 current = state;
        if (current == 7) {
            if (!state_holder)
                return false;
            current = state_holder->state;
        }
        return current == s;
    }
};

static inline const UnkAbility_l3d7348* SpeedBooster(UnkAbilitySet* abilities) {
    ReflectedObject* ability = reinterpret_cast<ReflectedObject*>(fn_71003012f8(abilities, fn_710033b6a4()));
    if (!ability)
        return nullptr;
    return fn_710009d50c(ability->refl_GetDynamicClass(), fn_710033a31c())
               ? reinterpret_cast<const UnkAbility_l3d7348*>(ability)
               : nullptr;
}

static inline const UnkAbility_l3d7348* Shinespark(UnkAbilitySet* abilities) {
    ReflectedObject* ability = reinterpret_cast<ReflectedObject*>(fn_71003012f8(abilities, fn_7100327d14()));
    if (!ability)
        return nullptr;
    return fn_710009d50c(ability->refl_GetDynamicClass(), fn_71003255a4())
               ? reinterpret_cast<const UnkAbility_l3d7348*>(ability)
               : nullptr;
}

// ---- the box around the owner ----

// A rotated shape on the stack.
struct UnkLaserShape_l3d7348 {
    void** vtable;
    u8 body[0xd0];

    UnkLaserShape_l3d7348(const UnkRotatedShapeDesc_a48fe0& desc) {
        fn_7100d68324(reinterpret_cast<UnkRotatedShape_a48fe0*>(this), &desc);
    }
    ~UnkLaserShape_l3d7348() { fn_7100d6845c(reinterpret_cast<UnkRotatedShape_a48fe0*>(this)); }
};

static inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// Describes a square around `center`, turned by `angle`.
static inline void SetSquare(UnkRotatedShapeDesc_a48fe0& desc, const UnkLaserPoint_l3d7348& center, f32 size,
                             f32 angle) {
    desc.center = {center.x, center.y};
    desc.axis_x = {cosf(angle), sinf(angle)};
    desc.axis_y = {-sinf(angle), cosf(angle)};
    desc.size = {size, size};
    desc.angle = angle;
    desc.field_0x24 = 0;
}

// ---- the collision-tree segment query ----

struct UnkLaserHitRef_l3d7348 {
    base::RefCounted* ptr;

    UnkLaserHitRef_l3d7348() : ptr(nullptr) {}
    ~UnkLaserHitRef_l3d7348() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkLaserHit_l3d7348 {
    UnkLaserHitRef_l3d7348 object;
    UnkLaserHitRef_l3d7348 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkLaserHit_l3d7348()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

struct UnkLaserQuery_l3d7348 {
    void** vtable;
    UnkLaserHit_l3d7348 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkLaserQuery_l3d7348(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkLaserQuery_l3d7348() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkLaserSegment_l3d7348 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkLaserSegment_l3d7348(CVector2D s, CVector2D e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// ---- the effects ----

static inline UnkModelManager* ModelManager_l3d7348() {
    UnkModelManager* manager = g_unk_71726b0cd8;
    if (!manager) {
        manager = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(manager);
        g_unk_71726b0cd8 = manager;
    }
    return manager;
}

// Creates the looping effect of the path and places it.
static inline UnkFxObject_ovb0041* SpawnEffect(UnkModelManager* manager, const u64* path, Vector3 position,
                                               Vector3 rotation, Vector3 scale) {
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, false, true);
    if (fx) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, &rotation);
        fx->vtable->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, true);
        fx->vtable->set_speed(fx, -1.0f);
        fn_71011a9bb4(manager, fx);
    }
    return fx;
}

static inline f32 Distance(const UnkLaserPoint_l3d7348& a, const UnkLaserPoint_l3d7348& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}

void fn_71003d7348(UnkSelf_3d69b0* attack) {
    UnkAutsniperLaser_l3d7348* self = reinterpret_cast<UnkAutsniperLaser_l3d7348*>(attack);
    UnkLaserPoint_l3d7348 direction = reinterpret_cast<const UnkLaserPoint_l3d7348&>(g_unk_7101647780);
    bool hit = false;
    UnkLaserPoint_l3d7348 end = fn_71003d7c70(self, &hit, &direction);
    Vector3 impact;
    f32 distance;
    {
        UnkLaserPoint_l3d7348 start(self->origin);
        impact = Vector3(end.x, end.y, 0.0f);
        distance = Distance(start, end);
    }

    if (hit) {
        if (self->owner) {
            if (UnkActor* target = fn_7100d7c990(self->owner)) {
                if (UnkAbilitySet* abilities = static_cast<UnkAbilitySet*>(target->field_0x2e0)) {
                    const UnkAbility_l3d7348* booster = SpeedBooster(abilities);
                    const UnkAbility_l3d7348* shinespark = Shinespark(abilities);
                    hit = !(booster && booster->InState(6)) && !(shinespark && shinespark->InState(6));
                }
            }
        }
        if (hit)
            CAutsniperShootAttack_SendLaserDamageRequest(reinterpret_cast<UnkSniperShoot_A2_b71*>(self));
    }

    f32 angle = atan2f(direction.y, direction.x);
    if (void* body = fn_71010d7a6c(fn_7100d7c990(self->owner)->field_0x200)) {
        // The target is right in front of the owner: the shot goes along the muzzle.
        UnkRotatedShapeDesc_a48fe0 desc;
        SetSquare(desc, UnkLaserPoint_l3d7348(Position(self->owner)), 800.0f, 0.0f);
        UnkLaserShape_l3d7348 shape(desc);
        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        if (fn_7100d57ca0(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(&shape), shape.body, body, nullptr, 0)) {
            base::math::Matrix44 muzzle;
            fn_71011735e8(static_cast<UnkEntity*>(self->owner->field_0x228), &g_unk_71016492a8, &muzzle, 0);
            f32 ux = muzzle.m[1];
            f32 uy = muzzle.m[5];
            f32 uz = muzzle.m[9];
            f32 inv = 1.0f / (sqrtf(ux * ux + uy * uy + uz * uz) + 0.0001f);
            ux *= inv;
            uy *= inv;
            angle = atan2f(uy, ux);
            const CVector2D reach = {ux * 2500.0f, uy * 2500.0f};
            const CVector2D from = {self->origin.x, self->origin.y};
            const CVector2D to = {from.x + reach.x, from.y + reach.y};
            UnkLaserSegment_l3d7348 segment(from, to);
            UnkLaserQuery_l3d7348 query(CVector3D{self->origin.x, self->origin.y, self->origin.z});
            if (fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
                end = UnkLaserPoint_l3d7348(query.hit.point);
                impact = Vector3(end.x, end.y, 0.0f);
            }
        }
    }

    SpawnEffect(ModelManager_l3d7348(), &g_unk_71726bf840, impact, Vector3(0.0f, 0.0f, angle),
                Vector3(1.0f, 1.0f, 1.0f));
    UnkFxObject_ovb0041* beam = SpawnEffect(ModelManager_l3d7348(), &g_unk_71726bf848, self->origin,
                                            Vector3(0.0f, 0.0f, angle), Vector3(1.0f, 1.0f, 1.0f));
    Vector3 scale(distance / 100.0f, 1.0f, 1.0f);
    fn_7100208fa4(&beam->field_0x28, &scale);
    fn_71002093c8(&beam->field_0x28, false);

    UnkSendAction(self->owner->field_0x220, 0x8e07665b29a16330, 0x71b15e29dc542a11, 0,
                  base::global::timeline::AllLayers().bits);
}
