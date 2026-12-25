#pragma once

// GUI::CDisplayObjectDef's layout (tools/tu_map.py unit 1669; 0x90 bytes), for the sources that search its tree
// (the unit header game/GUI/CDisplayObjectDef.h stays declarations only). The constructor and destructor in
// src/game/GUI/CDisplayObjectDef/CDisplayObjectDef_Lifecycle_ovb0108.cpp still write the same layout out on
// their own (UnkDisplayObjectDef_ovb0108).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkDisplayObjectDef {
    void* vtable;
    base::global::CRntString name;                         // 0x8
    base::global::CRntVector<void*> children;              // 0x38
    base::global::CRntVector<UnkDisplayObjectDef*> items;  // 0x60
    UnkDisplayObjectDef** cursor;                          // 0x88: where a search resumes
};
static_assert(sizeof(UnkDisplayObjectDef) == 0x90, "placeholder layout");
