// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CRntVector.h"
#include "game_s2/WeakHandle.h"

extern void* g_unk_7101caa3e0[];

struct UnkOwner_7100f04cfc {
    u8 pad_0x0[0x14];
    u32 field_0x14;  // 0x14
};

struct Unk2_7100f04cfc {
    u32 field_0x0;  // 0x0
    u32 field_0x4;  // 0x4
    u32 field_0x8;  // 0x8
};

// A slot that holds a counted reference to a weak handle.
struct Unk3_7100f04cfc {
    WeakHandle* field_0x0;  // 0x0

    explicit Unk3_7100f04cfc(WeakHandle* handle) : field_0x0(nullptr) { AssignRef(&field_0x0, handle); }
};

struct UnkObject_7100f04cfc {
    void** field_0x0;  // 0x0
    UnkOwner_7100f04cfc* field_0x8;  // 0x8
    u32 field_0x10;  // 0x10
    u32 field_0x14;  // 0x14
    u32 field_0x18;  // 0x18
    u32 field_0x1c;  // 0x1c
    u32 field_0x20;  // 0x20
    u8 field_0x24;  // 0x24
    Unk3_7100f04cfc field_0x28;  // 0x28
    u32 field_0x30;  // 0x30
};

void fn_7100f04cfc(UnkObject_7100f04cfc* self, UnkOwner_7100f04cfc* owner, const Unk2_7100f04cfc* params, UnkWeakTarget* target) {
    self->field_0x0 = &g_unk_7101caa3e0[2];
    self->field_0x8 = owner;
    self->field_0x10 = params->field_0x0;
    self->field_0x14 = params->field_0x4;
    self->field_0x18 = params->field_0x8;
    self->field_0x1c = 0;
    self->field_0x20 = owner->field_0x14;
    self->field_0x24 = 0;
    new (&self->field_0x28) Unk3_7100f04cfc(target ? GetWeakHandle(target) : nullptr);
    self->field_0x30 = 0;
}
