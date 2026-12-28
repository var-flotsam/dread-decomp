#pragma once

// AnimationListener (inferred name; no reflection type, RTTI or string names it): the registration of an
// object that listens to an actor's animation component, 0x20 bytes, held by value by behaviour actions and
// attacks. Its virtual table is the original's object at 0x7101a22d48. An owner sets `context` to itself and
// `callback` to its handler, takes the component's weak handle (fn_7100316018) and adds the registration to the
// component's list at +0x438 (fn_710117b3e8); the destructor (fn_71003149a8) takes it off that list
// (fn_710117b3f0) while the component is alive and drops the handle's count. The component calls the callback
// with each message about the actions it plays (kind 1 when an action ends).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/WeakHandleRef.h"
#include "types.h"

struct AnimationMessage;  // the message's kind, then the action it is about; not laid out here

class AnimationListener {
public:
    AnimationListener() = default;
    // A copy counts the handle too. Defined in game/AnimationListenerCopy.h, for the sources that copy one.
    AnimationListener(const AnimationListener& other);
    virtual ~AnimationListener();
    void* context;                                               // 0x8: the owner, untyped by design
    u32 (*callback)(void* context, AnimationMessage* message);  // 0x10
    WeakHandleRef component;                                     // 0x18: the animation component listened to
};
static_assert(sizeof(AnimationListener) == 0x20, "AnimationListener layout");
