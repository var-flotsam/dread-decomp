// CCutsceneComponent unit (1208): the reflected invoker of fn_71007a9d8c (CCutsceneComponent_b40.cpp), inlined:
// places the cutscene object at +0x200 at the actor's position plus the current take's offset and returns an
// empty reflected value. The types repeat CCutsceneComponent_b40.cpp's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkActor.h"
#include "game/UnkCutsceneComponent_cs.h"
#include "game/UnkCutsceneObject_cs.h"
#include "game/UnkTU2661.h"
#include "game/UnkTU83.h"
#include "game/UnkTake_cs.h"
#include "game/UnkVec3_cs.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

static inline UnkVec3_cs Add_A5_b70(const UnkVec3_cs& a, const UnkVec3_cs& b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

// A base::reflection::FunctionInvoker with no arguments.
UnkReflValue CCutsceneComponent_InvokeSetupCurrentTakePositions(void* data, void* owner,
                                                                base::reflection::FunctionArguments* args) {
    UnkCutsceneComponent_cs* self = static_cast<UnkCutsceneComponent_cs*>(static_cast<UnkReflTypedPtr*>(owner)->ptr);
    UnkCutsceneObject_cs* object = self->object;
    const base::global::CStrId* name = object->take ? object->take->name : &base::global::CStrId::Empty();
    if (object) {
        void* entry = fn_710106cf74(object, name);
        const UnkVec3_cs& offset = *fn_71000cc374(self->field_0x58, fn_7101068c80(self->object, entry));
        UnkActor* actor = self->actor;
        UnkVec3_cs base = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
        fn_710106bcfc(self->object, Add_A5_b70(base, offset));
    }
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}
