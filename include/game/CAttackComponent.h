#pragma once

// CAttackComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2706,
// 0x7101135a60-0x7101138930). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedDeferredSet.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkAttackComponent_l1368a0;
struct UnkDamageSource_l1368a0;
struct UnkHit_l1368a0;
struct UnkLinkOwner_ain;
struct UnkListener_ain;
struct UnkWeakTarget;

// The component's targets: fn_7101138188 removes one, fn_710113831c ends a walk over them.
using UnkAttackTargets = base::UnkCountedDeferredSet<void>;
void fn_7101138188(UnkAttackTargets* self, void* target);
void fn_710113831c(base::UnkCountedDeferredWalk<void>* walk);

// Handles a hit on an actor; the result says who took it (1 the life component, 6 an ability or the gun, 0 nobody).
struct UnkAttackComponent_l136bb4;
struct UnkHitActor_l136bb4;
struct UnkHitInfo_l136bb4;
s32 fn_7101136bb4(UnkAttackComponent_l136bb4* self, UnkHitActor_l136bb4* actor, UnkHitInfo_l136bb4* info, void* unused,
                  UnkWeakTarget* source);

bool fn_7101136308(void* object);
void fn_7101137c84(UnkLinkOwner_ain* owner, UnkListener_ain* listener);
extern void* g_unk_7101cb2cb8[];
extern void* g_unk_7101cb2ec0[];
// Sets the action an actor's attack component (+0x258) plays (the set-action events,
// src/game/CCharClassSetActionEvent).
struct UnkActionTimeline;
void fn_7101137a38(UnkActionTimeline* timeline, const base::global::CStrId* action, bool flag, u32 value, f32 time);
bool fn_71011368a0(UnkAttackComponent_l1368a0* self, UnkHit_l1368a0* hit, UnkDamageSource_l1368a0* query);
