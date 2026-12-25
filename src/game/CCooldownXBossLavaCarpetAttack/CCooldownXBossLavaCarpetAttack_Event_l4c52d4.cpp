// CCooldownXBossLavaCarpetAttack's unit: an event handler. On a kind-1 event it checks the source's hash against
// the set the current phase listens for; on a hit it runs fn_71004c4194, in phase 0 sending the owner's
// animation an action first for one of the hashes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkTU1730.h"
#include "types.h"

// An action's id, defined in another unit; the type is only declared here.
struct UnkActionId_l4c52d4;

extern const UnkActionId_l4c52d4 g_unk_7101649a88;
extern const UnkActionId_l4c52d4 g_unk_7101649a90;

struct UnkLavaHashed_l4c52d4 {
    u8 pad_0x0[0x30];
    s64 hash;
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

// Sends the picked id with mode 0 on all timeline layers.
inline void SendPicked(void* target, const UnkActionId_l4c52d4& picked, u64 kind) {
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    u64 hash = reinterpret_cast<const u64&>(picked);
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, hash, kind, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}

bool fn_71004c52d4(UnkLavaAttack_l4c52d4* self, const UnkLavaEvent_l4c52d4* event) {
    if (event->kind != 1)
        return true;

    s64 hash = event->source->field_0x10->field_0x38->hash;
    switch (self->phase) {
    case 0:
        switch (hash) {
        case 0x448a201eb3361eff:
            SendPicked(self->owner->animation, self->field_0x98 == 0 ? g_unk_7101649a88 : g_unk_7101649a90,
                       0xf4061ff25a2163d6);
            fn_71004c4194(self);
            break;
        case static_cast<s64>(0x96085742d7817ba9):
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
        case 0x67668f84bdf4d2e3:
        case 0x67a365a9fbf42bef:
            fn_71004c4194(self);
            break;
        case static_cast<s64>(0x96085742d7817ba9):
            fn_71004c4194(self);
            break;
        case 0x06bd89d31947da43:
        case 0x2e5e7cfb33af2aab:
            fn_71004c4194(self);
            break;
        case 0x354d21b5235ecc6b:
            fn_71004c4194(self);
            break;
        }
        break;
    default:
        switch (hash) {
        case 0x2e5e7cfb33af2aab:
            fn_71004c4194(self);
            break;
        case static_cast<s64>(0x96085742d7817ba9):
            fn_71004c4194(self);
            break;
        case 0x06bd89d31947da43:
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
