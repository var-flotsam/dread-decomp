// CScorpiusPoisonousSpitMovementComponent's unit: the spit bursts. A shock wave description is filled
// from the owner's or the hit's position and the tunables, spawned, and the hit is recorded and handed on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CScorpiusPoisonousSpitMovementComponent.h"
#include "game/CShockWaveComponent.h"
#include "game/CWeaponMovement.h"
#include "game/UnkActor.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1370.h"
#include "game/UnkTUProperty.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172704518;
extern UnkTunable g_tunable_char_class_scorpius_poisonous_spit_attack;

struct UnkSpitTunable_l6993e0 {
    u8 pad_0x0[0x2c];
    f32 radius;  // 0x2c
    f32 field_0x30;
    f32 field_0x34;
    u8 pad_0x38[0x4];
    f32 damage;      // 0x3c
    f32 hit_damage;  // 0x40
};

struct UnkPoint_l6993e0 {
    f32 x;
    f32 y;
    f32 z;
};

// The id table seen only at the string id the burst uses.
struct UnkIdTableView_l6993e0 {
    u8 pad_0x0[0x2090];
    CStrId field_0x2090;
};

// The damage request fn_71008c1538 fills.
struct UnkDamage_l6993e0 {
    u8 pad_0x0[0x21];
    u8 field_0x21;
    u8 pad_0x22[0xb4 - 0x22];
    u32 field_0xb4;
};
static_assert(sizeof(UnkDamage_l6993e0) == 0xb8, "");

// The shock wave description fn_71009f35b0 builds and fn_71003cc474 destroys.
struct UnkShockWaveDesc_l6993e0 {
    u8 pad_0x0[0x8];
    UnkDamage_l6993e0 damage;               // 0x8
    base::global::StringPoolEntry* effect;  // 0xc0: a string id
    u8 pad_0xc8[0x10c - 0xc8];
    u32 kind;  // 0x10c
    u8 pad_0x110[0x4];
    UnkPoint_l6993e0 position;  // 0x114
    bool field_0x120;
    u8 pad_0x121[0x3];
    f32 radius;  // 0x124
    u8 pad_0x128[0x8];
    f32 field_0x130;
    f32 field_0x134;
    u8 pad_0x138[0x188 - 0x138];
    WeakHandle* owner;  // 0x188
    bool tinted;        // 0x190
    u8 pad_0x191[0x1b0 - 0x191];
    base::global::StringPoolEntry* name;  // 0x1b0: a string id
    u8 pad_0x1b8[0x204 - 0x1b8];
    bool field_0x204;
    u8 pad_0x205[0x3];
    f32 field_0x208;
    u8 pad_0x20c[0x4];

    UnkShockWaveDesc_l6993e0() { fn_71009f35b0(reinterpret_cast<char*>(this)); }
    ~UnkShockWaveDesc_l6993e0() { fn_71003cc474(reinterpret_cast<UnkShockWaveMember*>(this)); }

    CStrId& Effect() { return reinterpret_cast<CStrId&>(effect); }
    CStrId& Name() { return reinterpret_cast<CStrId&>(name); }
};
static_assert(sizeof(UnkShockWaveDesc_l6993e0) == 0x210, "");

// What the hit test hands over; the first three values are the point of the hit.
struct UnkHit_l6993e0 {
    u8 pad_0x0[0x14];
    UnkPoint_l6993e0 point;  // 0x14
    u32 value_3;
    u32 value_4;
    u32 value_5;
    u32 value_6;
    u32 value_7;
    u32 value_8;
    u32 extra;  // 0x38
};

// The hit as the movement keeps it.
struct UnkHitRecord_l6993e0 {
    s32 id;
    UnkPoint_l6993e0 point;
    u32 value_3;
    u32 value_4;
    u32 value_5;
    u32 value_6;
    u32 value_7;
    u32 value_8;
    u32 extra;
    u32 kind;
};

