// UnkTU1734: a state's entry that notes whether the named mode is "INGAME", starts the ingame music and tints the
// screen, then asks its state machine for the state that fits the mode flags. Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/UnkOneVector3.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMusicMode.h"
#include "game/UnkModeFlags.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2725.h"
#include "game/UnkTU2744.h"
#include "game/nn/time.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

__attribute__((visibility("hidden"))) extern base::global::CRntString g_unk_7172769cc0;

struct UnkModeView_lb913b4 {
    u8 pad_0x0[0xb8];
    bool field_0xb8;
    bool field_0xb9;
    bool field_0xba;
    bool field_0xbb;
};

struct UnkIngameMachine_lb913b4;

struct UnkIngameState_lb913b4 {
    void** vtable;
    UnkIngameMachine_lb913b4* machine;
    u32 id;

    void Enter(u32 previous_id) {
        reinterpret_cast<void (*)(UnkIngameState_lb913b4*, u32)>(vtable[0x10 / 8])(this, previous_id);
    }
    void Leave(u32 next_id) {
        reinterpret_cast<void (*)(UnkIngameState_lb913b4*, u32)>(vtable[0x18 / 8])(this, next_id);
    }
};

static const u32 kNoState_lb913b4 = 4;

struct UnkIngameMachine_lb913b4 {
    void** vtable;
    void* owner;
    UnkIngameState_lb913b4* current;
    UnkIngameState_lb913b4* previous;
    u32 count;
    u32 states[0x20];  // UnkIngameState_lb913b4* entries, 4-byte aligned
    UnkIngameState_lb913b4** States() { return reinterpret_cast<UnkIngameState_lb913b4**>(states); }
    u32 requested;  // 0xa4
    bool locked;    // 0xa8
    u8 pad_0xa9[0xb0 - 0xa9];

    void OnEntered(UnkIngameState_lb913b4* from, UnkIngameState_lb913b4* to) {
        reinterpret_cast<void (*)(UnkIngameMachine_lb913b4*, UnkIngameState_lb913b4*, UnkIngameState_lb913b4*)>(
            vtable[0x20 / 8])(this, from, to);
    }
    void OnLeaving(UnkIngameState_lb913b4* from, UnkIngameState_lb913b4* to) {
        reinterpret_cast<void (*)(UnkIngameMachine_lb913b4*, UnkIngameState_lb913b4*, UnkIngameState_lb913b4*)>(
            vtable[0x28 / 8])(this, from, to);
    }

    void ChangeTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkIngameState_lb913b4* next = FindStateById(States(), count, id);
        if (!next)
            return;
        if (current) {
            current->Leave(id);
            OnLeaving(current, next);
        }
        previous = current;
        current = next;
        next->Enter(previous ? previous->id : kNoState_lb913b4);
        OnEntered(previous, next);
    }

    void Request(u32 id) {
        u32& pending = requested;
        pending = id;
        if (locked)
            return;
        ChangeTo(id);
        requested = kNoState_lb913b4;
    }
};
static_assert(sizeof(UnkIngameMachine_lb913b4) == 0xb0, "layout");

struct UnkIngameEntry_lb913b4 {
    u8 pad_0x0[0x50];
    UnkIngameMachine_lb913b4 machine;  // 0x50
    u8 pad_0x100[0x550 - 0x100];
    bool is_ingame;  // 0x550
    bool field_0x551;
    bool field_0x552;
};
static_assert(__builtin_offsetof(UnkIngameEntry_lb913b4, is_ingame) == 0x550, "layout");

static inline const UnkModeView_lb913b4* Modes_lb913b4() {
    return reinterpret_cast<const UnkModeView_lb913b4*>(g_unk_71726bc570);
}

static inline UnkVec_710048a194* Position_lb913b4(const base::math::CVector3D* v) {
    return reinterpret_cast<UnkVec_710048a194*>(const_cast<base::math::CVector3D*>(v));
}

void fn_7100b913b4(UnkIngameEntry_lb913b4* self, const base::global::CRntString* mode_name) {
    fn_71011867ec(reinterpret_cast<char*>(self));
    self->field_0x552 = false;
    if (!g_unk_7101d47340) {
        UnkSoundHolder* p = static_cast<UnkSoundHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(p);
        g_unk_7101d47340 = p;
    }
    base::global::CStrId("Ingame", true);
    self->is_ingame = CRntString_EqualsCString(mode_name, "INGAME");
    fn_71011b3768(g_unk_717271e8f8);
    UnkGameManager* manager = g_unk_7101d47310;
    const base::math::CVector3D* color;
    if (self->is_ingame) {
        void* music = g_unk_71726bc560;
        if (!music) {
            music = AllocateObject(0xf18, 0x3f);
            fn_7100fd3804(music);
            g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
        }
        UnkMusicMode mode;
        mode.kind = 6;
        fn_7100fd90d8(-1.0f, -1.0f, music, &g_unk_7172769cc0, 7, &mode, 0, 0, nullptr);
        if (Modes_lb913b4()->field_0xb8 && Modes_lb913b4()->field_0xba)
            color = &g_unk_710164779c;
        else
            color = &g_vector3d_one;
        fn_7101053850(&manager->field_0x1040, Position_lb913b4(color), 1, 0.0f, 1.0f);
        fn_7101053c14(&manager->field_0x1040, color, 1.0f, 0.5f, 1.0f);
    } else {
        color = &g_unk_710164779c;
        fn_7101053850(&manager->field_0x1040, Position_lb913b4(color), 1, 0.0f, 1.0f);
        fn_7101053c14(&manager->field_0x1040, color, 0.5f, 0.3f, 1.0f);
    }
    if (!Modes_lb913b4()->field_0xb8)
        return;
    self->field_0x551 = Modes_lb913b4()->field_0xb9;
    if (Modes_lb913b4()->field_0xb8) {
        if (Modes_lb913b4()->field_0xba)
            self->machine.Request(1);
        else if (Modes_lb913b4()->field_0xbb)
            self->machine.Request(3);
        else
            self->machine.Request(2);
    } else {
        self->machine.Request(2);
    }
}
