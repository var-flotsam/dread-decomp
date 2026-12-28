// CTeleporterUsableComponent unit (tools/tu_map.py unit 1600): shows or hides the teleporter's dialog: player
// input off, listener hooked to the player's target, the actor's action, then the travel. Placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/UnkCloneHelpers.h"
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/CInputComponent.h"
#include "game/CTeleporterUsableComponent.h"
#include "game/CUsableComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2557.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkPlayer;
struct UnkInputComponent;

struct UnkClone_fn_710082d0ac;
using UnkTeleporterListeners = base::DeferredSet<base::DeferredCallback<u64>>;
extern template void base::refl_DeferredInvoke<UnkClone_fn_710082d0ac, u64>(UnkTeleporterListeners*, const u64*);

struct UnkLinkGroups;

void fn_7100a8f8f4();

struct UnkTeleporterShowPlayer_la8ebe8 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;
};

// A callback registered with the animation track of the player, which it refers to weakly.
struct UnkTeleporterLink_la8ebe8 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
    UnkRefPtr track;  // 0x18: the track's weak handle

    void SetCallback(void* object, void (*function)()) {
        context = object;
        callback = function;
    }

    // Unregisters from the track the link follows now.
    void Disconnect() {
        if (UnkRefObject* handle = track.ptr) {
            if (UnkWeakTarget* target = static_cast<WeakHandle*>(handle)->target)
                fn_710117b3f0(target, this);
            ResetRef(&track.ptr);
        }
    }

    // Follows `target` and registers with it.
    void Connect(UnkWeakTarget* target) {
        UnkWeakRef* ref = reinterpret_cast<UnkWeakRef*>(&track);
        fn_7100316018(target, ref);
        fn_710117b3e8(ref->handle ? ref->handle->target : nullptr, this);
    }
};

struct UnkTeleporterShow_la8ebe8 {
    u8 pad_0x0[0x30];
    void* actor;
    u8 pad_0x38[0x53c - 0x38];
    u32 kind;  // 0x53c
    CStrId scenario;  // 0x540
    u8 pad_0x548[0x10];
    CStrId field_0x558;  // 0x558
    CStrId field_0x560;  // 0x560
    UnkTeleporterLink_la8ebe8 link;  // 0x568
};

// The loading screen, created on first use.
static inline UnkLoadingScreen* LoadingScreen() {
    UnkLoadingScreen* screen = g_unk_7101d47380;
    if (!screen) {
        screen = static_cast<UnkLoadingScreen*>(AllocateObject(0x220, 0x3f));
        fn_7100e0f89c(screen);
        g_unk_7101d47380 = screen;
    }
    return screen;
}

// The id's whole string, counting the read.
static inline const CRntString& UseName(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

void fn_7100a8ebe8(UnkTeleporterShow_la8ebe8* self, bool show) {
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (player) {
        UnkTeleporterShowPlayer_la8ebe8* p = reinterpret_cast<UnkTeleporterShowPlayer_la8ebe8*>(player);
        if (p->input)
            fn_7100872460(p->input, false, false, g_unk_71727519c0);
        if (UnkWeakTarget* track = fn_71007e4924(player)) {
            self->link.SetCallback(self, fn_7100a8f8f4);
            self->link.Disconnect();
            self->link.Connect(track);
        }
    }
    if (self->actor) {
        if (UnkWeakTarget* target = fn_71007e4924(self->actor)) {
            u64 hash = GameManagerIdTable().field_0x1b40.data->Key();
            mode.id = 0;
            mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(target, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                                  &g_anim_time_ref_start, &mask);
        }
    }
    fn_7100aa2570(reinterpret_cast<UnkUsableDialog_A6_b62*>(self), show);
    if (!show)
        return;
    if (self->kind == 0)
        self->kind = 6;
    {
        u64 arg = reinterpret_cast<u64>(self);
        base::refl_DeferredInvoke<UnkClone_fn_710082d0ac, u64>(
            reinterpret_cast<UnkTeleporterListeners*>(&g_unk_7172753260), &arg);
    }
    fn_7100e10d78(LoadingScreen(), self->kind);
    UnkGameManager* gm = g_unk_7101d47310;
    const CRntString& a = UseName(self->scenario);
    const CRntString& b = UseName(self->field_0x558);
    const CRntString& c = UseName(self->field_0x560);
    fn_7100df28d0(gm, a, b, c, CStrId(g_empty_text, true), true, CRntString(g_empty_text),
                  base::global::CStrId::Empty(), 0, nullptr, 0.0f);
}
