// CChozoWarriorAIComponent's unit (tools/tu_map.py unit 733): refreshes the linked actor reference when asked,
// then places the linked actor at the owner's position and angles and, when it has a CChozoWarriorXAIComponent,
// hands it the transformation type and runs its update. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAISmartObjectComponent.h"
#include "game/UnkTU2704.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkWarriorAI_A2_b70;
struct UnkWarriorXSend_b58;
void fn_710048f8b0(UnkWarriorXSend_b58* self);

struct UnkWarriorOwner_l49d190 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkWarriorLinked_l49d190 {
    void** vtable;
    u8 pad_0x8[0x240 - 0x8];
    base::reflection::ReflectedObject* component;  // 0x240

    void SetPosition(const base::math::Vector3* position, bool flag) {
        reinterpret_cast<void (*)(UnkWarriorLinked_l49d190*, const base::math::Vector3*, bool)>(vtable[26])(
            this, position, flag);
    }
    void SetAngle(const base::math::Vector3* angle, bool flag) {
        reinterpret_cast<void (*)(UnkWarriorLinked_l49d190*, const base::math::Vector3*, bool)>(vtable[27])(
            this, angle, flag);
    }
};

struct UnkWarriorXComponent_l49d190 {
    u8 pad_0x0[0x149cc];
    s32 transformationType;  // 0x149cc
};

struct UnkWarriorAI_l49d190 {
    u8 pad_0x0[0x30];
    UnkWarriorOwner_l49d190* owner;  // 0x30
    u8 pad_0x38[0x149cc - 0x38];
    s32 transformationType;  // 0x149cc
    u8 pad_0x149d0[0x149e0 - 0x149d0];
    u8 linkProperty[0x28];  // 0x149e0
    s32 linkState;          // 0x14a08
    u8 pad_0x14a0c[4];
    base::CountedRef link;  // 0x14a10
};

// The actor the smart object stands for (the other declarations drop the result).
static inline UnkWarriorLinked_l49d190* LinkedActor(UnkObj_7101129240* object, bool primary) {
    return reinterpret_cast<UnkWarriorLinked_l49d190* (*)(UnkObj_7101129240*, bool)>(fn_7101129b08)(object,
                                                                                                    primary);
}

void fn_710049d190(UnkWarriorAI_A2_b70* ai) {
    UnkWarriorAI_l49d190* self = reinterpret_cast<UnkWarriorAI_l49d190*>(ai);
    if (self->linkState == 1) {
        {
            UnkRefPtr ref = fn_710023b580(self->linkProperty);
            fn_7100234f78(&self->link, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        self->linkState = 2;
    }
    WeakHandle* handle = reinterpret_cast<WeakHandle*>(self->link.ptr);
    if (!handle || !handle->target)
        return;
    UnkSpawnRegistered_ovb0065* registered = fn_7100360044(handle->target);
    if (!registered)
        return;
    UnkWarriorLinked_l49d190* linked = LinkedActor(reinterpret_cast<UnkObj_7101129240*>(registered), false);
    if (!linked)
        return;
    {
        base::math::Vector3 position = self->owner->xform.GetTranslation();
        linked->SetPosition(&position, true);
    }
    {
        base::math::Vector3 angle = self->owner->xform.GetAngle();
        linked->SetAngle(&angle, true);
    }
    base::reflection::ReflectedObject* component = linked->component;
    if (!component)
        return;
    if (fn_710009d50c(component->refl_GetDynamicClass(), fn_710048db44())) {
        reinterpret_cast<UnkWarriorXComponent_l49d190*>(component)->transformationType = self->transformationType;
        fn_710048f8b0(reinterpret_cast<UnkWarriorXSend_b58*>(component));
    }
}
