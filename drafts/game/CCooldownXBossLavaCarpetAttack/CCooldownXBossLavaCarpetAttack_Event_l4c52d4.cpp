// CCooldownXBossLavaCarpetAttack unit (tools/tu_map.py): an event handler. On a kind-1 event it checks the
// source's hash against the set the current phase (+0x1c8) listens for and runs fn_71004c4194 on a hit; in
// phase 0 one hash first sends the owner's animation an action. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "types.h"

extern u64 g_unk_7101649a88;
extern u64 g_unk_7101649a90;

struct UnkLavaHashed_l4c52d4 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkLavaSourceInner_l4c52d4 {
    u8 pad_0x0[0x38];
    UnkLavaHashed_l4c52d4* field_0x38;
};

struct UnkLavaSource_l4c52d4 {
    u8 pad_0x0[0x10];
    UnkLavaSourceInner_l4c52d4* field_0x10;
};

struct UnkLavaEvent_l4c52d4 {
    s32 kind;
    UnkLavaSource_l4c52d4* source;  // 0x8
};

struct UnkLavaOwner_l4c52d4 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
};

struct UnkLavaAttack_l4c52d4 {
    u8 pad_0x0[0x8];
    UnkLavaOwner_l4c52d4* owner;  // 0x8
    u8 pad_0x10[0x98 - 0x10];
    s32 field_0x98;
    u8 pad_0x9c[0x1c8 - 0x9c];
    s32 phase;  // 0x1c8
};

void fn_71004c4194(UnkLavaAttack_l4c52d4* self);

bool fn_71004c52d4(UnkLavaAttack_l4c52d4* self, const UnkLavaEvent_l4c52d4* event) {
    if (event->kind != 1)
        return true;

    u64 hash = event->source->field_0x10->field_0x38->hash;
    switch (self->phase) {
    case 0:
        switch (hash) {
        case 0x448a201eb3361eff:
            UnkSpitSend(self->owner->animation, self->field_0x98 == 0 ? g_unk_7101649a88 : g_unk_7101649a90,
                        0xf4061ff25a2163d6);
            fn_71004c4194(self);
            break;
        case 0x96085742d7817ba9:
            fn_71004c4194(self);
            break;
        case 0x06bd89d31947da43:
            fn_71004c4194(self);
            break;
        case 0x2e5e7cfb33af2aab:
            fn_71004c4194(self);
            break;
        case 0x354d21b5235ecc6b:
            fn_71004c4194(self);
            break;
        }
        break;
    case 1:
        switch (hash) {
        case 0x96085742d7817ba9:
            fn_71004c4194(self);
            break;
        case 0x06bd89d31947da43:
        case 0x2e5e7cfb33af2aab:
            fn_71004c4194(self);
            break;
        case 0x354d21b5235ecc6b:
            fn_71004c4194(self);
            break;
        case 0x67a365a9fbf42bef:
        case 0x67668f84bdf4d2e3:
            fn_71004c4194(self);
            break;
        }
        break;
    default:
        switch (hash) {
        case 0x96085742d7817ba9:
            fn_71004c4194(self);
            break;
        case 0x06bd89d31947da43:
            fn_71004c4194(self);
            break;
        case 0x2e5e7cfb33af2aab:
            fn_71004c4194(self);
            break;
        case 0x354d21b5235ecc6b:
            fn_71004c4194(self);
            break;
        }
        break;
    }
    return true;
}
