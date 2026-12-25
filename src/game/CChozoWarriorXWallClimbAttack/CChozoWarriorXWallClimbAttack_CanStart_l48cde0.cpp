// CChozoWarriorXWallClimbAttack unit: whether the wall climb attack can start (the owner is alive, its AI
// is not too high, it faces the target or no cutscene runs, and the wall distance allows it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttack.h"
#include "game/CChozoWarriorAIComponent.h"
#include "game/CChozoWarriorAttack.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::global::CRntString;
using base::math::CVector3D;
using base::reflection::CClass;

// The name an attack reports (fn_7100360890): a counted entry whose key is at +0x30.
struct UnkAttackName_l48cde0 {
    u8 pad_0x0[0x30];
    s64 key;  // 0x30
    u8 pad_0x38[0xc];
    s32 reads;  // 0x44
};

struct UnkWallClimbLife_l48cde0 {
    u8 pad_0x0[0x54];
    f32 life;  // 0x54
};

struct UnkWallClimbAI_l48cde0 {
    virtual const CClass* vf_0x0();
    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x149a4 - 0x38];
    f32 height;  // 0x149a4
};
static_assert(__builtin_offsetof(UnkWallClimbAI_l48cde0, height) == 0x149a4, "layout");

struct UnkWallClimbOwner_l48cde0 {
    u8 pad_0x0[0x38];
    u8 transform[0xc];  // 0x38
    f32 x;              // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x168];
    UnkWallClimbLife_l48cde0* life;  // 0x1d0
    u8 pad_0x1d8[0x68];
    UnkWallClimbAI_l48cde0* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkWallClimbOwner_l48cde0, ai) == 0x240, "layout");

struct UnkWallClimbAttack_l48cde0 {
    u8 pad_0x0[0x8];
    UnkWallClimbOwner_l48cde0* owner;  // 0x8
};

static inline CVector3D Pos(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline CVector3D Pos(const UnkWallClimbOwner_l48cde0* owner) {
    return {owner->x, owner->y, owner->z};
}

static inline const base::math::Matrix44& Matrix(UnkWallClimbOwner_l48cde0* owner) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->transform));
}

// Counts a read of the name and gives its key.
static inline s64 Key(UnkAttackName_l48cde0* const* name) {
    ++(*name)->reads;
    return (*name)->key;
}

// Whether the name an attack reports is this one.
static inline bool IsNamed(const u64* attack_name, const CRntString& wanted) {
    auto* name = reinterpret_cast<UnkAttackName_l48cde0* const*>(attack_name);
    ++(*name)->reads;
    return Key(name) == static_cast<s64>(wanted.key);
}

// CLEANUP(steering): barrier: keeps the second height test after the cutscene query
bool fn_710048cde0(UnkWallClimbAttack_l48cde0* self, void* arg, u32 mode) {
    if (!fn_7100493b00(static_cast<void*>(self), arg, mode))
        return false;
    UnkWallClimbOwner_l48cde0* owner = self->owner;
    if (owner->life && !(owner->life->life > 0.0f))
        return false;
    UnkWallClimbAI_l48cde0* ai = owner->ai;
    if (!ai || !fn_710009d50c(ai->vf_0x0(), fn_710048db44()))
        return true;

    f32 y = ai->actor->field_0x54;
    f32 limit = ai->height + 50.0f;
    if (y > limit)
        return false;
    UnkWarriorAI* warrior = reinterpret_cast<UnkWarriorAI*>(ai);
    if (CChozoWarriorAIComponent_IsTargetHighEnoughToForceGlaiveSpinAttack(warrior)) {
        bool in_cutscene = fn_7100df5630(g_unk_7101d47310);
#if defined(__aarch64__)
        // Keeps the height test below from being folded into the one above.
        asm("" : "+w"(y));
#endif
        if (y > limit)
            return false;
        if (in_cutscene)
            return false;
    } else {
        UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
        CVector3D d = Pos(target) - Pos(self->owner);
        f32 length = Length(d);
        if (!target)
            return false;
        f32 inv = 1.0f / (length + 0.0001f);
        d.z *= inv;
        d.y *= inv;
        d.x *= inv;
        const base::math::Matrix44& m = Matrix(self->owner);
        f32 mx = m.m[2];
        f32 my = m.m[6];
        f32 mz = m.m[10];
        if (!(d.x * mx + d.y * my + d.z * mz >= 0.0f))
            return false;
    }

    u32 result = 0;
    f32 wall = 0.0f;
    fn_71010fc778(ai, &wall);
    if (wall > 200.0f) {
        f32 reach = 0.0f;
        fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(ai), &reach);
        UnkScorpiusAI_b69a4* attacks = reinterpret_cast<UnkScorpiusAI_b69a4*>(ai);
        if (!(reach < wall) || CChozoWarriorAIComponent_IsTargetHighEnoughToForceGlaiveSpinAttack(warrior) ||
            (fn_7101105970(attacks) &&
             IsNamed(fn_7100360890(static_cast<CAttack*>(fn_7101105970(attacks))),
                     CRntString("CHOZO_WARRIOR_X_GLAIVE_SPIN_ATTACK"))))
            result = 1;
    }
    return result != 0;
}
