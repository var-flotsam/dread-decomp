#pragma once

// HeatableShield (inferred name; the script functions "CreateShield", "AddShieldCollider" and "SetTimeToStartHeatRecover"
// of CHeatableShieldComponent give the words): one shield of the component, 0xd0 bytes, kept by its name in the map at
// +0x40. CreateShield's function (fn_710086c218) fills it in, the component's update (fn_710086b378) heats and cools it,
// fn_710086e410 resets it, fn_710086dbb0 copies it and fn_710086e0ac destroys it. Where a member has no name, those
// functions say no more of it than that it is there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

class CActor;

struct HeatableShield {
    base::global::CStrId name;
    u32 material;                                               // 0x8: the material of the model that shows the heat
    base::global::CStrId field_0x10;
    base::global::CStrId heat_constant;                         // 0x18: the constant of it that is given the heat
    base::global::CRntVector<base::global::CStrId> colliders;   // 0x20: AddShieldCollider adds one (fn_710086d380)
    base::global::CStrId field_0x48;
    f32 heat;                                                   // 0x50: 0 when cold; at 1 the shield breaks
    f32 time_since_heated;                                      // 0x54: the shield cools once it is long enough
    f32 field_0x58;
    f32 field_0x5c;                                             // 0x5c: a hit (fn_710086bf60) sets it; the update tests it for 1
    f32 cold_time;                                              // 0x60: counted up while the shield is cold and its owner not in a grab
    u32 field_0x64[5];
    // 0x78 to 0x98: the tunable class that says how the shield behaves, and the names of its tunables; each is empty
    // where the component's own tunable counts (0x80's is not read by the functions above).
    base::global::CStrId tunable_class;
    base::global::CStrId field_0x80;
    base::global::CStrId time_to_start_recover_tunable;         // 0x88: SetTimeToStartHeatRecover's (fn_710086d530)
    base::global::CStrId recover_speed_tunable;                 // 0x90
    base::global::CStrId enabled_tunable;                       // 0x98
    bool field_0xa0;
    bool broken;                                                // 0xa1
    bool enabled;                                               // 0xa2: the update passes over a shield that is not
    bool field_0xa3;
    base::snd::SoundHandle break_sound;                         // 0xa8
    base::snd::SoundHandle heat_sound;                          // 0xb8: its loudness follows heat
    CActor* owner;                                              // 0xc8
};
static_assert(sizeof(HeatableShield) == 0xd0, "HeatableShield layout");
static_assert(__builtin_offsetof(HeatableShield, heat) == 0x50, "HeatableShield::heat");
static_assert(__builtin_offsetof(HeatableShield, tunable_class) == 0x78, "HeatableShield::tunable_class");
static_assert(__builtin_offsetof(HeatableShield, break_sound) == 0xa8, "HeatableShield::break_sound");

// A callback given a shield (fn_710086d6b8).
using HeatableShieldCallback = base::DeferredCallback<HeatableShield*>;

// The function the component asks what to do with a shield that is hot through, with its context: at 1 the update
// (fn_710086b378) breaks the shield, as it does when there is no function; it treats 2 apart and leaves the shield
// alone at anything else.
struct HeatableShieldQuery {
    void* context;
    u32 (*fn)(void* context, HeatableShield* shield);
};
static_assert(sizeof(HeatableShieldQuery) == 0x10, "HeatableShieldQuery layout");
