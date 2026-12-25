// A constructor in the CCharClassTakumakuAIComponent unit: the base constructor, the vtable, the member
// at +0x510, a block of floats set to -1, then the post-construction virtual call (slot 3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharClassBehaviorTreeAIComponent.h"
#include "types.h"

struct UnkObject_7100416db8;
char* fn_71006cde74(char* p0);
extern void* g_unk_7101a67ce8[];

struct UnkTakumakuDef {
    void** vtable;
    u8 pad_0x8[0x508];
    u8 field_0x510[0xf4];
    f32 field_0x604;
    f32 field_0x608;
    f32 field_0x60c;
    f32 field_0x610;
    f32 field_0x614;
    f32 field_0x618;
    f32 field_0x61c;
    f32 field_0x620;
    f32 field_0x624;
    f32 field_0x628;
    f32 field_0x62c;
    f32 field_0x630;
    f32 field_0x634;
    f32 field_0x638;
    s32 field_0x63c;
    u8 pad_0x640[8];
    f32 field_0x648;
    f32 field_0x64c;
    f32 field_0x650;
};

void fn_71006d38a8(UnkTakumakuDef* self) {
    fn_7100416db8(reinterpret_cast<UnkObject_7100416db8*>(self));
    self->vtable = g_unk_7101a67ce8 + 2;
    fn_71006cde74(reinterpret_cast<char*>(self->field_0x510));
    self->field_0x604 = -1.0f;
    self->field_0x608 = -1.0f;
    self->field_0x60c = -1.0f;
    self->field_0x610 = -1.0f;
    self->field_0x614 = -1.0f;
    self->field_0x618 = -1.0f;
    self->field_0x61c = -1.0f;
    self->field_0x620 = -1.0f;
    self->field_0x624 = -1.0f;
    self->field_0x62c = -1.0f;
    self->field_0x630 = -1.0f;
    self->field_0x634 = -1.0f;
    self->field_0x638 = -1.0f;
    self->field_0x63c = -1;
    self->field_0x648 = -1.0f;
    self->field_0x64c = -1.0f;
    self->field_0x650 = -1.0f;
    reinterpret_cast<void (*)(UnkTakumakuDef*)>(self->vtable[3])(self);
}
