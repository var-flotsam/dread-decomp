// The tunables' registry unit (tools/tu_map.py unit 112): a tunable's reflected value as text, by its type
// code: "true"/"false", a float with its trailing zeros dropped, an integer, a string or "V3D(x,y,z)".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>
#include <string.h>

#include "base/UnkTunableLine.h"
#include "base/core/CBaseObject.h"
#include "base/global/CRntString.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTunableReflValue.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::CType;
using base::reflection::UnkReflValue;

struct UnkEnumType;
UnkEnumType* fn_710009ffd4();  // base::global::TRntString256's type

// Whether the value is of the type `get_type` returns (or derives from it).
template <class TypeGetter>
static inline bool IsKindOf(const UnkReflValue* value, TypeGetter get_type) {
    const CType* own = reinterpret_cast<const CType*>(value->type);
    return own && fn_710009d50c(own, reinterpret_cast<const CType*>(get_type()));
}

// Where the value is kept: inline when it fits in 8 bytes, else through its pointer.
template <class T>
static inline const T* DataOf(const UnkReflValue* value) {
    if (!value->type)
        return nullptr;
    if (value->by_reference == 1 || value->type->m_size > 8)
        return static_cast<const T*>(value->data);
    return reinterpret_cast<const T*>(value);
}

// The value as a T, or `fallback` when it is of another type.
template <class T>
static inline T ValueOr(const UnkReflValue* value, T fallback) {
    if (IsKindOf(value, base::reflection::ValueType<T>))
        return *DataOf<T>(value);
    return fallback;
}

UnkTunableLine fn_710013a828(const UnkTunableReflValue* value) {
    UnkTunableLine line;
    char buffer[0x40];
    switch (fn_7100024140(reinterpret_cast<const CType*>(value->type))) {
    case 'b':
        if (ValueOr<bool>(value, false))
            CRntString_AssignCString(line.Str(), "true");
        else
            CRntString_AssignCString(line.Str(), "false");
        break;
    case 'f': {
        const f32 v = ValueOr<f32>(value, 0.0f);
        snprintf(buffer, sizeof(buffer), "%.5f", v);
        // Prints again with only as many decimals as are not trailing zeros (at least one).
        const s32 length = strlen(buffer);
        for (s64 last = (s64)length - 1; last >= 0; --last) {
            if (buffer[last] != '0') {
                const s32 decimals = last - (strchr(buffer, '.') - buffer);
                snprintf(buffer, sizeof(buffer), "%.*f", decimals > 1 ? decimals : 1, v);
                break;
            }
        }
        CRntString_AssignCString(line.Str(), buffer);
        break;
    }
    case 'i':
        snprintf(buffer, sizeof(buffer), "%i", ValueOr<s32>(value, 0));
        CRntString_AssignCString(line.Str(), buffer);
        break;
    case 's': {
        UnkTunableLine string;
        if (IsKindOf(value, fn_710009ffd4))
            CRntString_Assign(string.Str(), DataOf<base::global::CRntString>(value));
        line = string;
        break;
    }
    case 'v': {
        Vector3 v(0.0f, 0.0f, 0.0f);
        if (IsKindOf(value, base::reflection::ValueType<base::math::CVector3D>))
            v = *DataOf<Vector3>(value);
        snprintf(buffer, sizeof(buffer), "V3D(%.3f,%.3f,%.3f)", v.x, v.y, v.z);
        CRntString_AssignCString(line.Str(), buffer);
        break;
    }
    }
    return line;
}
