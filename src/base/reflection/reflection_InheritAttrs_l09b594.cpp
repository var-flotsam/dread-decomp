// base::reflection's unit (tools/tu_map.py unit 79): adds a parent class's function attributes to the class's
// own function of the same name, parameter by parameter, then marks the function inherited.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection.h"
#include "base/reflection/ReflectedAttributes.h"
#include "types.h"

using base::reflection::Attributes;
using base::reflection::CFunction;

struct UnkReflParamAttrs_ovb0102;

// Grows the parameter attribute array to `n` containers (src/base/reflection/reflection_FunctionAttrs_ovb0102.cpp).
void fn_710009b6f0(base::global::CRntVector<UnkReflParamAttrs_ovb0102>* self, u32 n);
// Adds the attributes of `other` to `self`.

// Grows the array by one container and returns the last one.
inline Attributes* AddOne(base::global::CRntVector<Attributes>* v) {
    fn_710009b6f0(reinterpret_cast<base::global::CRntVector<UnkReflParamAttrs_ovb0102>*>(v), v->count + 1);
    u32 n = v->count;
    Attributes* last = &v->data[n];
    return n ? last - 1 : last;
}

void fn_710009b594(CFunction* self, const CFunction* parent) {
    Attributes* dst = self->param_attrs.data;
    Attributes* end = dst + self->param_attrs.count;
    for (const Attributes *src = parent->param_attrs.data, *srcEnd = src + parent->param_attrs.count; src != srcEnd;
         ++src) {
        fn_71000937a8(end != src ? dst++ : AddOne(&self->param_attrs), src);
    }
    fn_71000937a8(&self->attrs, &parent->attrs);
    self->inherited = true;
    self->field_0xb1 = false;
}
