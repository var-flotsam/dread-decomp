// Unit 2553 (game manager): folds the queued events of the frame into button flags and two axis values,
// then forwards them to the handler object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkInputHolder.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/nn/time.h"
#include "types.h"

struct UnkPadInputId_ldee000 {
    u8 pad_0x0[0x10];
    u32 current;  // 0x10
};


struct UnkEvent_ldee000 {
    u32 kind;
    u32 state;  // 0x4
    u32 field_0x8;
    f32 value;  // 0xc
    u32 field_0x10;
};

struct UnkHandler_ldee000 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88(f32 x, f32 y);
    virtual void vf_0x90();

    u8 pad_0x8[0x30];
    bool field_0x38;
    bool field_0x39;
    bool field_0x3a;
    bool field_0x3b;
    bool field_0x3c;
};

struct UnkOwner_ldee000 {
    u8 pad_0x0[0x498];
    UnkHandler_ldee000* handler;  // 0x498
    u8 pad_0x4a0[0x10f0 - 0x4a0];
    UnkEvent_ldee000 events[120];  // 0x10f0
    u32 event_count;               // 0x1a50
};
static_assert(__builtin_offsetof(UnkOwner_ldee000, event_count) == 0x1a50, "");

static inline UnkInputHolder* InputHolder() {
    UnkInputHolder* holder = g_unk_7101d47340;
    if (!holder) {
        holder = static_cast<UnkInputHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(holder);
        g_unk_7101d47340 = holder;
    }
    return holder;
}

void fn_7100dee000(UnkOwner_ldee000* self) {
    UnkInputHolder* holder = InputHolder();
    bool button_0x8 = false;
    bool button_0x4 = false;
    bool current = false;
    bool button_0x80 = false;
    f32 x = 0.0f;
    f32 y = 0.0f;
    for (u32 i = 0; i != self->event_count; ++i) {
        const UnkEvent_ldee000& event = self->events[static_cast<s32>(i)];
        if (event.kind == reinterpret_cast<const UnkPadInputId_ldee000*>(holder->input)->current) {
            current |= event.state == 1;
        } else {
            switch (event.kind) {
            case 0x80:
                button_0x80 |= event.state == 1;
                break;
            case 0x8:
                button_0x8 |= event.state == 1;
                break;
            case 0x800000:
                y = event.value;
                break;
            case 0x400000:
                x = event.value;
                break;
            case 0x4:
                button_0x4 |= event.state == 1;
                break;
            }
        }
    }
    self->event_count = 0;
    fn_7100de4a60();
    UnkHandler_ldee000* handler = self->handler;
    if (button_0x8) {
        if (handler && handler->field_0x38)
            handler->vf_0x78();
    } else if (!button_0x80) {
        if (button_0x4) {
            if (handler && handler->field_0x39)
                handler->vf_0x80();
        } else if (current && handler && handler->field_0x3c) {
            handler->vf_0x90();
        }
    }
    if (handler && handler->field_0x3a)
        handler->vf_0x88(x, y);
}
