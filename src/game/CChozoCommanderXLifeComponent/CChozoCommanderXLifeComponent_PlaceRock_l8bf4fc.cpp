// CChozoCommanderXLifeComponent's unit: on entering state 2, unregisters or registers the component, sends the owner's
// and the player's animations an action and places the "ev_commanderx_rock01" actor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

void fn_71008c0268();
extern __attribute__((visibility("hidden"))) char g_unk_71727302a0[];

// A listener on an animation: the callback with its context, and the weak handle of what it listens to.
struct UnkCommanderXAnimLink_l8bf4fc {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
    UnkWeakRef ref;  // 0x18

    // Stops listening to the animation the handle points at, and drops the handle.
    void Detach() {
        if (WeakHandle* h = ref.handle) {
            if (UnkWeakTarget* target = h->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    // Listens to `animation` instead.
    void Attach(UnkWeakTarget* animation) {
        Detach();
        fn_7100316018(animation, &ref);
        fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
    }
};

struct UnkCommanderXPosition_l8bf4fc {
    u32 x;
    u32 y;
    u32 z;
};

struct UnkCommanderXActor_l8bf4fc {
    void** vtable;
    u8 pad_0x8[0x30];
    u8 transform[0xc];  // 0x38
    u32 x;              // 0x44
    u8 pad_0x48[0xc];
    u32 y;  // 0x54
    u8 pad_0x58[0xc];
    u32 z;  // 0x64
    u8 pad_0x68[0x1d8 - 0x68];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x220 - 0x1e0];
    UnkWeakTarget* animation;  // 0x220
    u8 pad_0x228[0x3b0 - 0x228];
    bool field_0x3b0;

    UnkCommanderXPosition_l8bf4fc Position() const { return {x, y, z}; }
    void SetPosition(const UnkCommanderXPosition_l8bf4fc& position) {
        x = position.x;
        y = position.y;
        z = position.z;
    }
    void vf_0x118(void* matrix, const u32* flags) {
        reinterpret_cast<void (*)(UnkCommanderXActor_l8bf4fc*, void*, const u32*)>(vtable[0x118 / 8])(this, matrix,
                                                                                                    flags);
    }
};
static_assert(__builtin_offsetof(UnkCommanderXActor_l8bf4fc, field_0x3b0) == 0x3b0, "layout");

struct UnkCommanderXLife_l8bf4fc {
    u8 pad_0x0[0x30];
    UnkCommanderXActor_l8bf4fc* owner;  // 0x30
    u8 pad_0x38[0x210];
    UnkCommanderXAnimLink_l8bf4fc link;  // 0x248
};
static_assert(__builtin_offsetof(UnkCommanderXLife_l8bf4fc, link.ref) == 0x260, "layout");

// The actor named `id`, looked up with the flags `value`.
static inline UnkCommanderXActor_l8bf4fc* FindActor(UnkGameManager* manager, const CStrId& id, u32 value) {
    u64 key = id.data->Key();
    alignas(8) u32 flags = value;
    return reinterpret_cast<UnkCommanderXActor_l8bf4fc*>(fn_7100debbc8(manager, &key, &flags));
}

void fn_71008bf4fc(UnkCommanderXLife_l8bf4fc* self, s32 previous, s32 state) {
    if (state != 2)
        return;
    fn_7101199818(g_unk_7101d47330, self);
    if (UnkWeakTarget* animation = self->owner->animation) {
        UnkSendAction(animation, 0x87987b4938241bde, 0xf4061ff25a2163d6, 2, base::global::timeline::AllLayers().bits);
        self->link.context = self;
        self->link.callback = fn_71008c0268;
        self->link.Attach(animation);
    }

    if (auto* player = reinterpret_cast<UnkCommanderXActor_l8bf4fc*>(fn_7100dec788(g_unk_7101d47310))) {
        if (player->input)
            fn_7100872460(player->input, true, false, g_unk_71727302a0);
        if (UnkWeakTarget* animation = player->animation)
            UnkSendAction(animation, 0x53ec1c21635fc6d7, 0xf4061ff25a2163d6, 2,
                          base::global::timeline::AllLayers().bits);
    }

    static CStrId s_rock("ev_commanderx_rock01", true);
    if (UnkCommanderXActor_l8bf4fc* rock = FindActor(g_unk_7101d47310, s_rock, g_unk_71727bebb8)) {
        rock->SetPosition(self->owner->Position());
        u32 flags = 1;
        rock->vf_0x118(rock->transform, &flags);
        rock->field_0x3b0 = true;
        fn_7100232864(reinterpret_cast<UnkEntityState*>(rock), true);
        if (UnkWeakTarget* animation = rock->animation)
            UnkSendAction(animation, 0x0582ae157e30b675, 0xf4061ff25a2163d6, 0,
                          base::global::timeline::AllLayers().bits);
    }
}
