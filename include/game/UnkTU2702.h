#pragma once

// UnkTU2702: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2702,
// 0x71010f41a0-0x71011173fc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace base::reflection {
struct ReflectedObject;
}
struct UnkIdValue_l0f41a0 {
    base::global::CStrId id;
    u32 value;
};
struct UnkIdValueTable_l0f41a0 {
    UnkIdValue_l0f41a0 entries[10];
};
// A list of pairs, passed by value as a std::initializer_list is (first element, count); <initializer_list>'s own
// cannot be built from a pointer, which the caller has.
struct UnkIdValueList_l0f41a0 {
    const UnkIdValue_l0f41a0* first;
    u64 count;
    u64 size() const { return count; }
    const UnkIdValue_l0f41a0* begin() const { return first; }
    const UnkIdValue_l0f41a0* end() const { return first + count; }
};
// Fills the table of ten pairs from the list; a longer list is ignored.
void fn_71010f41a0(UnkIdValueTable_l0f41a0* self, UnkIdValueList_l0f41a0 items);
// The component's path ends: the higher (fn_71010fc5fc) and the lower (fn_71010fc554) height.
bool fn_71010fc5fc(base::reflection::ReflectedObject* component, f32* out);
bool fn_71010fc554(base::reflection::ReflectedObject* component, f32* out);
#include "base/reflection/TypeObject.h"

