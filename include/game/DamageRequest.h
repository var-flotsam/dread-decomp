#pragma once

// DamageRequest (inferred name; no reflection type, RTTI or string names it): the 0x100-byte record of one
// hit's damage, built in tools/tu_map.py unit 1370 beside the reflected enums EDamageType and
// EForcedDamageMode. Its constructor is fn_71008c0c74 (it sets the virtual table g_unk_7101a7e178 and the
// defaults, then resets through fn_71008c0e30), its copy constructor fn_71008c1090, its assignment
// 0x7100400364 and its destructor fn_71008c1558; fn_71008c16e0 swaps its two ends (source and target, the
// pointers at 0x60 and 0x98, the vectors at 0x78 and 0x84) and turns the value at 0x90 into one minus it.
// A life component takes one through its virtual slot 0x188 (CWeaponMovement's hit, fn_7100ac82c0; the queue
// CLifeComponent's update, fn_7101160078, empties) and destroys queued ones through the virtual destructor.
// Where a member's name rests on more than those functions, the comment says what.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "types.h"

struct WeakHandle;

enum class EDamageType : s32;
enum class EDamageStrength : s32;
enum class EForcedDamageMode : s32;

class DamageRequest {
public:
    virtual ~DamageRequest();

    // 0x8: the attacker. CWeaponMovement's reset (fn_7100ac7628) points it at its owner's weak handle, as
    // its hit (fn_7100ac7f08) does in the request it sends.
    WeakHandle* source;
    // 0x10: the one hit. fn_7100ac7f08 points it at the struck actor's weak handle.
    WeakHandle* target;
    bool field_0x18;
    // 0x1c: CWeaponMovement's set-up (fn_7100ac73c8) copies it from its class's eForcedDamageMode.
    EForcedDamageMode forced_damage_mode;
    bool field_0x20;
    bool field_0x21;
    bool field_0x22;
    bool field_0x23;
    bool field_0x24;
    bool field_0x25;
    bool field_0x26;
    bool field_0x27;  // true after a reset
    bool field_0x28;
    bool field_0x29;
    bool field_0x2a;  // true after a reset
    u32 field_0x2c;
    bool field_0x30;
    u64 field_0x38;  // with field_0x40, copied as one 16-byte value
    u64 field_0x40;
    bool field_0x48;
    bool field_0x49;  // set by fn_7100ac82c0 when it fills field_0x4c and field_0x50
    f32 field_0x4c;   // 1 after a reset
    f32 field_0x50;   // 0 after a reset
    f32 field_0x54;   // 1 after a reset
    f32 field_0x58;   // 1 after a reset
    void* field_0x60;  // fn_7100ac7f08: the collision object the hit struck
    s32 field_0x68;    // -1 by default and in fn_7100ac7f08's request
    // 0x6c: fn_7100ac7f08 copies the hit's point in.
    base::math::CVector3D position;
    base::math::CVector3D field_0x78;  // fn_7100ac7f08 copies the 12 bytes at +0x40 of the movement in
    // 0x84: fn_7100ac7f08 sets it to the hit's normal when the hit has one, else to the unit vector from the
    // attacker's position to the target's.
    base::math::CVector3D direction;
    f32 field_0x90;  // 0 in fn_7100ac7f08's request; fn_71008c16e0 turns it into 1 minus it
    u32 field_0x94;
    void* field_0x98;  // fn_7100ac7f08: its fourth argument
    base::global::CStrId field_0xa0;
    base::global::CStrId field_0xa8;
    // 0xb0: fn_7100ac73c8 copies it from its class's eDamageType.
    EDamageType damage_type;
    u32 field_0xb4;  // fn_7100ac73c8 copies it from the word at +0xc8 of CCharClassWeaponMovement
    // 0xb8: fn_7100ac73c8 builds it from its class's sDamageID (the text the property's getter,
    // fn_7100ab3a44, reads at +0x68 of the class) and looks `amount` up by it (fn_7100789f5c).
    base::global::CStrId damage_id;
    u32 field_0xc0;
    u32 field_0xc4;
    // 0xc8: fn_7100ac73c8 copies it from its class's eDamageStrength.
    EDamageStrength damage_strength;
    bool field_0xcc;
    u32 field_0xd0;
    bool field_0xd4;
    bool field_0xd5;  // true after a reset
    u64 field_0xd8;   // the constructor zeroes 0xd8 to 0xf0; neither a reset nor a copy touches them
    u64 field_0xe0;
    u64 field_0xe8;
    u8 pad_0xf0[0x4];  // nothing touches these bytes
    bool field_0xf4;
    bool field_0xf5;  // true after a reset
    bool field_0xf6;
    // 0xf8: the damage. fn_71008c1538 sets it, rounded towards zero to hundredths: from a damage id's value
    // (fn_7100789f5c), a tunable's damage or a scaled hit amount, by the callers; the life components read it.
    f32 amount;
};
static_assert(sizeof(DamageRequest) == 0x100, "DamageRequest layout");
static_assert(__builtin_offsetof(DamageRequest, forced_damage_mode) == 0x1c, "DamageRequest layout");
static_assert(__builtin_offsetof(DamageRequest, field_0x38) == 0x38, "DamageRequest layout");
static_assert(__builtin_offsetof(DamageRequest, field_0x60) == 0x60, "DamageRequest layout");
static_assert(__builtin_offsetof(DamageRequest, position) == 0x6c, "DamageRequest layout");
static_assert(__builtin_offsetof(DamageRequest, direction) == 0x84, "DamageRequest layout");
static_assert(__builtin_offsetof(DamageRequest, field_0x98) == 0x98, "DamageRequest layout");
static_assert(__builtin_offsetof(DamageRequest, damage_id) == 0xb8, "DamageRequest layout");
static_assert(__builtin_offsetof(DamageRequest, damage_strength) == 0xc8, "DamageRequest layout");
static_assert(__builtin_offsetof(DamageRequest, field_0xd8) == 0xd8, "DamageRequest layout");
static_assert(__builtin_offsetof(DamageRequest, field_0xf4) == 0xf4, "DamageRequest layout");
static_assert(__builtin_offsetof(DamageRequest, amount) == 0xf8, "DamageRequest layout");
