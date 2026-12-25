// A reflected property getter: the rotation angles (as a base::math::CVector3D) of the Transform
// at +0x38 in the object `obj` points to at +8, deriving and caching them on first use. The first
// parameter is unused.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkXformNode.h"

using base::reflection::UnkReflValue;

UnkReflValue CActor_InvokeGetter_vAng(void*, char* obj) {
    Transform* x = reinterpret_cast<Transform*>(*reinterpret_cast<char**>(obj + 8) + 0x38);
    base::math::Vector3 value = x->GetAngle();
    const base::reflection::CType* type = base::reflection::ValueType<base::math::CVector3D>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, 0);
    return r;
}
