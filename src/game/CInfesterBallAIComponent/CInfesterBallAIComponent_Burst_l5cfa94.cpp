// CInfesterBallAIComponent's unit (898): the ball bursts once. It stops, fires a shock wave at the owner's
// position, sets an id on the owner's timeline and schedules the owner's removal.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CShockWaveComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTimelineCalls.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkInfesterBallKey_b60;
extern UnkInfesterBallKey_b60 g_unk_710164a120;  // reached through the GOT

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726ecb60;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726ecb68;

// The kind-5 parameter block, with both of its trailing flags.
struct UnkParams5_l5cfa94 {
    void** vtable;
    base::math::CVector3D field_0x8;
    bool field_0x14;
    u8 pad_0x15[3];
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    void* field_0x20;
    void* field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38;
    u8 field_0x39;
    u8 field_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

// The attack component's tunables (g_tunable_char_class_attack_component).
struct UnkAttackTunables_l5cfa94 {
    u8 pad_0x0[0x43c];
    f32 burst_damage;  // 0x43c
};

struct UnkInfesterTuning_l5cfa94 {
    u8 pad_0x0[0x510];
    f32 radius;  // 0x510
    f32 field_0x514;
    f32 field_0x518;
};

struct UnkPoint_l5cfa94 {
    f32 x;
    f32 y;
    f32 z;
};

// The shock wave description fn_71009f35b0 builds and fn_71003cc474 destroys.
struct UnkShockWaveDesc_l5cfa94 {
    u8 pad_0x0[0x8];
    u8 damage[0xb8];                        // 0x8
    base::global::StringPoolEntry* effect;  // 0xc0: a string id
    u8 pad_0xc8[0x10c - 0xc8];
    u32 kind;  // 0x10c
    u8 pad_0x110[0x4];
    UnkPoint_l5cfa94 position;  // 0x114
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
    u8 pad_0x1b8[0x210 - 0x1b8];

    UnkShockWaveDesc_l5cfa94() { fn_71009f35b0(reinterpret_cast<char*>(this)); }
    ~UnkShockWaveDesc_l5cfa94() { fn_71003cc474(reinterpret_cast<UnkShockWaveMember*>(this)); }

    CStrId& Effect() { return reinterpret_cast<CStrId&>(effect); }
    CStrId& Name() { return reinterpret_cast<CStrId&>(name); }
};
static_assert(sizeof(UnkShockWaveDesc_l5cfa94) == 0x210, "");

struct UnkShockWaveDesc_l4697e8;

// The ball's state at +0x146d0.
struct UnkInfesterState_l5cfa94 {
    UnkInfesterTuning_l5cfa94* tuning;  // 0x0
    u8 pad_0x8[0x2c];
    bool burst;  // 0x34
    u8 pad_0x35[3];
    u32 state;  // 0x38
    u8 pad_0x3c[2];
    bool field_0x3e;
};

struct UnkInfesterBallAI_l5cfa94 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x146d0 - 0x38];
    UnkInfesterState_l5cfa94 ball;  // 0x146d0
};
static_assert(__builtin_offsetof(UnkInfesterBallAI_l5cfa94, ball) == 0x146d0, "");

// Sets the burst's effect and returns the damage that goes with it.
static inline f32 SetEffect(UnkShockWaveDesc_l5cfa94* desc) {
    desc->Effect() = g_unk_71726ecb60;
    return reinterpret_cast<const UnkAttackTunables_l5cfa94&>(g_tunable_char_class_attack_component).burst_damage;
}

void fn_71005cfa94(UnkInfesterBallAI_l5cfa94* self, bool flag) {
    if (self->ball.burst)
        return;
    UnkInfesterState_l5cfa94& ball = self->ball;
    if (!flag)
        ball.field_0x3e = true;
    if (ball.state != 2)
        ball.state = 2;

    base::reflection::UnkReflTypeIdArg mask;
    UnkParams5_l5cfa94 params;
    params.field_0x1c = 0;
    params.field_0x8 = {};
    params.field_0x14 = false;
    params.field_0x20 = nullptr;
    params.field_0x28 = nullptr;
    params.field_0x30 = 0;
    params.field_0x34 = 5;
    params.vtable = g_unk_7101a25b10 + 2;
    params.field_0x39 = 0;
    params.field_0x3d = 0;
    params.field_0x3a = 1;
    params.field_0x3b = 1;
    fn_71006f4b0c(self->actor->field_0x298, &params, 0);
    ball.burst = true;

    UnkShockWaveDesc_l5cfa94 desc;
    AssignRef(&desc.owner, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->actor)));
    UnkInfesterTuning_l5cfa94* const& tuning = ball.tuning;
    desc.Name() = g_unk_71726ecb68;
    UnkActor* actor = self->actor;
    UnkPoint_l5cfa94 position = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    desc.position = position;
    desc.field_0x120 = false;
    const UnkInfesterTuning_l5cfa94* values = tuning;
    desc.radius = values->radius;
    desc.field_0x130 = values->field_0x514;
    desc.field_0x134 = values->field_0x518;
    desc.kind = 1;
    fn_71008c1538(reinterpret_cast<UnkRequest*>(desc.damage), SetEffect(&desc));
    desc.tinted = false;
    fn_71009f51f8(reinterpret_cast<UnkShockWaveDesc_l4697e8*>(&desc), self->actor);

    if (auto* timeline = static_cast<UnkTimelineComponent*>(self->actor->field_0x2e8)) {
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, reinterpret_cast<const u64*>(&g_unk_710164a120), &mask.id, false, -1.0f);
    }
    fn_7100d7b054(self->actor, 0.1f);
}
