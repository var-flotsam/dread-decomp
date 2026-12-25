// Constructor of a component: runs the base constructor, sets its vtable and builds a callback record
// at +0x2a6f8 (an empty string id and the component with fn_71004fd50c as the function).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/UnkTU811.h"
#include "types.h"

struct UnkComponent_71004faad4 {
    void** vtable;
    u8 pad_0x8[0x2a6f0];
};

void fn_71004fd50c();

struct UnkCallback {
    u64 field_0x0;
    base::global::StringPoolEntry* field_0x8;
    u32 field_0x10;
    u64 field_0x18;
    UnkComponent_71004faad4* field_0x20;
    void (*field_0x28)();
    u32 field_0x30;

    explicit UnkCallback(UnkComponent_71004faad4* owner) : field_0x0(0), field_0x8(nullptr) {
        if (!g_string_pool)
            base::global::EnsureStringPool();
        field_0x8 = &g_string_pool->empty;
        field_0x10 = 0;
        field_0x18 = 0;
        field_0x20 = owner;
        field_0x28 = fn_71004fd50c;
        field_0x30 = 0;
    }
};

struct UnkRecord_4faad4 : UnkComponent_71004faad4 {
    UnkCallback field_0x2a6f8;
};

void fn_71004fd50c();

void fn_71004faad4(UnkRecord_4faad4* self) {
    fn_710053e5c0(self);
    self->vtable = g_unk_7101a45710 + 2;
    new (&self->field_0x2a6f8) UnkCallback(self);
}
