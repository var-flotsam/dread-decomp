// AddButtonFromTemplateToList's unit (1734): a menu's highlight step. When the highlight is on and not yet applied, it fades
// the effect player and the music over 1.5 seconds; when it is off, it plays the current state's sound, tints
// the effect player, tells the main menu and moves the menu's state machine back to state 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBossAIComponent.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/GUI/CMainMenu.h"
#include "game/UnkGameManager.h"
#include "game/UnkMask.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2656.h"
#include "game/UnkVec_710048a194.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

// The menu's states carry the object their sound is played for.
struct UnkState_lb91ee8 : base::UnkUpdatedState {
    u8 pad_0x14[0x1c];
    void* sound_owner;  // 0x30
};
static_assert(__builtin_offsetof(UnkState_lb91ee8, sound_owner) == 0x30, "layout");

struct UnkMachine_lb91ee8 : base::UnkUpdatedStateMachine<base::UnkUpdatedState, 3, 4> {
    // Asks for a state and switches to it now, unless an update is running.
    void RequestState(u32 id) {
        pending = id;
        if (!busy)
            ApplyPending();
    }
};

// The music manager, created on first use.
static inline UnkMusicMgr_b0019* MusicManager() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return static_cast<UnkMusicMgr_b0019*>(manager);
}

struct UnkMenu_lb91ee8 {
    u8 pad_0x0[0x50];
    UnkMachine_lb91ee8 machine;
    u8 pad_0x100[0x450];
    bool highlighted;
    u8 pad_0x551;
    bool applied;
};
static_assert(__builtin_offsetof(UnkMenu_lb91ee8, machine.pending) == 0xf4, "layout");
static_assert(__builtin_offsetof(UnkMenu_lb91ee8, applied) == 0x552, "layout");

void fn_7100b91ee8(UnkMenu_lb91ee8* self) {
    if (self->highlighted) {
        if (self->applied)
            return;
        void* effects = g_unk_7101d47310->field_0x1040;
        UnkVec_710048a194 black;
        black.xy = 0;
        black.z = 0;
        fn_7101053850(effects, &black, false, 1.5f, 1.0f);
        fn_7100fd7b44(MusicManager(), UnkMask(2), UnkMaskOf<UnkMusicMaskTag>::All(), 1.5f);
        self->applied = true;
        return;
    }
    fn_7100fc9d78(g_unk_717275c380, &g_unk_71729f0180, static_cast<UnkState_lb91ee8*>(self->machine.current)->sound_owner);
    void* effects = g_unk_7101d47310->field_0x1040;
    const base::math::CVector3D* origin = &g_unk_710164779c;
    fn_7101053850(effects, reinterpret_cast<UnkVec_710048a194*>(const_cast<base::math::CVector3D*>(origin)), true,
                  0.3f, 1.0f);
    fn_7101053c14(effects, 0.3f, 0.3f, origin, 1.0f);
    base::reflection::ReflectedObject* menu = fn_7100e033a8(g_unk_7101d47310);
    if (menu)
        menu = fn_710009d50c(menu->refl_GetDynamicClass(), fn_7100b34230()) ? menu : nullptr;
    fn_7100b35704(menu, 0xc, true);
    self->machine.RequestState(0);
}
