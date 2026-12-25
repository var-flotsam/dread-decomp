#pragma once

// TimelineListener (inferred name; no reflection type, RTTI or string names it): the registration of an object
// that listens to an actor's timeline component, 0x20 bytes, held by value by components, as AnimationListener is
// for the animation component. Its virtual table is the original's object at 0x7101a77000. An owner sets `context`
// to itself and `callback` to its handler, takes the component's weak handle (fn_710082efe8) and adds the
// registration to the component's set at +0xf8 (fn_7100a2d4c8); the destructor (fn_710082dad4) takes it off that
// set (fn_7100a2d4d0) while the component is alive and drops the handle's count. The component calls the callback
// with each message about a timeline (kind 1 when it is over).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct WeakHandle;
struct TimelineMessage;  // the message's kind first; not laid out here

class TimelineListener {
public:
    virtual ~TimelineListener();
    void* context;                                              // 0x8: the owner, untyped by design
    void (*callback)(void* context, TimelineMessage* message);  // 0x10
    WeakHandle* timeline;                                       // 0x18: the timeline component listened to
};
static_assert(sizeof(TimelineListener) == 0x20, "TimelineListener layout");
