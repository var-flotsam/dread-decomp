#pragma once

// CFlockingSwarmControllerComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1158,
// 0x7100737af0-0x7100744c80). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "types.h"

struct UnkFlockingSwarm_l73f888;
struct UnkSwarmMember_l73f888;
struct UnkController_l6504c0;
struct UnkMember_l6504c0;
struct UnkNodeKey_l6504c0;
struct UnkEntryList_fs;
struct UnkRedenkiSwarm_b46a2;
struct UnkArray_fs;
struct UnkGroup_fs;
struct UnkParent_71007455dc;
struct UnkRedenkiSwarmController;
struct UnkSwarmPoint_b65a4;
struct UnkSwarmRecord_b65a4;
struct UnkSwarmUpdate_b65a4;
struct UnkVec3Result;
void fn_710073f7bc(UnkRedenkiSwarmController* self, u32 value);
UnkParent_71007455dc* fn_7100739c64(UnkSwarmUpdate_b65a4* self);
UnkGroup_fs* fn_71007410a4(UnkArray_fs* array, u32 index);
void fn_7100737d4c(UnkSwarmRecord_b65a4* record, const UnkSwarmPoint_b65a4* point);
bool fn_710073fea8(UnkSwarmUpdate_b65a4* self, const UnkVec3Result* pos, UnkSwarmPoint_b65a4* out, f32 range);
void fn_7100737d58(UnkRedenkiSwarm_b46a2* object);
struct UnkFlockingSwarmController;
// The update step: the recorded positions age by `dt` (each that runs out is dropped), the clocks advance,
// then every member's position and target are refreshed before the members are steered (fn_710074124c).
void fn_7100741aa8(UnkFlockingSwarmController* self, f32 dt);
void fn_710073f888(UnkFlockingSwarmController* self);
struct UnkRedenkiSwarm_ovb0084;
struct UnkRedenkiScratch_ovb0084;
// Whether a route from `from` to `to` can be found.
bool fn_710073cbe4(UnkRedenkiSwarm_ovb0084* self, base::math::CVector2D* from, base::math::CVector2D* to,
                   UnkRedenkiScratch_ovb0084* scratch, bool flag);
// A member's record: three words, all zero in a new one.
struct UnkRec12_l738164 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
};
// Resizes the list to exactly `n` records.
void fn_7100738164(base::global::CRntVector<UnkRec12_l738164>* self, u32 n);
UnkEntryList_fs* fn_7100738c9c(UnkArray_fs* array, u32 index);
void fn_71007390d0(UnkController_l6504c0* self, UnkMember_l6504c0* member, const UnkNodeKey_l6504c0* key);
void fn_710073912c(UnkFlockingSwarm_l73f888* swarm, UnkSwarmMember_l73f888* member, s32 index);