struct UnkAIComponent_CAIComponent;
struct UnkAIPathCandidates;
struct UnkAIPathPoint_CAIComponent;
struct UnkAICall_b0143;
struct UnkAIResult_b0143;
struct UnkCoreXAI_A2_b73;
struct UnkCoreXQuery_A2_b73;
struct UnkAIJ_b0144;
struct UnkQuetzoaPart_l64b884;
struct UnkTree;
struct UnkIdKindKey;
struct UnkPathAI_ovb0146;
struct UnkGroundAI_ovb0146;
struct UnkPathList_ovb0146;
struct UnkAnimFlags_l38ce9c;
struct UnkAnimKey_l38ce9c;
struct UnkInPathPatrolAI_l38ce9c;
struct UnkYamplotXAIView_l6f2de0;
struct UnkYamplotXCandidate_l6f2de0;
struct UnkYamplotXPosOverride_l6f2de0;
struct UnkStatics_7101116680;
struct UnkMeleeRequest_l1065bc;
struct UnkMeleeSelf_l1065bc;
struct UnkLiquidPoolActorPart_ovb0075;
struct UnkSluggerPos;
struct UnkQuetzoaDodgeAI_A3_b76;
struct UnkNavMeshHits;
struct UnkNavQuery_b0080;
struct UnkYamplotNav_b0080;
struct UnkCaterzillaAIScale_b49;
struct UnkCaterzillaOut_b49;
struct UnkNavComponent;
struct UnkNavGroupInfo;
struct UnkAIBB_b0144;
struct UnkPropertyName;
struct UnkAIComponent;
struct UnkAabb;
struct UnkBigFistAI3_ovb0050;
struct UnkBigFistKind_ovb0050;
struct UnkBigFistLimit_ovb0050;
struct UnkBoundsComponent;
struct UnkBtAI_A2_b76;
struct UnkChozoRobotSoldierAI_b66a2;
struct UnkChozoWarriorAI_b66a2;
struct UnkCompared_0x48;
struct UnkComponent_7100286798;
struct UnkDaivoArg_b46a1;
struct UnkEmmyCaveAIStart_b49;
struct UnkEntry;
struct UnkEntryVector;
struct UnkGoliathAI_b55;
struct UnkGoliathAI_b58a3;
struct UnkGoliathHitInfo_b55;
struct UnkGoliathHitTarget_b55;
struct UnkKraidAI2;
struct UnkKraidRequest;
struct UnkNailongAI_b46a2;
struct UnkNailongMsg_b46a2;
struct UnkQuetzoaAIComponent;
struct UnkQuetzoaOther_ovb0134;
struct UnkQuetzoaXAI_ovb0134;
struct UnkScorpiusAI_b69a4;
class UnkSelf_7100369c44;
struct UnkSluggerAI;
struct UnkSluggerEvent;
struct UnkWarLotusAI;
struct UnkRobotSoldierAI_A2_b69;
bool fn_71011057fc(UnkRobotSoldierAI_A2_b69* ai);
struct CAttack;
struct UnkAttackListSelf_b0143;
// The attack of the list named `name`.
CAttack* fn_7101105148(UnkAttackListSelf_b0143* self, const char* name);
void fn_710110cca4(void*, void*);
void fn_71010ff2b8(char* self);
void fn_7101105c90(UnkKraidAI2* self, void* arg, UnkKraidRequest* request);
void fn_7101105c94(UnkWarLotusAI* self);
u32 fn_71011061ac(UnkGoliathAI_b55* self, u32* out, void* arg2, UnkGoliathHitInfo_b55* info, UnkGoliathHitTarget_b55** hit);
bool fn_71010fc68c(UnkGoliathAI_b58a3* ai, f32* out);  // False when it has no value for `out` (its callers test it).
bool fn_71010fc778(void*, f32*);
u32 fn_7101105e44(UnkSluggerAI* self, UnkSluggerEvent* event);
void fn_7101108124(UnkQuetzoaAIComponent* self, void* arg);
void* fn_7101109df4(UnkScorpiusAI_b69a4* ai, void* id);
u32 fn_7101111dc8(UnkNailongAI_b46a2* self, UnkNailongMsg_b46a2* msg);
bool fn_71010fc284(UnkChozoWarriorAI_b66a2* self, f32* out);
bool CAIComponent_GetPathFirstLegStartX(UnkChozoWarriorAI_b66a2* self, f32* out);
void fn_710110f8ac(void* self, void* object);
void fn_71010f813c(UnkBtAI_A2_b76* self);
void fn_71010fa828(UnkAIComponent* object);
void* fn_71010fb398(UnkComponent_7100286798* self);
bool fn_71010fc39c(void*, f32*);
bool fn_71010fc864(UnkBigFistAI3_ovb0050* self, UnkBigFistKind_ovb0050* kind, UnkBigFistLimit_ovb0050* min, UnkBigFistLimit_ovb0050* max);
void fn_71011000e0(UnkSelf_7100369c44* self, f32 dt);
struct UnkAI_l103aa8;
void fn_7101103aa8(UnkAI_l103aa8* self, f32 dt);
void fn_71011061d0(UnkBoundsComponent* self, UnkAabb* out);
void fn_7101108004(UnkAIBB_b0144* self, void* arg);
struct UnkReactAI_l108c9c;
bool fn_7101108c9c(UnkReactAI_l108c9c* self, UnkDaivoArg_b46a1* arg);
void fn_710110bb4c(UnkQuetzoaXAI_ovb0134* self, UnkQuetzoaOther_ovb0134* other, u32 id, bool flag);
bool fn_710110f3cc(UnkChozoRobotSoldierAI_b66a2* self, u16 id, u32 a2, void* a3, void* a4, void* a5, u32 a6, u32 a7);
void fn_710110fae4(void* emmy, void* block);
void fn_7101112ab0(void* self);
bool fn_71011136b8(const UnkCompared_0x48* a, const UnkCompared_0x48* b);
void fn_7101114588(UnkEntryVector* v, const UnkEntry* value);
extern u8* g_unk_7172a062e0 __attribute__((visibility("hidden")));
void fn_710111094c(base::reflection::ReflectedObject* ai, u32 value);
// Stores the reflected value `b` under the property name `a` in the AI's blackboard (+0x1260); returns false.
bool fn_710110a82c(char* self, void* a, void* b);
enum class ELOSMode : s32;
template <> base::reflection::CType base::reflection::TypeObject<ELOSMode>::object asm("g_type_ELOSMode");
extern UnkPropertyName g_unk_7172a06338 __attribute__((visibility("hidden")));
void* fn_7101105970(UnkScorpiusAI_b69a4* ai);
UnkNavGroupInfo* fn_710110c3d8(UnkNavComponent* component);
void fn_710110f318(UnkYamplotNav_b0080* self, u16 cell, UnkNavQuery_b0080* query, UnkNavMeshHits* hits);
void fn_7101111c24(UnkCaterzillaAIScale_b49* self, UnkCaterzillaOut_b49* out);
void fn_71010ff50c(UnkLiquidPoolActorPart_ovb0075* part, bool a, u32);
UnkSluggerPos fn_71011008a8(void* ai, u32 index);
void fn_7101105e14(UnkQuetzoaDodgeAI_A3_b76* self, f32 value);
struct UnkAIComponent_l10bc0c;
struct UnkAttackList_l10bc0c;
void fn_710110bc0c(UnkAIComponent_l10bc0c* self, UnkAttackList_l10bc0c& list, u32 id, u32 kind, s32 amount);
void fn_71010fa790(void* ai);
struct UnkResetAI_l0fa940;  // an AI component, as its reset reads it
void fn_71010fa940(UnkResetAI_l0fa940* self);  // resets the AI's placement state
struct UnkBoundsSelf_l1063a4;  // an AI component, as its bounds read it
struct UnkBox_l1063a4;
void fn_71011063a4(UnkBoundsSelf_l1063a4* self, UnkBox_l1063a4* out);  // the owner's bounds box
void fn_71011065bc(UnkMeleeSelf_l1065bc* self, s32 mode, UnkMeleeRequest_l1065bc* request, bool* out);
void fn_710110f744(void* self, void* object);
extern UnkStatics_7101116680 g_unk_7172a062c0 __attribute__((visibility("hidden")));
void fn_710110f97c(void* emmy, void* block);
// The AI component's base update: two virtual steps (slots 0x398 and 0x3a0), each passed the same arguments.
void fn_71011088ec(void* self, void* arg0, void* arg1);
bool fn_710110c83c(void* object);
bool fn_7101110964(UnkInPathPatrolAI_l38ce9c* ai, const base::global::CStrId* anim, const UnkAnimKey_l38ce9c* key, const UnkAnimFlags_l38ce9c* flags, f32 a, f32 b);
int fn_710110a6bc(UnkYamplotXAIView_l6f2de0* self, const UnkYamplotXCandidate_l6f2de0* candidates, const UnkYamplotXPosOverride_l6f2de0* over);
void fn_7101110330(UnkPathList_ovb0146* list, f32 step);
struct UnkRobotSoldierAI_A2_b69;
bool fn_710110583c(UnkRobotSoldierAI_A2_b69* self);
char* fn_71011065a8(char* p0, char* p1);
void fn_7101110030(UnkGroundAI_ovb0146* self);
void fn_71011104c0(UnkPathAI_ovb0146* self, UnkIdKindKey* key, f32* p);
UnkTree* fn_710110c498(UnkQuetzoaPart_l64b884* part);
void fn_71010ff6f4(UnkAIJ_b0144* self, u32 mode);
UnkCoreXQuery_A2_b73* fn_710110c438(UnkCoreXAI_A2_b73* self);
void* fn_71010ffe3c(UnkAICall_b0143* self, UnkAIResult_b0143* arg, bool flag);
bool fn_710110592c(char* p0, char* p1);
u64 fn_710110f224(char* p0);
u64 fn_710110f230(char* p0);
// Whether any slot of the component's slot set has both of its ids set.
struct UnkSlotSelf_l10a0a4;
bool fn_710110a0a4(UnkSlotSelf_l10a0a4* self);
bool fn_7101103080(UnkAIComponent_CAIComponent* self, void* path, UnkAIPathPoint_CAIComponent* point, UnkAIPathCandidates* candidates);
