// Sets an enabled flag and, when the combined "active" state (flag set and the linked
// object ready) changes, calls the matching activate/deactivate virtual.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CActorComponent.h"
#include "game/UnkActorActiveState.h"
#include "types.h"

static inline bool IsReady(const UnkActorActiveState* link) {
    if (!link->field_0x1b4)
        return false;
    if (!link->field_0x1b0)
        return true;
    return link->field_0x1a8 != nullptr;
}

struct UnkStruct_710024fa0c {
    void (**vtable)(UnkStruct_710024fa0c*);
    u8 pad_0x8[0x10];
    UnkActorActiveState* field_0x18;
    bool field_0x20;

    bool IsActive() const { return field_0x20 && field_0x18 && IsReady(field_0x18); }
};

void fn_710024fa0c(UnkStruct_710024fa0c* self, bool enabled) {
    if (self->field_0x20 == enabled)
        return;
    bool was = self->IsActive();
    self->field_0x20 = enabled;
    bool now = self->IsActive();
    if (was != now) {
        if (!was)
            self->vtable[0x108 / 8](self);
        else
            self->vtable[0x110 / 8](self);
    }
}
