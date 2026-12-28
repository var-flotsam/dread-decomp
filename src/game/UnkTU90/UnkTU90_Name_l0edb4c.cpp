// Unit 90 of tools/tu_map.py (no class hint): the version writer's start of a reflected value: an
// enum value (kind 2) is written first; a pointer value then writes its type's name as a CName.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CName.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkTU80.h"
#include "types.h"

using base::global::CName;
using base::global::CStrId;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::TypedValueRef;
using base::reflection::UnkTypedRef;

struct UnkWriter_b0202;

void fn_71000ed480(UnkWriter_b0202* self, const TypedValueRef* ref);

struct UnkWriteNode_l0edb4c {
    u8 pad_0x0[0xe0];
    s32 kind;  // 0xe0
    u8 pad_0xe4[0xc];
    ReflectedObject* object;  // 0xf0
};

s32 fn_71000edb4c(UnkWriter_b0202* self, UnkWriteNode_l0edb4c* node, const void* ref, const CType* type) {
    if (node->kind == 2) {
        UnkTypedRef value;
        fn_71000a174c(&value, ref);
        fn_71000ed480(self, reinterpret_cast<const TypedValueRef*>(&value));
    }
    ReflectedObject* object = node->object;
    CStrId name = base::global::CStrId::Empty();
    if (fn_710009d760(object, reinterpret_cast<const CType*>(fn_710009bedc()))) {
        if (!type)
            type = fn_710009c640(object);
        name = type->sName;
    }
    if (name.data != &g_string_pool->empty) {
        CName hashed(base::global::PrecomputedHash(), name.data->Key());
        TypedValueRef value = {base::reflection::ValueType<CName>(), &hashed};
        fn_71000ed480(self, &value);
    }
    return 1;
}
