// behaviortree::CVulkranChaseAction: unless the movement is blocked or in state 4 or 2, refreshes the
// chase flag (+0x48) and, when it is set, hands a kind-6 parameter block with a callback to the target.
// Names and layouts are placeholders.
#include "game/CEnemyMovement.h"
#include "game/behaviortree/CGoToSideAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

char* fn_71006d8494(char* p0);

struct UnkOwner_6d7f78 {
    u8 pad_0x0[0x218];
    void* field_0x218;
    u8 pad_0x220[0x78];
    void* field_0x298;
};

struct UnkScene_6d7f78 {
    u8 pad_0x0[0x14733];
    u8 field_0x14733;
};

struct UnkAction_6d7f78 {
    u8 pad_0x0[0x18];
    UnkOwner_6d7f78* field_0x18;
    u8 pad_0x20[0x10];
    UnkScene_6d7f78* field_0x30;
    u8 pad_0x38[0x10];
    u8 field_0x48;
    u8 field_0x49;
    u8 pad_0x4a[2];
    f32 field_0x4c;
    u8 pad_0x50[0xa];
    u8 field_0x5a;
};

// The kind-6 block, with a callback (object and function) at +0x20.
struct UnkParams6_6d7f78 {
    void** vtable;
    u8 field_0x8[13];
    u8 pad_0x15[3];
    f32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    void* field_0x20;
    char* (*field_0x28)(char*);
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 field_0x38;
    u8 field_0x39;
};

bool fn_71006d75dc(UnkAction_6d7f78* self, f32* out_value, u8* out_flag);

bool fn_71006d7f78(UnkAction_6d7f78* self) {
    if (!self->field_0x5a)
        return true;
    UnkOwner_6d7f78* owner = self->field_0x18;
    void* movement = owner->field_0x218;
    void* target = owner->field_0x298;
    if (fn_71010cab0c(movement) || fn_71010cc3a4(movement) == 4 || fn_71010cc3a4(movement) == 2)
        return true;
    if (self->field_0x30 && self->field_0x30->field_0x14733)
        self->field_0x48 = fn_71006d75dc(self, &self->field_0x4c, &self->field_0x49);
    bool done = target && self->field_0x48;
    if (done) {
        UnkParams6_6d7f78 params;
        __builtin_memset(params.field_0x8, 0, 13);
        params.vtable = g_unk_7101a25fb0 + 2;
        params.field_0x34 = 6;
        params.field_0x18 = 1.0f;
        params.field_0x38 = self->field_0x49;
        params.field_0x39 = 1;
        params.field_0x1c = 1;
        params.field_0x30 = 1;
        params.field_0x20 = self;
        params.field_0x28 = fn_71006d8494;
        fn_71006f4b0c(target, &params, 1);
        done = true;
    }
    return done;
}
