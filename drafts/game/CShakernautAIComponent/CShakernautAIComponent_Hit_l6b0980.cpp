// CShakernautAIComponent's unit: counts a hit box's time down by `dt`; while it lasts, tests the box against
// the owner's target's movement body and, unless the target is boosting (speed booster or shinespark in
// state 6), sends the target's life component a damage request with the hit. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityLayout.h"
#include "game/CAbilityShinespark.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CCharClassAttackComponent.h"
#include "game/UnkActor.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// What the rotated shape is built from: its centre, its rotation, its two extents and its angle.
struct UnkRotatedShapeDesc_a48fe0 {
    base::math::CVector2D center;  // 0x0
    base::math::CVector2D axis_x;  // 0x8
    base::math::CVector2D axis_y;  // 0x10
    base::math::CVector2D size;    // 0x18
    f32 angle;                     // 0x20
    u32 field_0x24;                // 0x24
};

// An unrotated box: axes x and y, angle 0.
inline void InitBoxDesc(UnkRotatedShapeDesc_a48fe0* desc, const base::math::CVector2D& center,
                        const base::math::CVector2D& size) {
    desc->center.x = center.x;
    desc->center.y = center.y;
    desc->axis_x.x = 1.0f;
    desc->axis_x.y = 0.0f;
    desc->axis_y.x = -0.0f;
    desc->axis_y.y = 1.0f;
    desc->size.x = size.x;
    desc->size.y = size.y;
    desc->angle = 0.0f;
    desc->field_0x24 = 0;
}

char* fn_7100d68324(char* p0, char* p1);
char* fn_7100d6845c(char* p0);

struct UnkShakernautOwner_l6b0980 {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

struct UnkShakernautHitBox_l6b0980 {
    f32 timer;
    base::math::CVector2D size;    // 0x4
    base::math::CVector2D center;  // 0xc
    u32 field_0x14;
    UnkShakernautOwner_l6b0980* owner;  // 0x18
};

// The box shape, built unrotated around the hit box's centre.
struct UnkShakernautBox_l6b0980 {
    u8 raw[0xd8];

    explicit UnkShakernautBox_l6b0980(const UnkRotatedShapeDesc_a48fe0* desc) {
        fn_7100d68324(reinterpret_cast<char*>(this), reinterpret_cast<char*>(const_cast<UnkRotatedShapeDesc_a48fe0*>(desc)));
    }
    ~UnkShakernautBox_l6b0980() { fn_7100d6845c(reinterpret_cast<char*>(this)); }
};

// The closest hit the shape test reports.
struct UnkShakernautHitQuery_l6b0980 {
    void** vtable;
    WeakHandle* object;
    WeakHandle* field_0x10;
    s32 id;
    base::math::Vector3 point;
    base::math::Vector3 field_0x28;
    base::math::Vector3 normal;
    u32 field_0x40;
    u32 flags;
    u32 field_0x48;

    UnkShakernautHitQuery_l6b0980()
        : vtable(g_unk_7101a20ed8 + 2), object(nullptr), field_0x10(nullptr), id(-1), point(0.0f, 0.0f, 0.0f),
          field_0x28(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x40(0), flags(0), field_0x48(0) {}
    ~UnkShakernautHitQuery_l6b0980() {
        vtable = g_unk_7101a20ed8 + 2;
        if (WeakHandle* p = field_0x10)
            if (--p->ref_count == 0)
                p->vf_0x10();
        if (WeakHandle* p = object)
            if (--p->ref_count == 0)
                p->vf_0x10();
    }
};
static_assert(sizeof(UnkShakernautHitQuery_l6b0980) == 0x50, "UnkShakernautHitQuery_l6b0980 layout");

struct UnkShakernautHit_l6b0980 {
    UnkWeakTarget* object;
    s32 id;
    base::math::Vector3 point;
    base::math::Vector3 field_0x18;
    base::math::Vector3 normal;
    u32 field_0x30;
    u32 flags;
};

// The damage request (fn_71008c0c74 builds it, fn_71008c1558 tears it down).
struct UnkShakernautDamage_l6b0980 {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    WeakHandle* target;  // 0x10
    u8 pad_0x18[0x12];
    bool field_0x2a;
    u8 pad_0x2b[0x35];
    UnkShakernautHit_l6b0980 hit;  // 0x60
    u8 pad_0x98[0x18];
    u32 field_0xb0;
    u8 pad_0xb4[0x14];
    u32 field_0xc8;
    u8 pad_0xcc[0x34];

