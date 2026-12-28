#pragma once

// The player's input as actions (the names are inferred: no RTTI, reflected type or string names them). Each update
// CInputComponent (fn_7100873208) turns the buttons its InputListener heard of (base/input/InputListener.h) into the
// actions they are bound to (fn_7100872d00), an ActionEvent for each, and hands those that are not blocked to every
// ActionListener on its list; the listeners' owners read their own events in their update.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <array>

#include "base/LinkedList.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "reflected/EInputAction.h"
#include "types.h"

class CComponent;

struct ActionEvent {
    EInputAction action;
    u32 phase;     // 0x4: 1 when it is pressed, 2 while it is held, 3 when it is let go
    f32 time;      // 0x8: the time of the button's event
    bool blocked;  // 0xc: an InputBlock or a CCharClassIgnoreInputTrack keeps it from the listeners
    f32 step;      // 0x10: the step of the update that made it
    // Documented unknown: set in every event and copied with it, and nothing found reads it
    // (data/documented_unknowns.csv)
    bool field_0x14;
    f32 value;     // 0x18: how far the button or stick is pushed
};
static_assert(sizeof(ActionEvent) == 0x1c, "ActionEvent layout");

// A named array of a fixed size, filled again in each update; the constructors allocate `items`.
template <class T>
struct NamedQueue {
    virtual ~NamedQueue();

    base::global::CRntString name;  // 0x8
    u32 capacity;                   // 0x38
    u32 count;                      // 0x3c
    T* items;                       // 0x40
};
static_assert(sizeof(NamedQueue<ActionEvent>) == 0x48, "NamedQueue layout");

// The events a component hears of: fn_7100872860 puts it on CInputComponent's list and fn_7100872908 takes it off.
struct ActionListener : NamedQueue<ActionEvent> {
    CComponent* owner;  // 0x48: null while it is on no list
};
static_assert(sizeof(ActionListener) == 0x50, "ActionListener layout");

// Input that is kept from the listeners under a name: the listed actions or half of the move input, else every action.
struct InputBlock {
    base::global::CStrId name;
    f32 time_left;                  // 0x8: below 0 when it has no end
    base::LinkedList<EInputAction> actions;
    bool block_right;               // 0x40: keeps the right half of the analog input away (fn_7100870258)
    bool block_left;                // 0x41: keeps its left half away (fn_7100870280)
};
static_assert(sizeof(InputBlock) == 0x48, "InputBlock layout");

// A stick's place: the way it is pushed, made one long when it is pushed at all, and how far.
struct AnalogInput {
    base::math::CVector2D direction;
    f32 amount;
};
static_assert(sizeof(AnalogInput) == 0xc, "AnalogInput layout");
