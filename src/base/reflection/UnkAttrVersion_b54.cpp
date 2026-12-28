// The "Version" attribute of a registered file type, split into (major, minor) halfwords
// (called by fn_710000ccd8 in src/base/animation/CBlendSpaceResource.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkVersionEntry;

bool fn_71000e6ce0(UnkVersionEntry* self, u16* major, u16* minor) {
    UnkReflValue v = CType_GetAttributeValue(self, base::reflection::attr::Version());
    bool ok = false;
    const base::reflection::CType* type = v.type;
    if (type && fn_710009d50c(type, base::reflection::ValueType<u32>())) {
        u32 version = *base::reflection::refl_ArgValue<u32>(&v);
        if (major)
            *major = version >> 16;
        if (minor)
            *minor = version;
        ok = true;
    }
    fn_71000a1c60(&v);
    return ok;
}
