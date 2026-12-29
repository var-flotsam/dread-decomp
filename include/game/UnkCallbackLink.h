#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCallback_kr.h"

// A link in a list, with the object it is for and the function it calls.
struct UnkCallbackLink {
    void* list;
    UnkCallback_kr callback;

    explicit UnkCallbackLink(const UnkCallback_kr& callback) : list(nullptr), callback(callback) {}
};
