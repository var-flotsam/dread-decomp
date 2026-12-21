// CScorpiusPoisonousSpitMovementComponent's unit: the spit bursts. A shock wave description is filled
// from the owner's position (or the hit's) and the Scorpius tunables, spawned, and the hit is recorded and
// handed on. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCollisionComponent.h"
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
extern UnkTunable g_unk_7172702318;

struct UnkSpitTunable_l6993e0 {
    u8 pad_0x0[0x2c];
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    u8 pad_0x38[0x4];
    f32 field_0x3c;
    f32 field_0x40;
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

// The shock wave description fn_71009f35b0 builds and fn_71003cc474 destroys.
struct UnkShockWaveDesc_l6993e0 {
    u8 pad_0x0[0x8];
    u8 damage[0xb8];  // 0x8
    base::global::StringPoolEntry* effect;  // 0xc0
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
    base::global::StringPoolEntry* name;  // 0x1b0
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

// The hit record: a block of 0x28 bytes that is copied unaligned.
struct __attribute__((packed)) UnkHitBlock_l6993e0 {
    u64 a;
    u64 b;
    u64 c;
    u64 d;
    u32 e;
    u32 f;
};

struct UnkHit_l6993e0 {
    u8 pad_0x0[0x14];
    union {
        UnkHitBlock_l6993e0 block;  // 0x14
        struct {
            f32 x;
            f32 y;
            f32 z;
        };
    };
};

struct UnkSpitOwner_l6993e0 : UnkActor {};

struct UnkSpit_l6993e0 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x230 - 0x38];
    UnkActor** field_0x230;
    u8 pad_0x238[0x348 - 0x238];
    u8 field_0x348[0x3b0 - 0x348];
    s32 field_0x3b0;
    UnkHitBlock_l6993e0 field_0x3b4;
    u32 field_0x3dc;
    u8 pad_0x3e0[0x4b8 - 0x3e0];
    u64 field_0x4b8;
    u32 field_0x4c0;
    u8 pad_0x4c4[0x5d8 - 0x4c4];
    bool field_0x5d8;
    u8 pad_0x5d9[3];
    f32 field_0x5dc;
};
static_assert(__builtin_offsetof(UnkSpit_l6993e0, field_0x3b4) == 0x3b4, "");
static_assert(__builtin_offsetof(UnkSpit_l6993e0, field_0x3dc) == 0x3dc, "");

struct UnkSplash_b59a4;

void fn_71006993e0(UnkSpit_l6993e0* self, UnkSplash_b59a4* source, UnkHit_l6993e0* hit) {
    fn_7100861148(reinterpret_cast<UnkStruct_7100861148*>(self->owner->field_0x2a0));
    const UnkSpitTunable_l6993e0& tunable = reinterpret_cast<const UnkSpitTunable_l6993e0&>(g_unk_7172702318);

    UnkShockWaveDesc_l6993e0 desc;
    UnkActor* actor = self->owner;
    AssignRef(&desc.owner, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(actor)));
    desc.Name() = reinterpret_cast<const UnkIdTableView_l6993e0&>(GameManagerIdTable()).field_0x2090;
    const f32* px;
    const f32* py;
    const f32* pz;
    if (source) {
        UnkActor* owner = self->owner;
        px = &owner->field_0x44;
        py = &owner->field_0x54;
        pz = &owner->field_0x64;
    } else {
        px = &hit->x;
        py = &hit->y;
        pz = &hit->z;
    }
    desc.field_0x120 = false;
    desc.position.x = *px;
    desc.position.y = *py;
    desc.position.z = *pz;
    desc.radius = tunable.field_0x2c;
    desc.field_0x130 = tunable.field_0x30;
    desc.field_0x134 = tunable.field_0x34;
    desc.kind = 1;
    desc.Effect() = g_unk_7172704518;
    fn_71008c1538(reinterpret_cast<UnkRequest*>(desc.damage), tunable.field_0x3c);
    *reinterpret_cast<u32*>(desc.damage + 0xb4) = 0x10000000;
    desc.damage[0x21] = 1;
    desc.field_0x204 = true;
    desc.field_0x208 = 1.0f;
    desc.tinted = false;
    fn_71009f51f8(reinterpret_cast<UnkShockWaveDesc_l4697e8*>(&desc), self->field_0x230 ? self->field_0x230[2] : nullptr);
    if (source) {
        self->field_0x3b0 = -1;
        self->field_0x3b4.a = hit->block.a;
        self->field_0x3b4.b = hit->block.b;
        self->field_0x3b4.c = hit->block.c;
        self->field_0x3b4.d = hit->block.d;
        self->field_0x3b4.e = hit->block.e;
        self->field_0x3b4.f = hit->block.f;
        self->field_0x3dc = 0x238;
        fn_71008c1538(reinterpret_cast<UnkRequest*>(self->field_0x348), tunable.field_0x40);
        fn_7100ac82c0(reinterpret_cast<UnkSplash_b59a4*>(self), source);
    }
    self->field_0x4b8 = 0;
    self->field_0x4c0 = 0;
    self->field_0x5d8 = true;
    self->field_0x5dc = 0;
}
