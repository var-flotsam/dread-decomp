#pragma once

// UnkTU341: functions and globals of this translation unit that other files use (tools/tu_map.py unit 341,
// 0x710022739c-0x710024e2e8). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
//
// Names, layouts and comments in this file: (checked #1412)
#include "base/reflection/CClass.h"
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkActorArrayMapIter_b49a1;
struct ComponentMessage;
struct UnkActorParts_b52;
class UnkActor_7100233910;
struct UnkMatrix4_b0233;
struct UnkTeleporterObject_b0233;
struct UnkScenarioObject_ovb0032;
struct UnkScenario_ovb0032;
struct UnkEntry_b41a1;
struct UnkStruct_7100233684;
struct UnkEntityState;
struct UnkCaterzillaLink_ovb0054;
struct UnkCaterzillaLinks_ovb0054;
struct UnkStatics_710024cc40;
struct UnkActor_71002329e8;
struct UnkBoundObj;
struct UnkKeyMap_b60;
struct UnkKeyNode_b60;
struct UnkKeyedStrIdMapA_ovb0062;
struct UnkNameHolder_b0161;
struct UnkNodeMap_710025ad0c;
struct UnkNode_710025ad0c;
struct UnkPowerUpLifeEntry_b52;
struct UnkPowerUpLifeRef_b52;
struct UnkReflType;
struct UnkStruct_71002334fc;
struct UnkTreeNode;
void fn_7100232c68(void*);
void fn_71002334fc(UnkStruct_71002334fc*, bool);
void fn_7100232124(UnkBoundObj* obj);
UnkNameHolder_b0161* fn_7100232fcc(void* object);
void fn_71002486a8(UnkNodeMap_710025ad0c* map, UnkNode_710025ad0c* node);  // Destroys a node and frees it.
void fn_710023272c(void* actor);
void fn_710023298c(UnkTreeNode* self);
void fn_7100232938(void* entity);
void fn_71002329e8(UnkActor_71002329e8* self);
UnkPowerUpLifeRef_b52* fn_7100232f18(UnkPowerUpLifeEntry_b52* entry);
void fn_7100239e0c(char*);
void fn_710023ac4c(void* self);  // Sets the value at +0x10 to (self, the pointer at +0x8), or empties it.
UnkReflType* fn_710023e498();  // base::reflection::refl_GetType<CActorComponent*>.
void fn_71002430e8(UnkKeyMap_b60* map, UnkKeyNode_b60* node);
void* fn_7100246d70(void* self, const void* other);
void fn_7100248ce8(UnkKeyedStrIdMapA_ovb0062* self, u32 capacity);  // The keyed array's reserve.
extern void* g_unk_7101a20998[];  // The callback set's base vtable.
extern void* g_unk_7101a20950[];  // The callback set's vtable.
extern char g_unk_7101a20a30[];
extern char g_unk_7101a20a50[];
extern bool g_unk_717269c4d8;
extern UnkStatics_710024cc40 g_unk_717269f420 __attribute__((visibility("hidden")));
extern char g_unk_717269f450[] __attribute__((visibility("hidden")));
UnkCaterzillaLink_ovb0054* fn_7100247340(UnkCaterzillaLinks_ovb0054* links, u32 index);
void fn_7100232864(UnkEntityState* entity, bool value);
base::reflection::ReflectedObject* fn_7100233684(UnkStruct_7100233684* self);
// The component `owner` holds under `name` (its table at +0xa0), null when there is none.
base::reflection::ReflectedObject* fn_710023341c(void* owner, const base::global::CStrId& name);
void fn_7100246ba8(base::global::CRntVector<UnkEntry_b41a1>* self, const UnkEntry_b41a1* value);

// A 0x40-byte entry of the callback sets (src/game_71001e2acc/fn_71002475b0.cpp): its in-place
// destructor is the first virtual and its move constructor is fn_71002458a4.
struct UnkHalf_cu {
    virtual void vf_0x0();
    u8 data[0x38];
    UnkHalf_cu(UnkHalf_cu&& other) asm("fn_71002458a4");
};
static_assert(sizeof(UnkHalf_cu) == 0x40, "UnkHalf_cu layout");
extern char g_unk_7101a20a08[];
extern void* g_unk_7101a48270[];
void fn_71002337d0(UnkScenarioObject_ovb0032* object, UnkScenario_ovb0032* scenario);
void fn_710023ae38(void* self);
void fn_7100233f84(UnkTeleporterObject_b0233* object, UnkMatrix4_b0233* matrix, bool);
void fn_7100233910(UnkActor_7100233910* self, bool value);
void fn_71002328dc(UnkActorParts_b52* self);
namespace unk_static_init {
struct UnkEnumType;  // game_5821e4/UnkStaticInit.h: a reflected enum type object
}
// The reflected type base::global::CWeakPtr<CGameObject>: no enum, but declared as the conversions take a
// type.
unk_static_init::UnkEnumType* fn_7100231c1c();
void fn_7100233a38(void* object, ComponentMessage* command);
char* fn_7100231cf8(char* p0, char* p1);
void fn_71002324f0(void* entity);
void fn_71002325f8(void* entity);
void fn_710023c550(UnkActorArrayMapIter_b49a1* it);
