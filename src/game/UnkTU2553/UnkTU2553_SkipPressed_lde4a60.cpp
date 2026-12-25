// Unit 2553 (CGameManager::CTunableGameManager): whether the in-game mode is running and one of four
// buttons is pressed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2726.h"
#include "game/UnkTU2730.h"
#include "game/nn/time.h"
#include "types.h"

struct UnkMode_e4a60 {
    void* field_0x0;
    base::global::CRntString name;
    bool field_0x38;
    u8 pad_0x39[2];
    bool field_0x3b;
};
static_assert(__builtin_offsetof(UnkMode_e4a60, field_0x38) == 0x38, "UnkMode_e4a60 placeholder layout");

struct UnkInput_e4a60 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual bool IsActive();
    virtual bool IsPressed(u32 button, u32 mask);
};

static inline UnkSoundHolder* SoundHolder_e4a60() {
    UnkSoundHolder* holder = g_unk_7101d47340;
    if (!holder) {
        holder = static_cast<UnkSoundHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(holder);
        g_unk_7101d47340 = holder;
    }
    return holder;
}

bool fn_7100de4a60() {
    auto* mode = static_cast<UnkMode_e4a60*>(g_unk_7101d47310->field_0x498);
    if (!mode || !CRntString_EqualsCString(&mode->name, "INGAME") || !mode->field_0x38 || mode->field_0x3b)
        return false;
    if (fn_7101196fd8(g_unk_7101d47330) || !fn_710118a8d0(reinterpret_cast<UnkPlacedObj*>(mode)))
        return false;
    auto* input = *reinterpret_cast<UnkInput_e4a60**>(SoundHolder_e4a60());
    if (!input || !input->IsActive())
        return false;
    if (!input->IsPressed(0x20, 0xfd) && !input->IsPressed(0x10, 0xfd) && !input->IsPressed(0x40, 0xfd) &&
        !input->IsPressed(0x80, 0xfd))
        return false;
    return true;
}
