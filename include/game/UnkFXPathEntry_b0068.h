#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "types.h"

// A file-path id paired with a word.
struct UnkFXPathEntry_b0068 {
    base::global::CFilePathStrId path;
    u64 field_0x8;

    // The take into a slot that holds no entry yet; `other` keeps the empty id.
    static void MoveConstruct(UnkFXPathEntry_b0068* slot, UnkFXPathEntry_b0068& other) {
        base::global::CFilePathStrId::MoveConstruct(&slot->path, other.path);
        slot->field_0x8 = other.field_0x8;
    }
};
