#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"

// A node of a singly linked list of actors.
struct UnkActorNode {
    UnkActor* actor;
    UnkActorNode* next;
};
