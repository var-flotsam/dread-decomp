// CCutsceneComponent's unit: a reflected function's invoker with two u32 arguments: looks up the entry
// the first names (fn_710106b284 on the object at +0x200 of the target) and stores the second in it
// (+8); answers the empty status {0, 0, 2, 1}.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU2661.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

struct UnkCutsceneEntry_A5_b65 {
    u64 field_0x0;
    u32 field_0x8;
};

struct UnkCutsceneTarget2_A5_b65 {
    u8 pad_0x0[0x200];
    void* field_0x200;
};

static inline void* ArgPtr2_A5_b65(UnkReflValue* arg) {
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

base::reflection::CTypedValue fn_71007ade14(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkCutsceneTarget2_A5_b65* target =
        static_cast<UnkCutsceneTarget2_A5_b65*>(static_cast<UnkReflTypedPtr*>(object)->ptr);
    UnkReflValue* values = args->values;
    u32 id = *static_cast<u32*>(ArgPtr2_A5_b65(&values[0]));
    u32 value = *static_cast<u32*>(ArgPtr2_A5_b65(&values[1]));
    fn_710106b284(target->field_0x200, id)->field_0x8 = value;
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}
