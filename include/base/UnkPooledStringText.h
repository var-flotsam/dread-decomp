#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPooledStrId.h"
#include "types.h"

// The text of a string: reading it bumps the data's use count.
inline const char* UnkPooledStringText(const base::UnkPooledString& string) {
    ++string.data->reads;
    return string.data->string.data ? string.data->string.data : "";
}
