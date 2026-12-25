// Unit 2670: a script call helper that formats its arguments and calls into the state (fn_710109e620).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdarg.h>

#include "game/UnkTU2677.h"
#include "types.h"

struct lua_State;
struct PropertyBag;  // game/PropertyBag.h

struct UnkScriptSinkVtable_b0233 {
    u8 pad_0x0[0x10];
    void (*vf_0x10)(struct UnkScriptSink_b0233* self);
};

struct UnkScriptSink_b0233 {
    UnkScriptSinkVtable_b0233* vtable;
    lua_State* state;  // 0x8
};

bool fn_710109e620(UnkScriptSink_b0233* self, void* out, const char* format, ...) {
    self->vtable->vf_0x10(self);
    va_list args;
    va_start(args, format);
    s32 nargs = fn_71010bf400(self->state, format, args);
    char buffer[256];
    bool failed = fn_71010c0cd0(self->state, nargs, buffer, sizeof(buffer), static_cast<PropertyBag*>(out)) != 0;
    va_end(args);
    return failed;
}
