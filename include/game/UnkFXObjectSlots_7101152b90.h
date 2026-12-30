#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFXObject_7101152b90.h"
#include "types.h"

// Slots 0xe0 and 0xe8 of what fn_7101152b90 returns. UnkSclawkPart (game/UnkSclawkAIComponent.h),
// UnkAcidBlobPart_ovb0135 (game/UnkAcidBlobPart_ovb0135.h), UnkFxObject_ovb0041 (game/UnkFxObject_ovb0041.h) and
// UnkSwitchObject (game/UnkSwitchObject.h) are other views of the object.
inline void CallSlot0xe0(UnkFXObject_7101152b90* object, u32 a, f32* b, u32 c) {
    typedef void (*Slot)(UnkFXObject_7101152b90*, u32, f32*, u32);
    (*reinterpret_cast<Slot**>(object))[0xe0 / 8](object, a, b, c);
}
inline void CallSlot0xe8(UnkFXObject_7101152b90* object, u64 a, u32 b, f32* c, u32 d) {
    typedef void (*Slot)(UnkFXObject_7101152b90*, u64, u32, f32*, u32);
    (*reinterpret_cast<Slot**>(object))[0xe8 / 8](object, a, b, c, d);
}
