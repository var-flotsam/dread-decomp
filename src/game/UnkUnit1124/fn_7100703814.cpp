// From unit 1124 of tools/tu_map.py (0x710070368c-0x7100703cf4, no reflected class): the constructor
// of a 0xb0-byte object with an id at +0x10 and an embedded parameter block (its own vtable) at +0x70; the rest
// is cleared, with 2 and 1 at +0x28 and +0x2c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkTU1124.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "types.h"

extern void* g_unk_7101a6bd88[];  // the object's vtable

// The embedded parameter block (laid out as game_s2/UnkParams.h).
struct UnkUnit1124Params {
    void** vtable;
    base::math::CVector3D field_0x8;
    bool field_0x14;
    u8 pad_0x15[7];
    bool field_0x1c;
    u8 pad_0x1d[3];
    void* field_0x20;
    void* field_0x28;
    bool field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    bool field_0x38;
};

struct UnkUnit1124Object {
    void** vtable;
    u64 field_0x8;
    u32 id;  // 0x10
    u8 pad_0x14[4];
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    u64 field_0x30;
    u64 field_0x38;
    u64 field_0x40;
    u64 field_0x48;
    u32 field_0x50;
    u8 pad_0x54[4];
    u64 field_0x58;
    u64 field_0x60;
    u64 field_0x68;
    UnkUnit1124Params params;  // 0x70
};
static_assert(__builtin_offsetof(UnkUnit1124Object, params) == 0x70, "UnkUnit1124Object layout");
static_assert(sizeof(UnkUnit1124Object) == 0xb0, "UnkUnit1124Object size");

void fn_7100703814(UnkUnit1124Object* self, u32 id) {
    self->vtable = &g_unk_7101a6bd88[2];
    self->field_0x8 = 0;
    self->id = id;
    self->field_0x18 = 0;
    self->field_0x20 = 0;
    self->field_0x30 = 0;
    self->field_0x38 = 0;
    self->field_0x40 = 0;
    self->field_0x48 = 0;
    self->field_0x50 = 0;
    self->field_0x58 = 0;
    self->field_0x60 = 0;
    self->field_0x68 = 0;
    self->params.vtable = &g_unk_7101a24b58[2];
    self->params.field_0x8 = {};
    self->params.field_0x14 = false;
    self->params.field_0x1c = false;
    self->params.field_0x20 = nullptr;
    self->params.field_0x28 = nullptr;
    self->params.field_0x34 = 0;
    self->field_0x28 = 2;
    self->field_0x2c = 1;
    self->params.field_0x30 = false;
    self->params.field_0x38 = false;
}
