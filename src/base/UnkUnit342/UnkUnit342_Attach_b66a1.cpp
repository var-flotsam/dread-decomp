// tools/tu_map.py unit 342 (CActorComponent's): attaches the component's definition once, takes whether it
// wants to be enabled from a virtual (slot 0x120) and starts its update period from the definition's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CActorComponentDef.h"
#include "reflected/CActorComponent.h"
#include "types.h"

bool fn_710024f8ac(CActorComponent* self, CActorComponentDef** definition) {
    if (self->definition != nullptr) {
        return false;
    }
    self->definition = *definition;
    typedef bool (*Fn)(CActorComponent*);
    self->bWantsEnabled = reinterpret_cast<Fn>((*reinterpret_cast<void***>(self))[0x120 / 8])(self);
    f32 period = fn_7100253ad4(self->definition);
    self->update_period = period;
    self->update_elapsed = period;
    return true;
}
