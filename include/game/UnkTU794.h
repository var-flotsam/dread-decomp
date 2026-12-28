#pragma once

// UnkTU794: functions and globals of this translation unit that other files use (tools/tu_map.py unit 794,
// 0x71005005f8-0x7100501ea4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/snd/SoundHandle.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkDoorLifeOwner_b56;
struct UnkDoorLifePart_b56;
UnkDoorLifePart_b56* fn_71005012bc(UnkDoorLifeOwner_b56* owner);
extern base::global::CStrId g_unk_71726dda50;

// What an EMMI's wave shot reads of its tunables (g_tunable_emmy_ai_component, game_s2/UnkChargeComponent.h).
struct UnkWaveTunables {
    u8 pad_0x0[0x84];
    f32 field_0x84;  // the time between shots
    f32 field_0x88;  // the time a shot charges
    u8 pad_0x8c[0x4];
    f32 field_0x90;  // how far the shooter may be from the point it aims at (negative: anywhere)
    f32 field_0x94;
    bool field_0x98;  // whether a shot lights the screen up
    u8 pad_0x99[0xf];
    f32 field_0xa8;
    u8 pad_0xac[0x4];
    f32 field_0xb0;  // the sounds' near and far distances
    f32 field_0xb4;
    f32 field_0xb8;  // the target's speeds the wave's own is scaled between
    f32 field_0xbc;
    f32 field_0xc0;
};

struct UnkWaveOwner {
    void** vtable;
    bool vf_0x2f8() { return reinterpret_cast<bool (*)(UnkWaveOwner*)>(vtable[0x2f8 / 8])(this); }
};

// The part of an EMMI's AI that charges and fires its wave (UnkUnit794_A3_b70 in the callers).
struct UnkWaveShooter {
    UnkWaveOwner* owner;
    UnkActor* actor;
    u8 pad_0x10[0x8];
    f32 wait;         // 0x18
    f32 charge;       // 0x1c
    f32 field_0x20;
    bool field_0x24;
    u8 pad_0x25[0x3];
    base::math::Vector3 target;  // 0x28
    f32 field_0x34;
    base::snd::SoundHandle sound;  // 0x38
};
static_assert(__builtin_offsetof(UnkWaveShooter, sound) == 0x38, "UnkWaveShooter layout");
void fn_7100501398(UnkWaveShooter* self);

// The eye's node on the EMMI's model.
extern const u64 g_unk_7101649d20;

// Where an EMMI's eye is: 50 units along its node's axis, else the actor's place.
static inline base::math::Vector3 EyePosition(UnkActor* actor) {
    base::math::Vector3 eye(actor->field_0x44, actor->field_0x54, actor->field_0x64);
    base::math::Matrix44 node = {};
    node.m[15] = 1.0f;
    node.m[10] = 1.0f;
    node.m[5] = 1.0f;
    node.m[0] = 1.0f;
    if (fn_71011735e8(static_cast<UnkEntity*>(actor->field_0x228), &g_unk_7101649d20, &node, 0)) {
        const base::math::CVector3D place = {node.m[3], node.m[7], node.m[11]};
        const base::math::CVector3D ahead = place + base::math::CVector3D{node.m[0], node.m[4], node.m[8]} * 50.0f;
        eye.x = ahead.x;
        eye.y = ahead.y;
        eye.z = ahead.z;
    }
    return eye;
}
