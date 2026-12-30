#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GUI/CompositionMembers.h"

// GUI::GalleryItem with a destructor that does nothing, which makes it not trivially copyable
// (base::global::CRntVector's kTrivial).
struct UnkGalleryItem_7100af6b44 : GUI::GalleryItem {
    ~UnkGalleryItem_7100af6b44() {}
};
