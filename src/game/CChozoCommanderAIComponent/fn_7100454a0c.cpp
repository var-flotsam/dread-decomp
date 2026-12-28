// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkTU218.h"
#include "game/UnkTimelineComponent.h"

extern const u64 g_unk_71016496f8;
extern const u64 g_unk_7101649700;
extern const u64 g_unk_7101649708;

struct UnkHolder_7100454a0c {
    u8 pad_0x0[0x78];
    void* field_0x78;  // 0x78
};

struct Unk3_7100454a0c {
    u8 pad_0x0[0x138];
    UnkHolder_7100454a0c* field_0x138;  // 0x138
};

struct UnkComp_7100454a0c {
    u8 pad_0x0[0x50];
    Unk3_7100454a0c* field_0x50;  // 0x50
};

struct UnkOwner_7100454a0c {
    u8 pad_0x0[0x228];
    UnkComp_7100454a0c* field_0x228;  // 0x228
    u8 pad_0x230[0x2e8 - 0x230];
    UnkTimelineComponent* field_0x2e8;  // 0x2e8
};

struct UnkAI_7100454a0c {
    u8 pad_0x0[0x30];
    UnkOwner_7100454a0c* field_0x30;  // 0x30
    u8 pad_0x38[0x1140 - 0x38];
    u32 field_0x1140;  // 0x1140
    u8 pad_0x1144[0x15cfc - 0x1144];
    bool field_0x15cfc;  // 0x15cfc
    u8 pad_0x15cfd[3];
    f32 field_0x15d00;  // 0x15d00
    bool field_0x15d04;  // 0x15d04
    bool field_0x15d05;  // 0x15d05
    u8 pad_0x15d06[0x15d70 - 0x15d06];
    bool field_0x15d70;  // 0x15d70
};

// Switches the state at +0x15cfc: tells the object behind the owner's +0x228 and keys the owner's
// timeline with the key for the new state, then restarts the counter at +0x15d00.
void fn_7100454a0c(UnkAI_7100454a0c* self, bool value) {
    using namespace base::reflection;
    if (value == self->field_0x15cfc)
        return;
    if (self->field_0x1140 != 0)
        return;
    if (self->field_0x15d70)
        return;
    if (!self->field_0x15d04 && !self->field_0x15d05 && value)
        self->field_0x15d04 = true;
    UnkComp_7100454a0c* comp = self->field_0x30->field_0x228;
    if (!comp)
        return;
    Unk3_7100454a0c* node = comp->field_0x50;
    UnkTimelineComponent* timeline = self->field_0x30->field_0x2e8;
    if (!node)
        return;
    if (!timeline)
        return;
    fn_7100199420(node->field_0x138->field_0x78, &g_unk_71016496f8, value);
    const u64* key = value ? &g_unk_7101649700 : &g_unk_7101649708;
    UnkReflTypeIdArg arg;
    arg.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, key, &arg.id, false, -1.0f);
    self->field_0x15cfc = value;
    self->field_0x15d00 = 0.0f;
}
