// lua_lib's unit (unit 2665): writes a 3D vector for a string id into a prop bag's record file, at the id's
// recorded position or at a new one, and remembers the id (game_s7/PropertyBagWriterS7.h).
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/math/CVector.h"
#include "types.h"

#include "../../game_s7/PropertyBagWriterS7.h"

void fn_7101076a90(PropertyBag* bag, const base::global::CStrId& key, const base::math::CVector3D& value) {
    WriteValue(bag, key, value, 'v');
}
