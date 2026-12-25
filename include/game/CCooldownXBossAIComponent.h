#pragma once

// CCooldownXBossAIComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 754,
// 0x71004cee70-0x71004d65b0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <initializer_list>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "types.h"

struct UnkMover;
struct UnkCooldownXAI_l4d4a98;
struct UnkCooldownXRecord_ovb0088;
struct UnkCooldownXBossAI_l4d43dc;
struct UnkCooldownActor_l4d43dc;
// The boss AI component and the actor whose timeline it sets (layouts in the definition's file).
void fn_71004d43dc(UnkCooldownXBossAI_l4d43dc* self, UnkCooldownActor_l4d43dc* actor);
void fn_71004d0b00(UnkCooldownXRecord_ovb0088* self);
extern void* g_unk_7101a3ed58[];

struct UnkCooldownXMsgAI_ovb0088;
void fn_71004d0cf4(UnkCooldownXMsgAI_ovb0088* self, bool a, bool b);
// The unit's static ids, laid out as one block (fn_71004d57f0 builds it).
struct UnkStatics_71004d57f0;
extern UnkStatics_71004d57f0 g_unk_71726d86d8 __attribute__((visibility("hidden")));

struct UnkIdList4_l4cee70;
// Fills `self` with up to four ids.
void fn_71004cee70(UnkIdList4_l4cee70* self, std::initializer_list<base::global::CStrId> list);
// Completes the list type, so a file that only takes the function's address still gives it its full type.
static_assert(sizeof(std::initializer_list<base::global::CStrId>) == 0x10, "a pointer and a count");
// Moves the attached actors and runs the timers, on the boss's AI as its definition lays it out.
struct UnkCooldownXBoss_l4d2258;
void fn_71004d2258(UnkCooldownXBoss_l4d2258* self, f32 dt);
void fn_71004d24d0(UnkMover* self, base::math::CVector3D* position, f32 scale);
void fn_71004d28cc(UnkCooldownXAI_l4d4a98* self);
