// CModelInstanceComponent's unit (tools/tu_map.py unit 1425): the reflected setter of the model instance's
// scale (+0x58). A scale within 0.001 of the current one changes nothing; any other is stored and the
// instance updated (fn_710093704c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::refl_ArgValue;

struct UnkModelInstanceComponent_mic;
void fn_710093704c(UnkModelInstanceComponent_mic* self);

// The model instance component as far as this function reads it.
struct UnkModelScale_l937598 {
    u8 pad_0x0[0x58];
    Vector3 scale;  // 0x58

    void SetScale(const Vector3& value) {
        if (scale.x - 0.001f <= value.x && scale.x + 0.001f >= value.x &&
            scale.y - 0.001f <= value.y && scale.y + 0.001f >= value.y &&
            scale.z - 0.001f <= value.z && scale.z + 0.001f >= value.z)
            return;
        scale = value;
        fn_710093704c(reinterpret_cast<UnkModelInstanceComponent_mic*>(this));
    }
};
static_assert(__builtin_offsetof(UnkModelScale_l937598, scale) == 0x58, "UnkModelScale_l937598 layout");

// The object a reflected function is called on.
struct UnkReflTarget_l937598 {
    void* field_0x0;
    UnkModelScale_l937598* component;  // 0x8
};

base::reflection::CTypedValue fn_7100937598(void* data, void* object, base::reflection::FunctionArguments* args) {
    base::reflection::CTypedValue* values = args->values;
    UnkModelScale_l937598* component = static_cast<UnkReflTarget_l937598*>(object)->component;
    component->SetScale(*refl_ArgValue<Vector3>(&values[0]));
    return base::reflection::refl_EmptyValue();
}
