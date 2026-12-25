// base::reflection (unit 81): whether a reflected object's class (vtable slot 0) is `type` or
// derives from it. As fn_710009d50c inlined, except that the object's class is not tested for
// null before the first comparison.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;

bool fn_710009d760(const ReflectedObject* obj, const CType* type) {
    const CType* t = obj->refl_GetDynamicClass();
    do {
        if (t == type)
            return true;
        t = t->m_parent;
    } while (t);
    return false;
}
