// Unit 117: constructor of an object tagged for debugging, with a widget sub-object at +0x18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU273.h"
#include "types.h"

struct UnkWidget_71001f357c;
struct UnkWidgetArg;
void fn_71001f357c(UnkWidget_71001f357c* self, UnkWidgetArg* a);

struct UnkTaggedObject_l14194c {
    u32 flags;
    u32 tag;
    void* resource;  // 0x8
    void* self;      // 0x10
    u8 sub[0x108];   // 0x18
    u64 field_0x120;
    u64 field_0x128;
};

void fn_710014194c(UnkTaggedObject_l14194c* self, UnkWidgetArg* arg) {
    self->flags = 0xff09f000;
    self->tag = 0x600d600d;
    self->resource = nullptr;
    UnkWidget_71001f357c* sub = reinterpret_cast<UnkWidget_71001f357c*>(self->sub);
    fn_71001f357c(sub, arg);
    self->self = self;
    self->flags = (self->flags & 0xfffffe) | (0x15u << 24) | 1;
    self->field_0x128 = self->field_0x120;
    fn_71001f3e88(sub, false);
}
