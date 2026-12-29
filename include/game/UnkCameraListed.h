#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

// The object the camera component's list holds, called when it is added (slots 0x48 and 0x40) and removed (slot
// 0x48).
struct UnkCameraListed {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
};