struct UnkSpitTarget_l6993e0 {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

struct UnkSpit_l6993e0 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x230 - 0x38];
    UnkSpitTarget_l6993e0* target;  // 0x230
    u8 pad_0x238[0x348 - 0x238];
    u8 damage[0x3b0 - 0x348];  // 0x348
    UnkHitRecord_l6993e0 hit;  // 0x3b0
    u8 pad_0x3e0[0x4b8 - 0x3e0];
    u64 field_0x4b8;
    u32 field_0x4c0;
    u8 pad_0x4c4[0x5d8 - 0x4c4];
    bool field_0x5d8;
    u8 pad_0x5d9[3];
    f32 field_0x5dc;
};
static_assert(__builtin_offsetof(UnkSpit_l6993e0, hit) == 0x3b0, "");
static_assert(__builtin_offsetof(UnkSpit_l6993e0, field_0x4b8) == 0x4b8, "");

struct UnkSplash_b59a4;

// Sets the burst's effect and returns the damage that goes with it.
static inline f32 SetEffect(UnkShockWaveDesc_l6993e0* desc, const UnkSpitTunable_l6993e0& tunable) {
    desc->Effect() = g_unk_7172704518;
    return tunable.damage;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71006993e0(UnkSpit_l6993e0* self, UnkSplash_b59a4* source, UnkHit_l6993e0* hit) {
    fn_7100861148(reinterpret_cast<UnkStruct_7100861148*>(self->owner->field_0x2a0));
    const UnkSpitTunable_l6993e0& tunable = reinterpret_cast<const UnkSpitTunable_l6993e0&>(g_tunable_char_class_scorpius_poisonous_spit_attack);

    UnkShockWaveDesc_l6993e0 desc;
    AssignRef(&desc.owner, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(self->owner)));
    desc.Name() = reinterpret_cast<const UnkIdTableView_l6993e0&>(GameManagerIdTable()).field_0x2090;
    f32 z;
    f32 y;
    f32 x;
    if (source) {
        x = self->owner->field_0x44;
        y = self->owner->field_0x54;
        z = self->owner->field_0x64;
    } else {
        x = hit->point.x;
        y = hit->point.y;
        z = hit->point.z;
    }
    desc.position.x = x;
    desc.position.y = y;
    desc.position.z = z;
    desc.kind = 1;
    desc.radius = tunable.radius;
    desc.field_0x130 = tunable.field_0x30;
    desc.field_0x134 = tunable.field_0x34;
    desc.field_0x120 = false;
    fn_71008c1538(reinterpret_cast<UnkRequest*>(&desc.damage), SetEffect(&desc, tunable));
    desc.damage.field_0xb4 = 0x10000000;
    desc.damage.field_0x21 = 1;
    desc.field_0x204 = true;
    desc.field_0x208 = 1.0f;
    desc.tinted = false;
    fn_71009f51f8(reinterpret_cast<UnkShockWaveDesc_l4697e8*>(&desc), self->target ? self->target->actor : nullptr);
    if (source) {
        f32 v0 = hit->point.x;
        f32 v1 = hit->point.y;
        f32 v2 = hit->point.z;
        u32 v3 = hit->value_3;
        u32 v4 = hit->value_4;
        u32 v5 = hit->value_5;
        u32 v6 = hit->value_6;
        u32 v7 = hit->value_7;
        u32 v8 = hit->value_8;
        u32 extra = hit->extra;
        self->hit.id = -1;
        self->hit.point.x = v0;
        self->hit.point.y = v1;
        self->hit.point.z = v2;
        self->hit.value_3 = v3;
        self->hit.value_4 = v4;
        self->hit.value_5 = v5;
        self->hit.value_6 = v6;
        self->hit.value_7 = v7;
        self->hit.value_8 = v8;
        self->hit.extra = extra;
        self->hit.kind = 0x238;
        fn_71008c1538(reinterpret_cast<UnkRequest*>(self->damage), tunable.hit_damage);
        fn_7100ac82c0(reinterpret_cast<UnkSplash_b59a4*>(self), source);
    }
    self->field_0x4b8 = 0;
    self->field_0x4c0 = 0;
    self->field_0x5d8 = true;
    self->field_0x5dc = 0;
}
