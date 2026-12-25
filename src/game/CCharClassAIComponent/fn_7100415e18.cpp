// Builds a value of kind 2 holding the word at +0xc8 of the object at +0x8 of its argument
// (fn_71000a18d4 fills in the rest from the global descriptor).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CEnumType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;
#include "base/reflection/TypeObject.h"
enum class EInFrustumMode : s32;
template <> base::reflection::CType base::reflection::TypeObject<EInFrustumMode>::object asm("g_type_EInFrustumMode");

struct UnkSource_415e18 {
    u8 pad_0x0[0xc8];
    u32 field_0xc8;
};

struct UnkArgument {
    u8 pad_0x0[8];
    UnkSource_415e18* field_0x8;
};

// The getter's invoker (base::reflection::FunctionInvoker): the arguments are not read.
UnkReflValue CCharClassAIComponent_GetInFrustumModeReflValue(void* data, void* object,
                                                             base::reflection::FunctionArguments* args) {
    u32 value = static_cast<UnkArgument*>(object)->field_0x8->field_0xc8;
    UnkReflValue result;
    result.data = nullptr;
    result.type = nullptr;
    result.alloc_flags = 2;
    fn_71000a18d4(&result, &base::reflection::TypeObject<EInFrustumMode>::object, &value, 0);
    return result;
}
