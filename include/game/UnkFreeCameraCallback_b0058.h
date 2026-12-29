#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

// What the array at +0x1d8 of CFreeCameraCtrl and CPhotoModeCameraCtrl points to.
struct UnkFreeCameraCallback_b0058 {
    void* context;
    void (*fn)(void* context);
};
