// CYamplotXAIComponent unit (tools/tu_map.py): the constructor. After the base constructor
// (fn_710036932c) and the vtable it builds the members at +0x146c8 (fn_71006ec9f0) and +0x146f8
// (fn_71006ed608), clears two 16-byte records, sets +0x14780 to -1, clears the 48 bytes after it,
// builds the object at +0x147c8 (fn_71002b57bc), clears +0x148c8 and finishes with vtable slot 0x18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBehaviorTreeAIComponent.h"
#include "game/CYamplotXAIComponent.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU376.h"
#include "types.h"

// Declared as src/game/CCentralUnitAIComponent/fn_71004076e4.cpp defines it.
struct UnkComponent_71004076e4;
void fn_71006ec9f0(void* member);
void fn_71006ed608(void* member);

struct UnkZero16_yxa {
    u64 words[2];
};

struct UnkYamplotXAI_yxa;

struct UnkYamplotCallback_yxa {
    UnkYamplotXAI_yxa* object;
    void (*function)(UnkYamplotXAI_yxa* self);
};

struct UnkHitTail_yxa {
    f32 field_0x0[3];
    f32 field_0xc[3];
    f32 field_0x18[3];
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
};

struct UnkYamplotXAI_yxa {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    u8 pad_0x8[0x146c0];
    u8 field_0x146c8[0x30];
    u8 field_0x146f8[0x30];
    u8 pad_0x14728[8];
    UnkYamplotCallback_yxa field_0x14730;
    u8 pad_0x14740[0x30];
    UnkZero16_yxa field_0x14770;
    s32 field_0x14780;
    UnkHitTail_yxa field_0x14784;
    u8 pad_0x147b4[0x14];
    UnkObject_0x100 field_0x147c8;
    u32 field_0x148c8;
};
static_assert(__builtin_offsetof(UnkYamplotXAI_yxa, field_0x14770) == 0x14770, "layout");
static_assert(__builtin_offsetof(UnkYamplotXAI_yxa, field_0x148c8) == 0x148c8, "layout");

void fn_71006f3190(UnkYamplotXAI_yxa* self) {
    fn_710036932c(reinterpret_cast<UnkComponent_71004076e4*>(self));
    *reinterpret_cast<void***>(self) = g_unk_7101a6ae18 + 2;
    fn_71006ec9f0(self->field_0x146c8);
    fn_71006ed608(self->field_0x146f8);
    self->field_0x14730.object = nullptr;
    self->field_0x14730.function = nullptr;
    self->field_0x14770 = {};
    self->field_0x14780 = -1;
    self->field_0x14784 = {};
    fn_71002b57bc(&self->field_0x147c8);
    self->field_0x148c8 = 0;
    self->vf_0x18();
}
