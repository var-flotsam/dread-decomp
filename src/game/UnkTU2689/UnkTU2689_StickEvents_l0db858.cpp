// Unit 2689 (the player movement): turns the move stick's place into the action events a real stick would give:
// each axis is pressed, held (with the raw action beside it) or let go against its last place, and MoveX is let go
// once when the stick is no longer driven.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/ActionInput.h"
#include "game/UnkVec2.h"
#include "types.h"

u64 fn_710006c578(char* p0);

struct UnkStickOwner_l0db858 {
    u8 pad_0x0[0x700];
    bool was_driven;  // 0x700
    u8 pad_0x701[0x7];
    char points[0x8];  // 0x708: a keyed point list (game/UnkKeyedPointList.h)
    u32 point_count;   // 0x710
};

enum {
    kPressed = 1,
    kHeld = 2,
    kLetGo = 3,
};

static inline void Push(NamedQueue<ActionEvent>* events, const ActionEvent& event) {
    if (events->count < events->capacity) {
        events->items[events->count] = event;
        events->count++;
    }
}

// The time, the step and the block are left unset, as in the original.
static inline void PushAction(NamedQueue<ActionEvent>* events, EInputAction action, u32 phase,
                              const f32& value) {
    ActionEvent event;
    event.action = action;
    event.phase = phase;
    event.field_0x14 = true;
    event.value = value;
    Push(events, event);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71010db858(UnkStickOwner_l0db858* self, NamedQueue<ActionEvent>* events, f32 prev_x, f32 prev_y) {
    if (self->point_count != 0) {
        const UnkVec2 stick = *reinterpret_cast<const UnkVec2*>(fn_710006c578(self->points));
        bool pressed_x = prev_x == 0.0f && stick.x != 0.0f;
        bool let_go_x = prev_x != 0.0f && stick.x == 0.0f;
        bool pressed_y = prev_y == 0.0f && stick.y != 0.0f;
        bool let_go_y = prev_y != 0.0f && stick.y == 0.0f;

        if (pressed_x)
            PushAction(events, EInputAction::MoveX, kPressed, stick.x);
        if (__builtin_fabsf(stick.x) > 0.0f) {
            PushAction(events, EInputAction::MoveX, kHeld, stick.x);
            PushAction(events, EInputAction::RawMove, kHeld, stick.x);
        } else if (let_go_x) {
            PushAction(events, EInputAction::MoveX, kLetGo, stick.x);
        }

        if (pressed_y)
            PushAction(events, EInputAction::MoveY, kPressed, stick.y);
        if (__builtin_fabsf(stick.y) > 0.0f) {
            PushAction(events, EInputAction::MoveY, kHeld, stick.y);
            PushAction(events, EInputAction::RawLook, kHeld, stick.y);
        } else if (let_go_y) {
            PushAction(events, EInputAction::MoveY, kLetGo, stick.y);
        }
    } else if (prev_x != 0.0f && self->was_driven) {
        bool has_move = false;
        for (u32 i = 0; i < events->count; i++) {
            if (events->items[i].action == EInputAction::MoveX) {
                has_move = true;
                break;
            }
        }
        if (!has_move)
            PushAction(events, EInputAction::MoveX, kLetGo, 0.0f);
    }
    self->was_driven = self->point_count != 0;
}
