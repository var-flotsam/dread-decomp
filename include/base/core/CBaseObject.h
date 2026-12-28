#pragma once

// CBaseObject: functions of this translation unit that other files call (tools/tu_map.py unit 29,
// 0x7100023460-0x7100024fd4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkCameraCtrl;
struct UnkNode;
struct UnkNode_ldb40dc;
struct UnkNodeField;
namespace base::global {
struct CRntFile;
}  // namespace base::global
// Reads one field of a behaviour node from a runtime file.
bool fn_7100023d2c(UnkNode_ldb40dc* node, UnkNodeField* field, base::global::CRntFile* file);
void CBaseObject_ApplyDefaultValues(UnkNode* node);
void fn_7100023838(void* self);
void fn_710002384c(void* self);  // The base destructor of the unit's polymorphic elements.
bool fn_7100023d00(const UnkCameraCtrl* object, const base::reflection::CClass* cls);
s32 fn_7100024140(const base::reflection::CType* type);
const base::reflection::CType* fn_7100024324();
