// UnkTU1734: a state's entry that notes whether the named mode is "INGAME", starts the ingame music, fades the
// screen and asks its state machine for the state that fits the mode flags.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/UnkOneVector3.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMusicMode.h"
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

    bool WantsState1() const { return field_0xb8 && field_0xba; }
    bool WantsState3() const { return field_0xb8 && field_0xbb; }
};

struct UnkIngameState_lb913b4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(u32 previous_id);  // entered
    virtual void vf_0x18(u32 next_id);      // left

    void* machine;
    u32 id;
};

static const u32 kNoState_lb913b4 = 4;

struct UnkIngameMachine_lb913b4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkIngameState_lb913b4* from, UnkIngameState_lb913b4* to);  // after entering
    virtual void vf_0x28(UnkIngameState_lb913b4* from, UnkIngameState_lb913b4* to);  // after leaving

    void* owner;
    UnkIngameState_lb913b4* current;
    UnkIngameState_lb913b4* previous;
    base::UnkCountedArray<UnkIngameState_lb913b4*, 16> states;
    u32 requested;  // 0xa4
    bool locked;    // 0xa8

    // Leaves the current state for the one with `id`, unless it is current already.
    void ChangeTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkIngameState_lb913b4* next = base::FindState(states, id);
        if (!next)
            return;
        if (current) {
            current->vf_0x18(id);
            vf_0x28(current, next);
        }
        previous = current;
        current = next;
        next->vf_0x10(previous ? previous->id : kNoState_lb913b4);
        vf_0x20(previous, next);
    }

    // Asks for the state with `id` and, unless the machine is locked, enters it now.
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

static inline UnkVec_710048a194* Position_lb913b4(const base::math::CVector3D& v) {
    return reinterpret_cast<UnkVec_710048a194*>(const_cast<base::math::CVector3D*>(&v));
}

static inline UnkMgr_0xf18* MusicManager_lb913b4() {
    if (!g_unk_71726bc560) {
        void* block = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(block);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(block);
    }
    return g_unk_71726bc560;
}

void fn_7100b913b4(UnkIngameEntry_lb913b4* self, const base::global::CRntString* mode_name) {
    fn_71011867ec(reinterpret_cast<char*>(self));
    self->field_0x552 = false;
    if (!g_unk_7101d47340) {
        UnkSoundHolder* holder = static_cast<UnkSoundHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(holder);
        g_unk_7101d47340 = holder;
    }
    base::global::CStrId("Ingame", true);
    self->is_ingame = CRntString_EqualsCString(mode_name, "INGAME");
    fn_71011b3768(g_unk_717271e8f8);
    UnkGameManager* manager = g_unk_7101d47310;
    if (self->is_ingame) {
        UnkMgr_0xf18* music = MusicManager_lb913b4();
        UnkMusicMode mode;
        mode.kind = 6;
        fn_7100fd90d8(-1.0f, -1.0f, music, &g_unk_7172769cc0, 7, &mode, 0, 0, nullptr);
        const UnkModeView_lb913b4* modes = Modes_lb913b4();
        if (modes->WantsState1()) {
            fn_7101053850(manager->field_0x1040, Position_lb913b4(g_unk_710164779c), 1, 0.0f, 1.0f);
            fn_7101053c14(manager->field_0x1040, 1.0f, 0.5f, &g_unk_710164779c, 1.0f);
        } else {
            fn_7101053850(manager->field_0x1040, Position_lb913b4(g_vector3d_one), 1, 0.0f, 1.0f);
            fn_7101053c14(manager->field_0x1040, 1.0f, 0.5f, &g_vector3d_one, 1.0f);
        }
    } else {
        fn_7101053850(manager->field_0x1040, Position_lb913b4(g_unk_710164779c), 1, 0.0f, 1.0f);
        fn_7101053c14(manager->field_0x1040, 0.5f, 0.3f, &g_unk_710164779c, 1.0f);
    }
    const UnkModeView_lb913b4* modes = Modes_lb913b4();
    if (!modes->field_0xb8)
        return;
    self->field_0x551 = modes->field_0xb9;
    if (modes->WantsState1())
        self->machine.Request(1);
    else if (modes->WantsState3())
        self->machine.Request(3);
    else
        self->machine.Request(2);
}
