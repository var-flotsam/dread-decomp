#pragma once

// CCharacterMovement: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1445,
// 0x71009754a4-0x710097aa78). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "game/UnkXformNode.h"
#include "base/math/CVector.h"
#include "types.h"

struct UnkMoveSource_l9788f4;
struct UnkMoveState_l9788f4;
struct UnkContact_l9778e8;
struct UnkMoveState_l9778e8;
struct UnkMorphBall_l94b548;
struct UnkProbeHit_l94b548;
struct UnkBody_l9e13b4;
struct UnkOwner_l9e13b4;
struct UnkCharacterMovement;
struct UnkCollisionHit;
struct UnkCharacterMovementOwner_ovb0021;
struct UnkGrappleTarget;
struct UnkAIReach;
struct UnkFlagged;
struct UnkMove_b152;
struct UnkPlace;
struct UnkShape;
struct UnkVec3Bits;
UnkShape* fn_7100976588(UnkFlagged* flagged);
bool fn_7100979ef0(void* tracked);
f32 fn_7100977b20(void*);
f32 fn_7100977bec(UnkFlagged*);
UnkAIReach fn_7100977b90(void* tracked);
void CCharacterMovement_SetOwnerPositionDroppedToGround(char* self, const void* arg);  // Reads three words at `arg`.
void fn_71009796dc(UnkMove_b152* self);
UnkVec3Bits fn_7100979a60(UnkPlace* place);
bool fn_7100976c94(UnkGrappleTarget* target, const base::math::Vector3* pos, u32 value, void* arg, u32 flag, f32 offset);
void fn_710097973c(UnkCharacterMovementOwner_ovb0021* self);
// The collision probe along `dir` from the shape placed at `pos`: whether it hits a surface whose normal's
// dot with `dir` is at most `max_dot`, with the point and the hit.
bool fn_7100977e50(UnkCharacterMovement* self, f32 max_dot, f32 extra, f32 step, f32 back, u32 mask, const base::math::CVector3D* pos, base::math::CVector3D* out_point, UnkCollisionHit* out_hit, const base::math::CVector3D* dir);
void fn_7100978aa8(UnkBody_l9e13b4* body, UnkOwner_l9e13b4* owner, f32 dt);
void fn_710097a664(UnkMorphBall_l94b548* self, UnkProbeHit_l94b548* hit);
extern void* g_unk_7101a854c8[];

// The movement as its request builders read it (CCharacterMovement_Movement_ovb0021.cpp).
struct UnkTrackMovement_ovb0021;
struct ActionInsertRequest;
// Build the animation requests of the CCharClassToRelaxTrack and of the CCharClassToRunTrack.
ActionInsertRequest fn_71009767f4(UnkTrackMovement_ovb0021* self, bool forced);
ActionInsertRequest fn_7100976944(UnkTrackMovement_ovb0021* self, bool forced);
struct UnkMoveBody_l9698f8;
void fn_7100978c24(UnkMoveBody_l9698f8* body, void* velocity, void* v, f32 k);
void fn_710097762c(UnkContact_l9778e8* contact, void* b, void* a, void* d, UnkMoveState_l9778e8* state, void* extra);
void fn_71009788f4(UnkMoveState_l9788f4*, f32, const UnkMoveSource_l9788f4*);
void fn_7100978f18(void* source, void* target);
