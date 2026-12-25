#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GUI/CLabel.h"
#include "game/UnkDlgIdData_ovb0069.h"

struct UnkDlgId_ovb0069 {
    UnkDlgIdData_ovb0069* data;

    const char* Text() const {
        ++data->reads;
        return data->text ? data->text : g_empty_text;
    }
};
