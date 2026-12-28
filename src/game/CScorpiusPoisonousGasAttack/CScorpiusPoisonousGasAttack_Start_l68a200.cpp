// CScorpiusPoisonousGasAttack's unit: starts the gas cloud. A shock wave is spawned where the actor aims,
// described from the actor's facing and the tunables, and the cloud's effect is aimed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CShockWaveComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkScorpiusTunable.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

struct UnkShockWaveDesc_l4697e8;

struct UnkModelPart_l1f48dc;
char* fn_710080f38c(char* p0, char* p1, char* p2);

extern u64 g_unk_710164a528;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71727034c0;


// The attack component's tunables (g_tunable_char_class_attack_component).
struct UnkAttackTunables_l68a200 {
    u8 pad_0x0[0x324];
    f32 gas_damage;  // 0x324
};

// The id table's string id at +0x1030.
struct UnkIdTableView_l68a200 {
    u8 pad_0x0[0x1030];
    CStrId field_0x1030;
};

// The shock wave description fn_71009f35b0 builds and fn_71003cc474 destroys.
struct UnkShockWaveDesc_l68a200 {
    u8 pad_0x0[0x8];
    u8 damage[0x21];  // 0x8
    u8 field_0x29;
    u8 pad_0x2a[0xbc - 0x2a];
    u32 field_0xbc;
    base::global::StringPoolEntry* effect;  // 0xc0: a string id
    u8 pad_0xc8[0x10c - 0xc8];
    u32 kind;  // 0x10c
    u8 pad_0x110[0x4];
    CVector3D position;  // 0x114
    bool field_0x120;
    u8 pad_0x121[0x3];
    f32 radius;  // 0x124
    u8 pad_0x128[0x4];
    f32 field_0x12c;
    f32 field_0x130;
    f32 field_0x134;
    u8 pad_0x138[0x188 - 0x138];
    WeakHandle* owner;  // 0x188
    bool tinted;        // 0x190
    u8 pad_0x191[0x1b0 - 0x191];
    base::global::StringPoolEntry* name;  // 0x1b0: a string id
    u8 pad_0x1b8[0x204 - 0x1b8];
    u8 field_0x204;
    u8 pad_0x205[3];
    f32 field_0x208;
    u8 pad_0x20c[4];

    UnkShockWaveDesc_l68a200() { fn_71009f35b0(reinterpret_cast<char*>(this)); }
    ~UnkShockWaveDesc_l68a200() { fn_71003cc474(reinterpret_cast<UnkShockWaveMember*>(this)); }

    CStrId& Effect() { return reinterpret_cast<CStrId&>(effect); }
    CStrId& Name() { return reinterpret_cast<CStrId&>(name); }
};
static_assert(sizeof(UnkShockWaveDesc_l68a200) == 0x210, "");

struct UnkGasAttack_l68a200 {
    void** vtable;
    UnkActor* actor;  // 0x8
    u8 pad_0x10[0x24];
    u32 field_0x34;
    WeakHandle* handle;  // 0x38
    bool started;        // 0x40
    u8 pad_0x41[7];
    char* cloud;    // 0x48
    CVector3D aim;  // 0x50
};

typedef base::math::Vector3 (*UnkAimFn_l68a200)(void* self, const void* from, f32 range, void* a, void* b);

// Sets the shock wave's effect and returns the damage that goes with it.
static inline f32 SetEffect(UnkShockWaveDesc_l68a200* desc) {
    desc->Effect() = g_unk_71727034c0;
    return reinterpret_cast<const UnkAttackTunables_l68a200&>(g_tunable_char_class_attack_component).gas_damage;
}

void fn_710068a200(UnkGasAttack_l68a200* self) {
    UnkActor* actor = self->actor;
    self->field_0x34 = 0;
    f32 x = actor->field_0x44;
    f32 y = actor->field_0x54;
    f32 z = actor->field_0x64;
    CVector3D spot = {x, y, z};
    if (!actor->field_0x228)
        return;
    if (!fn_71011735d0(reinterpret_cast<UnkModelPart_l1f48dc*>(actor->field_0x228), &g_unk_710164a528))
        return;
    fn_71011729a8(reinterpret_cast<char*>(self->actor->field_0x228));
    fn_710117364c(self->actor->field_0x228, &g_unk_710164a528, reinterpret_cast<UnkGrappleAnswer_b50*>(&spot));
    spot.y += 100.0f;

    {
        void* source = self->actor->field_0x218;
        base::math::Vector3 aim = reinterpret_cast<UnkAimFn_l68a200>((*reinterpret_cast<void***>(source))[0x198 / 8])(
            source, &spot, 1000.0f, nullptr, nullptr);
        self->aim.x = aim.x;
        self->aim.y = aim.y;
        self->aim.z = aim.z;
    }

    UnkShockWaveDesc_l68a200 desc;
    AssignRef(&desc.owner, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(self->actor)));
    desc.Name() = reinterpret_cast<const UnkIdTableView_l68a200&>(GameManagerIdTable()).field_0x1030;
    desc.position.x = self->aim.x;
    desc.position.y = self->aim.y;
    desc.position.z = self->aim.z;
    desc.field_0x120 = true;
    desc.radius = g_tunable_char_class_scorpius_poisonous_gas_attack.radius + 84.0f;
    desc.field_0x130 = g_tunable_char_class_scorpius_poisonous_gas_attack.growing_time;
    desc.field_0x134 = g_tunable_char_class_scorpius_poisonous_gas_attack.time_at_max;
    const base::math::Matrix44& facing =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->actor->field_0x38));
    desc.field_0x12c = facing.m[2] > -0.001f ? 1.5707964f : -1.5707964f;
    desc.kind = 1;
    fn_71008c1538(reinterpret_cast<UnkRequest*>(desc.damage), SetEffect(&desc));
    desc.field_0xbc = 0x10000000;
    desc.field_0x29 = 1;
    desc.field_0x204 = 1;
    desc.field_0x208 = 1.0f;
    desc.tinted = false;
    if (UnkWeakTarget* spawned = reinterpret_cast<UnkWeakTarget*>(
            fn_71009f51f8(reinterpret_cast<UnkShockWaveDesc_l4697e8*>(&desc), self->actor)))
        AssignRef(&self->handle, fn_7100d78378(spawned));

    char* cloud = self->cloud;
    CVector3D from = self->aim + CVector3D{0.0f, -150.0f, 0.0f};
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->actor->field_0x38));
    f32 dir_x = m.m[2];
    f32 dir_y = m.m[6];
    f32 dir_z = m.m[10];
    CVector3D dir = {dir_x, dir_y, dir_z};
    fn_710080f38c(cloud, reinterpret_cast<char*>(&from), reinterpret_cast<char*>(&dir));
    self->started = true;
}
