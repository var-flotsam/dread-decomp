// CInputComponent unit (tools/tu_map.py unit 1326): the component's update. It turns the buttons its listener heard
// of into actions (fn_7100872d00), queues an event for each, hands the events that are not blocked to the action
// listeners, and works out how far the two sticks are pushed.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInput.h"
#include "game/CActorComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU39.h"
#include "reflected/CInputComponent.h"
#include "types.h"

using base::input::InputEvent;
using base::math::CVector2D;

struct UnkActionOwner_l872d00;
struct UnkTimedList;
void fn_7100872d00(u32 buttons, UnkActionOwner_l872d00* owner);
void fn_710086f6a8(UnkTimedList* self, f32 dt);
bool fn_710087017c(u8* part);              // whether a block without a list of actions is on
bool fn_7100870200(u8* part, u32 action);  // whether the action is blocked
bool fn_7100870258(u8* part);              // whether the right half of the stick is blocked
bool fn_7100870280(u8* part);              // whether the left half is

struct UnkInputState_l873208 {
    u8 pad_0x0[0x70];
    u32 field_0x70;
};

// The component's owner as the update sees it.
struct UnkInputOwner_l873208 {
    u8 pad_0x0[0x1b8];
    UnkInputState_l873208* field_0x1b8;  // 0x1b8
    u8 pad_0x1c0[0x18];
    void* input;  // 0x1d8
    u8 pad_0x1e0[0x40];
    UnkAnimationComponent* animation;  // 0x220
};

static inline UnkInputOwner_l873208* OwnerOf(const CComponent* component) {
    return reinterpret_cast<UnkInputOwner_l873208*>(component->entity);
}

static inline u8* BlocksOf(CInputComponent* self) { return reinterpret_cast<u8*>(&self->blocks); }

// Whether the owner's animation has a track that ignores the input.
static inline bool TrackIgnoresInput(const CInputComponent* self) {
    UnkAnimationComponent* animation = OwnerOf(self)->animation;
    return animation && fn_710117b348(animation, fn_7100d0d6d8());
}

// Whether all input is kept away (fn_710087238c).
static inline bool IsInputBlocked(CInputComponent* self) {
    if (TrackIgnoresInput(self))
        return true;
    UnkInputState_l873208* state = OwnerOf(self)->field_0x1b8;
    if (state && state->field_0x70 == 2)
        return true;
    return fn_710087017c(BlocksOf(self));
}

// Whether an action is kept away (fn_71008723fc).
static inline bool IsActionBlocked(CInputComponent* self, EInputAction action) {
    if (TrackIgnoresInput(self))
        return true;
    return fn_7100870200(BlocksOf(self), static_cast<u32>(action));
}

template <class T>
static inline void Push(NamedQueue<T>& queue, const T& value) {
    if (queue.count < queue.capacity) {
        queue.items[queue.count] = value;
        ++queue.count;
    }
}

static inline void PushEvent(CInputComponent* self, EInputAction action, u32 phase, f32 time, f32 step, f32 value,
                             bool blocked) {
    ActionEvent event;
    event.action = action;
    event.phase = phase;
    event.time = time;
    event.blocked = blocked;
    event.step = step;
    event.field_0x14 = true;
    event.value = value;
    Push(self->events, event);
}

static inline const InputEvent& EventAt(const CInputComponent* self, s32 index) {
    return self->input_listener.events[index];
}

// Queues the actions of the buttons the listener heard of.
static inline void QueueEvents(CInputComponent* self, f32 dt) {
    const u32 count = self->input_listener.event_count;
    self->events.count = 0;
    self->button_actions.count = 0;
    for (u32 i = 0; i < count; ++i) {
        const InputEvent& input = EventAt(self, i);
        fn_7100872d00(input.button, reinterpret_cast<UnkActionOwner_l872d00*>(&self->button_actions));
        for (u32 j = 0; j < self->button_actions.count; ++j) {
            switch (self->button_actions.items[j]) {
            case EInputAction::MoveX: {
                f32 value = input.value;
                if (!IsActionBlocked(self, EInputAction::MoveX) &&
                    !(fn_7100870280(BlocksOf(self)) && input.value < 0.0f) &&
                    !(fn_7100870258(BlocksOf(self)) && input.value > 0.0f)) {
                    self->move.direction.x = value;
                } else {
                    self->move.direction.x = value = 0.0f;
                }
                if (value == 0.0f) {
                    switch (input.phase) {
                    case 3:
                        PushEvent(self, self->button_actions.items[j], 3, input.time, dt, value,
                                  IsActionBlocked(self, self->button_actions.items[j]));
                        break;
                    case 2:
                        PushEvent(self, self->button_actions.items[j], 3, input.time, dt, value,
                                  IsActionBlocked(self, self->button_actions.items[j]));
                        break;
                    }
                } else {
                    PushEvent(self, self->button_actions.items[j], input.phase, input.time, dt, value,
                              IsActionBlocked(self, self->button_actions.items[j]));
                }
                break;
            }
            case EInputAction::MoveY:
                if (!IsActionBlocked(self, EInputAction::MoveY))
                    self->move.direction.y = input.value;
                PushEvent(self, self->button_actions.items[j], input.phase, input.time, dt, input.value,
                          IsActionBlocked(self, self->button_actions.items[j]));
                break;
            case EInputAction::LookX:
                if (!IsActionBlocked(self, EInputAction::LookX))
                    self->look.direction.x = input.value;
                PushEvent(self, self->button_actions.items[j], input.phase, input.time, dt, input.value,
                          IsActionBlocked(self, self->button_actions.items[j]));
                break;
            case EInputAction::LookY:
                if (!IsActionBlocked(self, EInputAction::LookY))
                    self->look.direction.y = input.value;
                PushEvent(self, self->button_actions.items[j], input.phase, input.time, dt, input.value,
                          IsActionBlocked(self, self->button_actions.items[j]));
                break;
            default:
                PushEvent(self, self->button_actions.items[j], input.phase, input.time, dt, input.value,
                          IsActionBlocked(self, self->button_actions.items[j]));
                break;
            }
        }
        self->button_actions.count = 0;
    }
}

