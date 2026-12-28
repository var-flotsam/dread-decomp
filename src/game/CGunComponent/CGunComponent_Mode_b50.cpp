// CGunComponent unit (tools/tu_map.py, the name from reflection): picks mode 2 when the active weapon
// slot (+0x120, or +0x118 when the flag at +0x128 is set) holds something and the game manager's gun
// state (fn_7100df5460) is of kind 6 (for kind 7, its object at +0x20 decides), else mode 1; a new
// mode is stored at +0x134 and applied (fn_7100839b00).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CGunComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "reflected/CGunComponent.h"
#include "types.h"

struct UnkGunModeSource {
    u8 unk_0x0[0x10];
    s32 state;  // 0x10
};

struct UnkGunModeState {
    u8 unk_0x0[0x20];
    UnkGunModeSource* source;  // 0x20
    u8 unk_0x28[0x8c];
    s32 kind;  // 0xb4
};

static inline s32 GunMode(CGunComponent* self) {
    if ((self->use_primary ? self->primary_gun : self->secondary_gun) == nullptr)
        return 1;
    auto* state = static_cast<UnkGunModeState*>(fn_7100df5460(g_unk_7101d47310));
    if (state == nullptr)
        return 1;
    s32 kind = state->kind;
    if (kind == 7) {
        if (state->source == nullptr)
            return 1;
        kind = state->source->state;
    }
    return kind == 6 ? 2 : 1;
}

void fn_7100839cc8(char* self, bool flag) {
    CGunComponent* component = reinterpret_cast<CGunComponent*>(self);
    s32 mode = GunMode(component);
    if (component->mode == mode)
        return;
    component->mode = mode;
    fn_7100839b00(self, flag);
}
