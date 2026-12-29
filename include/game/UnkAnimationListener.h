#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimationListener.h"
#include "game_s2/WeakHandle.h"

struct UnkCopiedWeakRef : WeakHandleRef {
    inline UnkCopiedWeakRef& operator=(const UnkCopiedWeakRef& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkAnimationListener {
    virtual ~UnkAnimationListener();
    void* context;
    u32 (*callback)(void* context, AnimationMessage* message);
    UnkCopiedWeakRef component;
};
static_assert(sizeof(UnkAnimationListener) == sizeof(AnimationListener), "UnkAnimationListener layout");