// Hands an event to every listener whose owner has input.
static inline void Tell(CInputComponent* self, const ActionEvent& event) {
    if (event.blocked)
        return;
    for (auto* node = self->action_listeners.first; node; node = node->next) {
        CComponent* owner = node->value->owner;
        if (owner && OwnerOf(owner) && OwnerOf(owner)->input && fn_710024fbc8(owner))
            Push(*node->value, event);
    }
}

// Adds the event's action to the bits of its phase.
static inline void Note(CInputComponent* self, const ActionEvent& event) {
    if (event.blocked)
        return;
    switch (event.phase) {
    case 1:
        self->pressed_actions |= static_cast<u32>(event.action);
        break;
    case 2:
        self->held_actions |= static_cast<u32>(event.action);
        break;
    case 3:
        self->released_actions |= static_cast<u32>(event.action);
        break;
    }
}

static inline void TellEvents(CInputComponent* self) {
    const u32 count = self->events.count;
    for (u32 i = 0; i < count; ++i) {
        const ActionEvent& event = self->events.items[i];
        Tell(self, event);
        Note(self, event);
    }
}

// Whether a number is as good as zero.
static inline bool IsNearZero(f32 value) { return value - 0.001f <= 0.0f && value + 0.001f >= 0.0f; }

static inline f32 Clamp(f32 v, f32 min, f32 max) { return v <= min ? min : (v >= max ? max : v); }

// Splits a stick's place into its direction and how far it is pushed, at most 1.
static inline void Normalize(AnalogInput& stick) {
    const f32 length = base::math::Length(stick.direction);
    stick.amount = length;
    if (!IsNearZero(length)) {
        stick.direction.x /= length;
        stick.direction.y /= length;
        stick.amount = Clamp(length, -1.0f, 1.0f);
    }
}

// Whether the stick was let go before and is pushed now, or is pushed the other way along x.
static inline bool IsPushedAnew(const CInputComponent* self) {
    return (self->last_move.amount == 0.0f && self->move.amount > 0.0f) ||
           (self->last_move.direction.x == 0.0f && self->move.direction.x != 0.0f) ||
           (self->last_move.direction.x < 0.0f && self->move.direction.x > 0.0f) ||
           (self->last_move.direction.x > 0.0f && self->move.direction.x < 0.0f);
}

void fn_7100873208(CInputComponent* self, f32 dt) {
    if (!fn_710002fb70(&self->move_holds)) {
        self->last_move.amount = self->move.amount;
        self->last_move.direction.x = self->move.direction.x;
        self->last_move.direction.y = self->move.direction.y;
    }
    self->move.direction.x = g_unk_7101647780.x;
    self->move.direction.y = g_unk_7101647780.y;
    self->move.amount = 0.0f;
    self->look.direction.x = g_unk_7101647780.x;
    self->look.direction.y = g_unk_7101647780.y;
    self->look.amount = 0.0f;
    if (!fn_710024fbc8(self)) {
        self->input_listener.event_count = 0;
        return;
    }
    fn_710086f6a8(reinterpret_cast<UnkTimedList*>(&self->blocks), dt);
    if (IsInputBlocked(self)) {
        self->input_listener.event_count = 0;
        return;
    }

    self->released_actions = 0;
    self->held_actions = 0;
    self->pressed_actions = 0;
    if (!IsInputBlocked(self)) {
        QueueEvents(self, dt);
        TellEvents(self);
    }
    self->input_listener.event_count = 0;
    Normalize(self->move);
    Normalize(self->look);
    fn_7100874460(&self->on_updated, reinterpret_cast<UnkWeakTarget**>(&self->entity));

    if (fn_710002fb70(&self->move_holds_until_pushed)) {
        UnkAnimationComponent* animation = OwnerOf(self)->animation;
        if (!(animation && fn_710117b348(animation, fn_7100c28ce8())) && IsPushedAnew(self)) {
            for (base::NamedHolds::Hold* hold = self->move_holds_until_pushed.first; hold; hold = hold->next)
                fn_710002ffb4(reinterpret_cast<UnkGuiKeyList*>(&self->move_holds), &hold->name);
        }
    }
    self->last_move.amount = self->move.amount;
    self->last_move.direction.x = self->move.direction.x;
    self->last_move.direction.y = self->move.direction.y;
    if (fn_710002fb70(&self->move_holds)) {
        self->move.direction.x = 0.0f;
        self->move.direction.y = 0.0f;
        self->move.amount = 0.0f;
    }
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
