// Unit 92: the typed pointer of the field of a reflected object whose name hash matches, null when its class
// has no such field.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CName.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/IsLinkAttributeSet.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::CVariable;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkTypedRef;

struct UnkReflField_ovb0221;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkReflTypedPtr fn_71000eee7c(const UnkReflTypedPtr* self, const u64* key) {
    CClass* cls = reinterpret_cast<CClass*>(self->type);
    const CType* type = nullptr;
    if (cls) {
        bool isClass = fn_710009d50c(reinterpret_cast<ReflectedObject*>(cls)->refl_GetDynamicClass(), fn_7100096100());
        type = reinterpret_cast<const CType*>(self->type);
        if (!isClass)
            cls = nullptr;
    }
    UnkTypedRef ref;
    fn_71000a16e0(&ref, type, self->ptr);
    CVariable* field = refl_FindField(cls, base::global::CName(base::global::PrecomputedHash{}, *key));
    UnkReflTypedPtr r;
    if (!field) {
        r.type = nullptr;
        r.bits = 0;
        return r;
    }
    return fn_71000e7614(reinterpret_cast<UnkReflField_ovb0221*>(field), reinterpret_cast<const UnkReflTypedPtr*>(&ref));
}
