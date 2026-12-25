// Unit 72 (base::reflection::CClass): CClass's own reflected fields, the two keyed arrays "vctVariables"
// (its member fields) and "vctFunctions" (its functions), each at its offset in the class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::CVariable;

CVariable* fn_7100097378(CClass* cls, const u64& key, const CType* type);

// Adds a field named `name` of type `type` at `offset` in the class.
static inline void AddField(CClass* cls, CStrId name, const CType* type, u32 offset) {
    u64 key = name.data->Key();
    CVariable* field = fn_7100097378(cls, key, type);
    field->name = name;
    field->offset = offset;
}

void fn_71000961f4(CClass* cls) {
    AddField(cls, CStrId("vctVariables", true), reinterpret_cast<const CType*>(g_unk_7101d5faa0), 0xe8);
    AddField(cls, CStrId("vctFunctions", true), reinterpret_cast<const CType*>(g_unk_7101d60290), 0x110);
}
