// Out-of-line initialisers of reflected functions (CFunction). A class's member-field
// function adds each function with fn_7100097550 and then initialises it, inline for getters
// and through one of these for setters.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/CType.h"
#include "base/reflection/ReflectedAttributes.h"

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::CFunction;
#include "base/reflection/TypeObject.h"
template <> base::reflection::CType base::reflection::TypeObject<void>::object asm("g_type_void");

// The invoker (reached through the GOT).
base::reflection::CTypedValue fn_7100a199a0(void* data, void* object, base::reflection::FunctionArguments* args);

// CEmmySpawnPointComponent's "AddPatrolShape": one CStrId parameter.
void fn_7100a19530(CFunction* fn, const char* name) {
    fn->name.ReleaseAndTake(CStrId(name, true));
    fn->return_type = &base::reflection::TypeObject<void>::object;
    fn->returns_reference = false;
    fn->returns_const = false;
    fn->invoker_data = nullptr;
    fn->invoker = &fn_7100a199a0;
    fn->params.PushBack(base::reflection::ValueType<base::global::CStrId>());
}