    UnkShakernautDamage_l6b0980() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkShakernautDamage_l6b0980() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(__builtin_offsetof(UnkShakernautDamage_l6b0980, hit) == 0x60, "layout");
static_assert(sizeof(UnkShakernautDamage_l6b0980) == 0x100, "layout");

struct UnkShakernautDamageReceiver_l6b0980 {
    void** vtable;
    void vf_0x188(UnkShakernautDamage_l6b0980* request) {
        reinterpret_cast<void (*)(UnkShakernautDamageReceiver_l6b0980*, UnkShakernautDamage_l6b0980*)>(
            vtable[0x188 / 8])(this, request);
    }
};

static inline bool IsBoosting(CAbility* ability) {
    return ability && ability->State() == 6;
}

template <const base::reflection::CClass* (*GetClass)()>
static inline CAbility* FindAbility(UnkAbilitySet* abilities, const base::global::CStrId& id) {
    CAbility* ability = reinterpret_cast<CAbility*>(fn_71003012f8(abilities, id));
    if (!ability)
        return nullptr;
    return fn_710009d50c(ability->GetClass(), GetClass()) ? ability : nullptr;
}

void fn_71006b0980(UnkShakernautHitBox_l6b0980* self, f32 dt) {
    if (self->timer <= 0.0f) {
        self->timer = -1.0f;
        return;
    }
    self->timer -= dt;

    UnkRotatedShapeDesc_a48fe0 desc;
    InitBoxDesc(&desc, self->center, self->size);
    UnkShakernautBox_l6b0980 shape(&desc);
    f32 half_width = self->size.x * 0.5f;
    base::math::Vector3 half(half_width, half_width, half_width);
    UnkMatrix44_7100078c9c offset = BuildTranslationMatrixFromVec3(half);

    UnkActor* owner = fn_7100d7c990(self->owner ? self->owner->actor : nullptr);
    void* body = fn_71010d7a6c(owner->field_0x200);
    if (!body)
        return;

    UnkShakernautHitQuery_l6b0980 query;
    if (!fn_7100d57ca0(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(&shape), &offset, body, &query, 0))
        return;
    if (!self->owner)
        return;
    UnkActor* actor = self->owner->actor;
    if (!actor)
        return;
    UnkActor* target = fn_7100d7c990(actor);
    if (!target)
        return;

    if (UnkAbilitySet* abilities = static_cast<UnkAbilitySet*>(target->field_0x2e0)) {
        CAbility* speed_booster = FindAbility<fn_710033a31c>(abilities, fn_710033b6a4());
        CAbility* shinespark = FindAbility<fn_71003255a4>(abilities, fn_7100327d14());
        if (IsBoosting(speed_booster) || IsBoosting(shinespark))
            return;
    }

    UnkShakernautDamage_l6b0980 request;
    request.field_0xc8 = 1;
    request.field_0xb0 = 2;
    AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor)));
    AssignRef(&request.target, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(target)));
    fn_71008c1538(reinterpret_cast<UnkRequest*>(&request),
                  *reinterpret_cast<const f32*>(reinterpret_cast<const char*>(&g_tunable_char_class_attack_component) + 0x3cc));
    request.hit.object = query.object ? query.object->target : nullptr;
    request.hit.id = query.id;
    request.hit.point = query.point;
    request.hit.field_0x18 = query.field_0x28;
    request.hit.normal = query.normal;
    request.hit.field_0x30 = query.field_0x40;
    request.hit.flags = query.flags;
    request.field_0x2a = false;
    reinterpret_cast<UnkShakernautDamageReceiver_l6b0980*>(target->field_0x1c0)->vf_0x188(&request);
}
