#pragma once

// CWeaponMovement: functions of this translation unit that other files call (tools/tu_map.py unit 1624,
// 0x7100ac6c44-0x7100ac88dc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkComponent_0x5b8_ac2e00;
struct UnkGrappleBeamHit_ovb0047;
struct UnkGrappleHitData_ovb0047;
struct UnkSphereList;
struct UnkComponent_0x5b8;
struct UnkSplash_b59a4;
struct UnkActor;
struct UnkHitInfo;
// The part number a hit on `actor` names: from the collision object's name ("husk<n>" negated, "hit<n>").
s32 fn_7100ac6ed0(UnkActor* actor, const UnkHitInfo* hit);
void CWeaponMovement_Construct(UnkComponent_0x5b8* self);  // Derived classes call it as their base's constructor.
s32 fn_7100ac82c0(UnkSplash_b59a4* self, void* other);  // Returns 1 when the hit was taken.
UnkSphereList* fn_7100ac73b0();
bool fn_7100ac79d8(void* self, void* actor, void* info);
char* fn_7100ac77c0();
s32 fn_7100ac7f08(UnkGrappleBeamHit_ovb0047* self, void* object, UnkGrappleHitData_ovb0047* hit, void* extra);
bool fn_7100ac7db8(UnkGrappleBeamHit_ovb0047* self, base::reflection::ReflectedObject* tiles, void* a, void* b, UnkGrappleHitData_ovb0047* hit);
void fn_7100ac72a4(UnkComponent_0x5b8_ac2e00* self);
