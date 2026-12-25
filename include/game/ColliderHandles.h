#pragma once

// What spells base::global::CRntDictionary<u32, WeakHandle*> as a member (CPowerBombMovement's colliders, at
// +0x4f0): a collider's id to its weak handle. fn_7100ab0fdc adds what the blast reaches, keyed by the word at +0x10
// of the collider the handle names; fn_7100ab13c8 walks the list, and the update drops every handle (its key type is
// typed by its size: the key is hashed as itself). A member of it needs no more of the handle than its name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"

struct WeakHandle;
