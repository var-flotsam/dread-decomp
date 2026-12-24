// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// What spells base::global::CRntVector<CActorComponentDef*> as a member (CActorDef's components, which
// CActorDef_ReadComponents creates and appends): the array of the definition's component definitions. A
// member of it needs no more of CActorComponentDef than its name (reflected/CActorComponentDef.h lays the
// class out).
#include "base/global/CRntVector.h"

class CActorComponentDef;
