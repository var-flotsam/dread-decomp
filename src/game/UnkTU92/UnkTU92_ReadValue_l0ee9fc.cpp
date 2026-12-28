// Unit 92 (tools/tu_map.py): reads one value into a typed reference from the listing's current entry,
// by kind (0 and 2 through their own readers, 1 as the name of the entry's type).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkNoArg.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkListEntry_b0236.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;
#include "base/reflection/TypeObject.h"
#include "game/UnkListOwner_b0236.h"
template <> base::reflection::CType base::reflection::TypeObject<void>::object asm("g_type_void");

struct UnkReadArg_b0026;

bool fn_71000ee4e8(void* reader, u32 kind, UnkReadArg_b0026* arg, const base::global::CStrId* name);
// Neither reader is handed a first argument: the original leaves x0 as the call above returned it (the
// definition of fn_71000eed30 in UnkTU92_Reflist_ovb0236.cpp names it `u32 flag` and never reads it).
bool fn_71000eeae4(UnkNoArg, UnkListEntry_b0236* entry, UnkTypedRef* out);
bool fn_71000eed30(UnkNoArg, UnkListEntry_b0236* entry, UnkTypedRef* out);

// Copies the string id `name` into the value `dst` refers to.
inline bool ReadStrId(UnkTypedRef* dst, const base::global::CStrId* name) {
    const CType* type = dst->type;
    UnkTypedRef src = {base::reflection::ValueType<base::global::CStrId>(), const_cast<base::global::CStrId*>(name)};
    return fn_710009d7a8(type, dst, &src);
}

bool fn_71000ee9fc(void* reader, u32 kind, UnkReadArg_b0026* arg, const base::global::CStrId* name) {
    if (!fn_71000ee4e8(reader, kind, arg, name))
        return false;
    UnkListOwner_b0236* self = static_cast<UnkListOwner_b0236*>(reader);
    UnkListEntry_b0236* entry = &self->list.entries[self->list.count - 1];
    UnkTypedRef* out = reinterpret_cast<UnkTypedRef*>(arg);
    switch (kind) {
    case 0:
        fn_71000eeae4(UnkNoArg(), entry, out);
        break;
    case 1: {
        const CType* type = reinterpret_cast<const CType*>(entry->typed.type);
        if (type && entry->typed.ptr)
            ReadStrId(out, &type->sName);
        else
            ReadStrId(out, &base::reflection::TypeObject<void>::object.sName);
        break;
    }
    case 2:
        fn_71000eed30(UnkNoArg(), entry, out);
        break;
    default:
        return false;
    }
    return true;
}
