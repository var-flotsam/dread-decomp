#pragma once

// CCameraComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2691,
// 0x71010df6c0-0x71010e7f8c). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/reflection/CClass.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkCamComp7_ovb5;
struct PropertyBag;
struct UnkBagPair;
struct UnkReceiver;
struct UnkStateList_71010e2278;
struct UnkCamComp2_ovb5;
struct UnkCamEntry_ovb5;
struct UnkCameraCtrl;
UnkCameraCtrl* fn_71010e389c(void* holder, void* key);
void fn_71010e41e0(UnkCamComp2_ovb5* self, UnkCamEntry_ovb5* entry, bool flag);
base::reflection::ReflectedObject* fn_71010e37f4(void* camera);
void fn_71010e4168(void* holder, const base::global::CStrId* id, bool flag);
void fn_71010e4a80(void* self, base::global::CStrId* id);
void fn_71010e46cc(void* object, bool value);
const base::reflection::CType* fn_71010df6c0();
void fn_71010e7a04(UnkStateList_71010e2278* list, u32 n);
extern char g_unk_7101cb1390[];
extern char g_unk_7101cb1510[];
extern char g_unk_7101cb1530[];
extern char g_unk_7172a045f0[] __attribute__((visibility("hidden")));
void fn_71010e560c(UnkReceiver* receiver, PropertyBag* bag, void* target, void* info, const UnkBagPair& a, const UnkBagPair& b);
void fn_71010e51e4(UnkCamComp7_ovb5* self);
void fn_71010e530c(char* p0, char* p1);
char* fn_71010e217c(char* p0);
