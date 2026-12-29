#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

// What the camera controllers' array at +0x1d8 points to (fn_71009cb3e0, game/CPhotoModeCameraCtrl.h).
struct UnkFreeCameraCallback_b0058 {
    void* context;
    void (*fn)(void* context);
};
