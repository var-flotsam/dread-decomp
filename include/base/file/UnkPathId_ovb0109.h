#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "types.h"

// A file-path id, either copied or built from a string out of line (fn_710001a270). The union keeps the
// id's construction and release in the constructors and destructor written here.
struct UnkPathId_ovb0109 {
    union {
        base::global::CFilePathStrId id;
    };

    UnkPathId_ovb0109(const base::global::CFilePathStrId& other) : id(other) {}
    explicit UnkPathId_ovb0109(const base::global::CRntString& str) { fn_710001a270(&id, str, true); }
    ~UnkPathId_ovb0109() { id.~CFilePathStrId(); }
};
