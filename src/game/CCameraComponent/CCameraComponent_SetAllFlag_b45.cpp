// CCameraComponent's unit (tools/tu_map.py): sets the flag at +0x98 of every entry of the list at
// +0x80. The flag is written as a plain byte, so the list's array and count are read again after each
// store, as in the original.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCameraComponent.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

struct UnkCameraEntry_b45a3 {
    u8 pad_0x0[0x98];
    u8 field_0x98;
};

static inline void SetFlag(CCameraCtrl* entry, bool value) {
    reinterpret_cast<UnkCameraEntry_b45a3*>(entry)->field_0x98 = value;
}

void fn_71010e380c(CCameraComponent* self, bool value) {
    auto& list = self->ctrls;
    for (CCameraCtrl** it = list.values; it != list.values + list.count; ++it)
        SetFlag(*it, value);
}
