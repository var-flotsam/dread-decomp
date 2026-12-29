// base::reflection unit (79): move constructor of a reflected function (CFunction): the parameter types, the name,
// the attributes and the parameters' attributes are taken over and left empty in the source, its name reset to the
// pool's empty string.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflFunctionVtable.h"
#include "types.h"

using base::reflection::CFunction;

char* fn_710009bb18(char* p0, char* p1) {
    CFunction* dst = reinterpret_cast<CFunction*>(p0);
    CFunction* src = reinterpret_cast<CFunction*>(p1);
    *reinterpret_cast<char**>(p0) = g_unk_7101a1b460 + 0x10;
    dst->params.data = src->params.data;
    dst->params.count = src->params.count;
    dst->params.capacity = src->params.capacity;
    dst->params.step = src->params.step;
    dst->params.grow_on_access = src->params.grow_on_access;
    dst->params.flags = src->params.flags;
    dst->params.allocator = src->params.allocator;
    auto* name = src->name.data;
    src->params.data = nullptr;
    src->params.count = 0;
    src->params.capacity = 0;
    dst->name.data = name;
    src->name.data = &g_string_pool->empty;  // the moved-from CStrId becomes the empty string
    dst->return_type = src->return_type;
    dst->invoker_data = src->invoker_data;
    dst->invoker = src->invoker;
    dst->attrs.values.values = src->attrs.values.values;
    dst->attrs.values.keys = src->attrs.values.keys;
    dst->attrs.values.count = src->attrs.values.count;
    dst->attrs.values.capacity = src->attrs.values.capacity;
    dst->attrs.values.step = src->attrs.values.step;
    dst->attrs.values.flags = src->attrs.values.flags;
    dst->attrs.values.allocator = src->attrs.values.allocator;
    src->attrs.values.values = nullptr;
    src->attrs.values.keys = nullptr;
    src->attrs.values.count = 0;
    auto* default_type = src->attrs.default_type;
    dst->attrs.target = src->attrs.target;
    dst->attrs.default_type = default_type;
    dst->param_attrs.data = src->param_attrs.data;
    dst->param_attrs.count = src->param_attrs.count;
    dst->param_attrs.capacity = src->param_attrs.capacity;
    dst->param_attrs.step = src->param_attrs.step;
    dst->param_attrs.grow_on_access = src->param_attrs.grow_on_access;
    dst->param_attrs.flags = src->param_attrs.flags;
    dst->param_attrs.allocator = src->param_attrs.allocator;
    u32 flags = *reinterpret_cast<u32*>(&src->inherited);
    src->param_attrs.data = nullptr;
    src->param_attrs.count = 0;
    src->param_attrs.capacity = 0;
    *reinterpret_cast<u32*>(&dst->inherited) = flags;
    return p0;
}
