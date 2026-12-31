// CInputComponent unit: constructs an input map: its name string, a slot (-1) and a flag (off), 120 cleared
// bindings with the id 0xfe, and an enabled flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntString.h"
#include "types.h"

struct UnkInputBinding_l8717d4 {
    u32 values[4];
    s32 id;

    UnkInputBinding_l8717d4() : values(), id(0xfe) {}
};
static_assert(sizeof(UnkInputBinding_l8717d4) == 0x14, "");

struct UnkInputMap_l8717d4 {
    base::global::CRntString name;
    s32 slot;
    bool active;
    UnkInputBinding_l8717d4 bindings[120];
    u32 field_0x998;
    u32 enabled;
};
static_assert(__builtin_offsetof(UnkInputMap_l8717d4, bindings) == 0x38, "");
static_assert(__builtin_offsetof(UnkInputMap_l8717d4, enabled) == 0x99c, "");

void fn_71008717d4(UnkInputMap_l8717d4* self, const char* key) {
    new (&self->name) base::global::CRntString(key);
    self->slot = -1;
    self->active = false;
    for (UnkInputBinding_l8717d4& binding : self->bindings)
        new (&binding) UnkInputBinding_l8717d4();
    self->field_0x998 = 0;
    self->enabled = 1;
}
