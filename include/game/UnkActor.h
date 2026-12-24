#pragma once

// An actor as the hand-written AI sources (game_s2, game_s7, game_hi) see it: a vtable whose slot 0xd0
// sets the position, a transform at +0x38 (the Transform of game/UnkXformNode.h, whose translation column the callers read directly
// as the three floats at +0x44, +0x54 and +0x64), component and object slots from +0x1b8 to
// +0x2e8, and the target slot at +0x290 that fn_7100d7c990 below follows. Only the members the
// hand-written callers share are spelled out; inferred names, layouts and comments are unchecked unless marked.

#include "types.h"

class CLifeComponent;
struct UnkAttackComponent;
struct UnkCollisionContainer;
struct UnkInventory;
struct UnkPlayerMovementCache;
namespace base::math { struct Vector3; }

struct UnkActor {
    void** vtable;
    u8 pad_0x8[0x28];
    u8 field_0x30[0x8];
    u8 field_0x38[0xc];  // the transform; fn_710002614c returns its matrix
    f32 field_0x44;      // translation x
    u8 pad_0x48[0xc];
    f32 field_0x54;      // translation y
    u8 pad_0x58[0xc];
    f32 field_0x64;      // translation z
    u8 pad_0x68[0x150];
    void* field_0x1b8;   // tested with fn_7101161088
    CLifeComponent* field_0x1c0;  // the life component: fn_7101161088 (CLifeComponent's unit) tests it, and
                                  // fn_710116a170 and fn_7101167da0 (CPlayerLifeComponent's) take the player's
    u8 pad_0x1c8[0x8];
    void* field_0x1d0;   // the Shelmit's grab tests two flag bits at +0x248 of it
    void* field_0x1d8;
    u8 pad_0x1e0[0x10];
    void* field_0x1f0;   // the follow-path actions copy a position from its +0x40 (game/UnkSource.h); the Shelmit
                         // grab reads it as a blend movement, Kraid as a record
    void* field_0x1f8;   // answers vf_0x2d8 (a tracked entry) and fn_7100979a60 (a position)
    UnkPlayerMovementCache* field_0x200;  // the movement: the player's goes to fn_71010d7a6c and fn_71010d7aac
                                          // (the unit tools/tu_map.py names after CPlayerMovement)
    void* field_0x208;   // queried with fn_71009e12d0, fn_71009e8590, fn_71009e75e8
    void* field_0x210;   // tested for null beside field_0x208 (fn_710069f92c)
    void* field_0x218;
    void* field_0x220;   // the character class: tracks are looked up in it (fn_71011771e0, fn_710117b348)
    void* field_0x228;   // what shape queries run against (fn_71011735e8)
    u8 pad_0x230[0x10];
    void* field_0x240;   // the AI component (its class is tested against the *AIComponent getters)
    u8 pad_0x248[0x10];
    void* field_0x258;
    void* field_0x260;
    u8 pad_0x268[0x8];
    UnkInventory* field_0x270;
    UnkAttackComponent* field_0x278;  // the attack component (game/UnkAttackComponent.h)
    void* field_0x280;   // the effects and parts the actor shows (fn_7101152988, fn_7101152b90)
    u8 pad_0x288[0x8];
    void* field_0x290;   // the target slot: its +0x40 is the WeakHandle (game_s2/WeakHandle.h) of the target
    void* field_0x298;
    UnkCollisionContainer* field_0x2a0;  // the collision container (game/UnkCollisionRecord.h)
    void* field_0x2a8;
    void* field_0x2b0;
    u8 pad_0x2b8[0x10];
    void* field_0x2c8;
    u8 pad_0x2d0[0x10];
    void* field_0x2e0;
    void* field_0x2e8;
    u8 pad_0x2f0[0x8];
    void* field_0x2f8;
    u8 pad_0x300[0x7c];
    f32 field_0x37c;     // a radius (fn_710049eb04 adds the two actors')

    // vtable slot 0xd0: places the actor at `pos` (the callers pass true).
    void vf_0xd0(const base::math::Vector3* pos, bool flag) {
        reinterpret_cast<void (*)(UnkActor*, const base::math::Vector3*, bool)>(vtable[0xd0 / 8])(this, pos, flag);
    }
};
static_assert(sizeof(UnkActor) == 0x380, "UnkActor placeholder layout");
static_assert(__builtin_offsetof(UnkActor, field_0x1c0) == 0x1c0, "UnkActor placeholder layout");
static_assert(__builtin_offsetof(UnkActor, field_0x200) == 0x200, "UnkActor placeholder layout");
static_assert(__builtin_offsetof(UnkActor, field_0x278) == 0x278, "UnkActor placeholder layout");

// The actor an actor is acting against: the target that its slot at +0x290 holds through a weak
// handle (null when the handle is empty), else the player (fn_7100dec788 of the game manager
// g_unk_7101d47310), unless the actor is the player itself. The definition is generated (src/lifted/).
UnkActor* fn_7100d7c990(UnkActor* actor);
