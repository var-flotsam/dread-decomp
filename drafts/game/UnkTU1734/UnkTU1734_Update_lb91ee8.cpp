// Unit 1734 (tools/tu_map.py): a menu's highlight step. When the highlight is on and not yet applied, it fades
// the effect player and the music over 1.5 seconds; when it is off, it plays the current state's sound, tints
// the effect player, tells the main menu and moves the menu's state machine back to state 0.
// Names and layouts are placeholders.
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

struct UnkMachine_lb91ee8;

struct UnkState_lb91ee8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void OnEnter(s32 previous);
    virtual void OnExit(s32 next);

    UnkMachine_lb91ee8* machine;
    u32 id;
    u8 pad_0x14[0x30 - 0x14];
    void* sound_owner;
};
static_assert(__builtin_offsetof(UnkState_lb91ee8, sound_owner) == 0x30, "layout");

struct UnkMachine_lb91ee8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkState_lb91ee8* previous, UnkState_lb91ee8* next);
    virtual void OnExited(UnkState_lb91ee8* current, UnkState_lb91ee8* next);

    void* owner;
    UnkState_lb91ee8* current;
    UnkState_lb91ee8* previous;
    u32 count;
    u32 states[0x20];  // UnkState_lb91ee8* entries, 4-byte aligned
    u32 pending;
    bool busy;
    u8 pad_0xa9[0xb0 - 0xa9];

    UnkState_lb91ee8** States() { return reinterpret_cast<UnkState_lb91ee8**>(states); }

    bool Find(u32 id, UnkState_lb91ee8*& out) {
        UnkState_lb91ee8** p = States();
        UnkState_lb91ee8** end = p + count;
        while (p != end && (*p)->id != id)
            ++p;
        if (p == end)
            return false;
        out = *p;
        return out != nullptr;
    }

    void SwitchTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkState_lb91ee8* next;
        if (!Find(id, next))
            return;
        if (current) {
            current->OnExit(id);
            OnExited(current, next);
        }
        previous = current;
        current = next;
        next->OnEnter(previous ? previous->id : 4);
        OnEntered(previous, next);
    }

    void Request(u32 id) {
        pending = id;
        if (busy)
            return;
        SwitchTo(id);
        pending = 4;
    }
};
static_assert(sizeof(UnkMachine_lb91ee8) == 0xb0, "layout");

struct UnkMenu_lb91ee8 {
    u8 pad_0x0[0x50];
    UnkMachine_lb91ee8 machine;
    u8 pad_0x100[0x550 - 0x100];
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
        UnkVec_710048a194 origin;
        origin.xy = 0;
        origin.z = 0;
        fn_7101053850(effects, &origin, 0, 1.5f, 1.0f);
        void* music = g_unk_71726bc560;
        if (!music) {
            music = AllocateObject(0xf18, 0x3f);
            fn_7100fd3804(music);
            g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
        }
        fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(music), UnkMask(2), UnkMaskOf<UnkMusicMaskTag>::All(), 1.5f);
        self->applied = true;
        return;
    }
    fn_7100fc9d78(g_unk_717275c380, &g_unk_71729f0180, self->machine.current->sound_owner);
    void* effects = g_unk_7101d47310->field_0x1040;
    const base::math::CVector3D* origin = &g_unk_710164779c;
    fn_7101053850(effects, reinterpret_cast<UnkVec_710048a194*>(const_cast<base::math::CVector3D*>(origin)), 1,
                  0.3f, 1.0f);
    fn_7101053c14(effects, 0.3f, 0.3f, origin, 1.0f);
    base::reflection::ReflectedObject* menu = fn_7100e033a8(g_unk_7101d47310);
    if (menu)
        menu = fn_710009d50c(menu->refl_GetDynamicClass(), fn_7100b34230()) ? menu : nullptr;
    fn_7100b35704(menu, 0xc, true);
    self->machine.Request(0);
}
