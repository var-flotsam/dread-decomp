// A reflected getter (and fn_710117364c, the same query returning a bool): looks the named entry
// up in the object's model at +0x50 and returns the translation of the 4x4 transform it fills
// in, or zero when there is no model or no entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkModel.h"
#include "game/UnkModelUpdater_l171a08.h"
#include "game/UnkTU253.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

UnkReflValue fn_7101174944(void*, char* obj, UnkReflValue* const* args) {
    char* target = static_cast<char*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    UnkReflValue* arg = args[0];
    const void* name;
    if (!arg->type)
        name = nullptr;
    else if (arg->by_reference == 1 || arg->type->m_size > 8)
        name = arg->data;
    else
        name = arg;
    f32 m[16] = {};
    m[0] = m[5] = m[10] = m[15] = 1;
    UnkModel* c = reinterpret_cast<UnkModelUpdater_l171a08*>(target)->model;
    // The CVector3D is copied bitwise, through integer registers.
    base::math::Vector3 translation;
    if (c && fn_71001c1694(reinterpret_cast<char*>(c->field_0x138), name, m))
        translation = base::math::Vector3(m[3], m[7], m[11]);
    else
        translation = base::math::Vector3(0.0f, 0.0f, 0.0f);
    alignas(8) base::math::Vector3 v = translation;
    const CType* type = base::reflection::ValueType<base::math::CVector3D>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &v, false);
    return r;
}

// The same lookup on the component itself: the translation of the named entry's transform into
// `out` (copied bitwise), and whether there was one.
template <class Owner, class Key, class Matrix, bool (*Lookup)(Owner*, const Key*, Matrix*)>
static inline bool Translation(char* self, const Key* name, u32* out) {
    f32 m[16] = {};
    m[0] = m[5] = m[10] = m[15] = 1;
    UnkModel* c = reinterpret_cast<UnkModelUpdater_l171a08*>(self)->model;
    if (c && Lookup(reinterpret_cast<Owner*>(c->field_0x138), name, reinterpret_cast<Matrix*>(m))) {
        *reinterpret_cast<base::math::Vector3*>(out) = base::math::Vector3(m[3], m[7], m[11]);
        return true;
    }
    return false;
}

bool fn_710117364c(char* self, const void* name, u32* out) {
    return Translation<char, void, f32, fn_71001c1694>(self, name, out);
}

// The same by id (the bone owner's lookup fn_71001c1920), next door.
struct UnkBoneOwner;
namespace base::math { struct Matrix44; }
bool GetScaledBoneChainMatrixById(UnkBoneOwner* self, const u64* id, base::math::Matrix44* out);

bool CModelUpdaterComponent_TryGetEntryTranslationById(char* self, const u64* id, u32* out) {
    return Translation<UnkBoneOwner, u64, base::math::Matrix44, GetScaledBoneChainMatrixById>(self, id, out);
}
