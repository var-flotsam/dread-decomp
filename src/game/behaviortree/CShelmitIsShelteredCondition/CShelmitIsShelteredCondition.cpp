// behaviortree::CShelmitIsShelteredCondition (tools/tu_map.py unit 1052, the name from reflection): true
// when the owner's (+0x18) component at +0x240 is a CShelmitAIComponent and fn_71006bc178 says no for it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CShelmitAIComponent.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkShelmitCondition_sis {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
};

bool fn_71006b8588(UnkShelmitCondition_sis* self) {
    UnkActor* owner = self->owner;
    if (owner) {
        base::reflection::ReflectedObject* ai = static_cast<base::reflection::ReflectedObject*>(owner->field_0x240);
        if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71006b98c0()))
            return fn_71006bc178(reinterpret_cast<UnkShelmitAI_sis*>(ai)) == 0;
    }
    return false;
}
