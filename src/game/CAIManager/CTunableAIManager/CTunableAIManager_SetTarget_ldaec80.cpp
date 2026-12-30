// CAIManager::CTunableAIManager's unit: starts or ends the record's tracking of `target`. Starting
// clears the timer and keeps a weak reference to the target; ending notes whether the target changed
// too soon, keeps the previous and the final target, the elapsed time, and tells every registered
// listener.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActorSlot0xe0.h"
#include "game/UnkEmmyRegistry_b55.h"
#include "game_s2/UnkChargeComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkListenerOwner_daec80 {
    u8 pad_0x0[0x18];
    UnkActor* owner;
};

struct UnkListenerEntry_daec80 {
    u8 pad_0x0[0x10];
    UnkListenerOwner_daec80* owner;
};

struct UnkListenerList_daec80 {
    UnkListenerEntry_daec80** data;
    u32 count;

    UnkListenerEntry_daec80** begin() { return data; }
    UnkListenerEntry_daec80** end() { return data + count; }
};

UnkListenerList_daec80* fn_7100502868();

void fn_7100daec80(UnkEmmyRegistry_b55* self, void* actor, bool start) {
    auto* target = static_cast<UnkWeakTarget*>(actor);
    if (start) {
        self->field_0x120 = 0.0f;
        self->field_0x124 = false;
        AssignRef(&self->field_0x118, target ? GetWeakHandle(target) : nullptr);
        return;
    }
    WeakHandle* current = self->field_0x118;
    if ((current ? current->target : nullptr) != target &&
        self->field_0x120 < g_tunable_emmy_ai_component.field_0xfc)
        self->field_0x124 = true;
    CopyWeakRef(&self->field_0x128, current);
    AssignRef(&self->field_0x130, target ? GetWeakHandle(target) : nullptr);
    self->field_0x138 = self->field_0x120;
    self->field_0x120 = 0.0f;
    ResetRef(&self->field_0x118);
    for (UnkListenerEntry_daec80* entry : *fn_7100502868()) {
        if (UnkActor* owner = entry->owner->owner)
            CallActorSlot0xe0(owner);
    }
}
