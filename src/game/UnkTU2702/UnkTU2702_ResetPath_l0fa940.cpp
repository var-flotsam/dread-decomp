// Unit 2702 (hint CAIComponent): clears an AI component's path and hands its owner back to the
// component's own virtual reset when the owner's target is not in a movement.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkEmptyDtorElem.h"
#include "game/CInputComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkPathMovement_l0fa940 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

struct UnkPathOwner_l0fa940 {
    u8 pad_0x0[0x1b4];
    bool field_0x1b4;
    u8 pad_0x1b5[0x3b];
    UnkPathMovement_l0fa940* field_0x1f0;
};

struct UnkResetAI_l0fa940 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkPathOwner_l0fa940* owner;  // 0x30
    u8 pad_0x38[0x30];
    u8 field_0x68[8];
    u32 count;  // 0x70
    u8 pad_0x74[0x1c];
    u32 field_0x90;
    u8 closed;  // 0x94
    bool field_0x95;
    u8 pad_0x96[0x22];
    u32 field_0xb8;
    u8 pad_0xbc[0x1c];
    u32* field_0xd8;
    u32 field_0xe0;
    u8 pad_0xe4[0x1c];
    u32 field_0x100;
    u8 pad_0x104[0x1004];
    u64 field_0x1108;
    u8 pad_0x1110[0x5d6];
    bool field_0x16e6;
    u8 pad_0x16e7[0x1c1];
    u8 field_0x18a8[8];

    void vf_0x3d8() { reinterpret_cast<void (*)(UnkResetAI_l0fa940*)>(vtable[0x3d8 / 8])(this); }
};

void fn_71010fa940(UnkResetAI_l0fa940* self) {
    if (self->field_0x16e6) {
        self->field_0x16e6 = false;
        return;
    }
    u32 count = self->count;
    bool open = self->closed == 0;
    if (count == ((count != 0) & open))
        return;
    UnkTileOutline* outline = reinterpret_cast<UnkTileOutline*>(self->field_0x68);
    self->closed = 0;
    self->field_0x95 = true;
    self->count = 0;
    self->field_0x90 = 0;
    self->field_0xb8 = 0;
    for (u64 i = 0; i < self->field_0xe0; i++)
        fn_71002874dc(&self->field_0xd8[i]);
    self->field_0xe0 = 0;
    self->field_0x100 = 0;
    fn_7100119f98(outline, false);
    UnkWeakTarget** item = reinterpret_cast<UnkWeakTarget**>(&self->owner);
    self->field_0x1108 = 0;
    fn_7100874460(self->field_0x18a8, item);
    UnkPathOwner_l0fa940* owner = self->owner;
    if (!owner->field_0x1b4)
        return;
    UnkPathMovement_l0fa940* movement = owner->field_0x1f0;
    if (!movement || movement->field_0xf9)
        return;
    if (!fn_71010d0e38(reinterpret_cast<UnkMovement_71010d0e38*>(movement)))
        self->vf_0x3d8();
}
