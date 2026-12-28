// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CRntVector.h"

struct UnkObject_7100f12b18 {
    virtual void vf_0x0();
    virtual void vf_0x8();
};

struct Unk0_7100f12b18 {
    UnkObject_7100f12b18* field_0x0;   // 0x0
    UnkObject_7100f12b18* field_0x8;   // 0x8
    UnkObject_7100f12b18* field_0x10;  // 0x10
    UnkObject_7100f12b18* field_0x18;  // 0x18
    UnkObject_7100f12b18* field_0x20;  // 0x20
    UnkObject_7100f12b18* field_0x28;  // 0x28
    UnkObject_7100f12b18* field_0x30;  // 0x30
    UnkObject_7100f12b18* field_0x38;  // 0x38
    UnkObject_7100f12b18* field_0x40;  // 0x40
};

struct UnkList_7100f12b18 {
    u8 pad_0x0[8];
    Unk0_7100f12b18** field_0x8;  // 0x8
    u32 field_0x10;                   // 0x10
};

bool fn_7100f12b18(UnkList_7100f12b18* self) {
    bool result = false;
    Unk0_7100f12b18** end = self->field_0x8 + self->field_0x10;
    for (Unk0_7100f12b18** it = self->field_0x8; it != end; ++it) {
        Unk0_7100f12b18* entry = *it;
        if (entry->field_0x0) {
            entry->field_0x0->vf_0x8();
            entry->field_0x0 = nullptr;
            if (entry->field_0x8) {
                entry->field_0x8->vf_0x8();
                entry->field_0x8 = nullptr;
            }
            if (entry->field_0x10) {
                entry->field_0x10->vf_0x8();
                entry->field_0x10 = nullptr;
            }
            if (entry->field_0x18) {
                entry->field_0x18->vf_0x8();
                entry->field_0x18 = nullptr;
            }
            if (entry->field_0x20) {
                entry->field_0x20->vf_0x8();
                entry->field_0x20 = nullptr;
            }
            if (entry->field_0x28) {
                entry->field_0x28->vf_0x8();
                entry->field_0x28 = nullptr;
            }
            if (entry->field_0x30) {
                entry->field_0x30->vf_0x8();
                entry->field_0x30 = nullptr;
            }
            if (entry->field_0x38) {
                entry->field_0x38->vf_0x8();
                entry->field_0x38 = nullptr;
            }
            if (entry->field_0x40) {
                entry->field_0x40->vf_0x8();
            }
            result = true;
        }
        if (entry) {
            fn_7100083c00(entry);
        }
    }
    self->field_0x10 = 0;
    return result;
}
