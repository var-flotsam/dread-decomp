#pragma once

// GUI::CSprite (tools/tu_map.py unit 2756, named after the class by reflection) as the hand-written
// screens use it: a display object (game/UnkGuiDisplayObject.h) that shows an image. Only the
// setters the callers share are declared; the names are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CStrId.h"
#include "game/UnkGuiDisplayObject.h"
#include "types.h"

// A sprite: a display object with members this does not list yet (0x1f0 bytes).
struct UnkGuiSprite : UnkGuiDisplayObject {};

// Sets the sprite's image from an id of the form "sheet/image": the two parts become string ids,
// compared with the ones the sprite has (+0x1c8, +0x1d0). Not decompiled yet.
void fn_71011f8bdc(UnkGuiSprite* self, base::global::CStrId id);
