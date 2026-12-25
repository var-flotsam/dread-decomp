// behaviortree::CSwitchBetweenAIModesAction: the message handler. A message whose source's id matches the
// current mode name either starts the mode (kind 1: applies the two animation settings once) or flags it
// (kind 2). Always returns true.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkMsgSource_bcbc {
    u8 pad_0x0[0x38];
    void* id;  // 0x38
};

struct UnkMsgSender_bcbc {
    u8 pad_0x0[0x10];
    UnkMsgSource_bcbc* source;  // 0x10
};

struct UnkMessage_bcbc {
    u32 kind;
    UnkMsgSender_bcbc* sender;  // 0x8
};

struct UnkSwitchModesAction_bcbc {
    u8 pad_0x0[0x48];
    u32 field_0x48;
    u32 field_0x4c;
    u8 pad_0x50[0x19];
    u8 field_0x69;
    u8 field_0x6a;
    u8 pad_0x6b[5];
    CStrId current;  // 0x70
    bool flag_0x78;
    bool flag_0x79;
    bool started;  // 0x7a
    u8 pad_0x7b[0xd];
    UnkActorTarget* anim;  // 0x88
};
static_assert(__builtin_offsetof(UnkSwitchModesAction_bcbc, current) == 0x70, "layout");

bool fn_710036bcbc(UnkSwitchModesAction_bcbc* self, UnkMessage_bcbc* msg) {
    if (!msg->sender || !msg->sender->source || msg->sender->source->id != self->current.data)
        return true;
    switch (msg->kind) {
    case 1:
        self->field_0x69 = 1;
        self->field_0x6a = 0;
        if (!self->started) {
            if (self->anim) {
                if (self->field_0x4c)
                    fn_7101178e08(self->anim, self->field_0x4c, false, false, -1.0f);
                if (self->field_0x48)
                    fn_710117662c(self->anim, self->field_0x48, 0, self->flag_0x78, self->flag_0x79, -1.0f);
            }
            self->started = true;
        }
        break;
    case 2:
        self->field_0x6a = 1;
        break;
    }
    return true;
}
