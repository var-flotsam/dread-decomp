// base::core::CBaseObject unit: a one-character code for a reflected type (b bool, i int, f float,
// v vector, e enum, s string, ...), 'a' for an asset id and 'n' for anything else.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpaceResource.h"
#include "base/core/CBaseObject.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU25.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;

s32 fn_7100024140(const CType* type) {
    if (type == base::reflection::ValueType<bool>())
        return 'b';
    if (type == base::reflection::ValueType<s32>())
        return 'i';
    if (type == base::reflection::ValueType<u32>())
        return 'u';
    if (type == fn_7100024324())
        return 'I';
    if (type == fn_7100010e58())
        return 'U';
    if (type == base::reflection::ValueType<f32>())
        return 'f';
    if (type == base::reflection::ValueType<base::math::CVector2D>())
        return 'y';
    if (type == base::reflection::ValueType<base::math::CVector3D>())
        return 'v';
    if (type == base::reflection::ValueType<base::math::CVector4D>())
        return 'w';
    if (type == fn_710000ffd0())
        return 'c';

    const ReflectedObject* object = reinterpret_cast<const ReflectedObject*>(type);
    if (fn_710009d760(object, fn_710009921c()))
        return 'e';
    if (fn_710009d760(object, fn_710009a11c()))
        return 'F';
    if (fn_710009d52c(type, base::reflection::ValueType<base::global::CRntString>()))
        return 's';
    if (fn_710009d52c(type, base::reflection::ValueType<base::global::CFilePathStrId>()))
        return 'p';
    return fn_710009d52c(type, &g_type_base_core_AssetID) ? 'a' : 'n';
}
