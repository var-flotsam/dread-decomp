#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkLocalQuery.h"
#include "game/logic/collision/UnkColliderResult.h"

// The leaf visitor of a polygon collection shape's tree walk (UnkLeafVisitor,
// src/game/logic/collision/CPolygonCollectionShape.cpp), as the walks that report hits use it.
template <class G, class E>
struct UnkPolygonHitLeafView {
    const G* shape;
    E extra;
    UnkLocalQuery* query;
    UnkColliderResult result;
};
