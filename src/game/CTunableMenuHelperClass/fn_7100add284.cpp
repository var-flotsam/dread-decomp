// Reflection functions of CTunableMenuHelperClass. Written from the refl_attrs draft; the class's
// own getter, used as a return type, lives in this translation unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CTunableMenuHelperClass.h"
using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::CVariable;
using base::reflection::CFunction;
using base::reflection::UnkTunable;
#include "base/reflection/TypeObject.h"
template <> base::reflection::CType base::reflection::TypeObject<void>::object asm("g_type_void");
extern const base::reflection::CType g_unk_71727586d0 __attribute__((visibility("hidden")));
// The functions' invokers (base::reflection::FunctionInvoker); AddElement's is in the unit's header.
void fn_7100add688(CFunction* fn, const char* name);
base::reflection::UnkReflValue CTunableMenuHelperClass_InvokeSetInfo(void* data, void* object,
                                                                     base::reflection::FunctionArguments* args);
void CFunction_AddParameters_CStrId_CStrId(CFunction* fn);

void fn_7100add284(CClass* cls) {
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("AddElement", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("AddElement", true));
        fn->return_type = (fn_7100add190(), &g_unk_71727586d0);
        fn->returns_reference = true;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_7100adeaf4;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("SetKey", true)))
        fn_7100add688(fn, "SetKey");
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("SetInfo", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("SetInfo", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &CTunableMenuHelperClass_InvokeSetInfo;
        CFunction_AddParameters_CStrId_CStrId(fn);
    }
}
