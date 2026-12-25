// CFootstepPlatformComponent's unit (tools/tu_map.py unit 1255): an event handler. Nothing happens
// while the player's ghost aura (fn_7100308c74) is in states 3-6, its shinespark (fn_7100327d14) is
// charged (state 4), or its movement stands on something (as fn_71007e8744 tests it). Otherwise, when
// the sender is one of the two unit statics, sets the flag at +0xd0, else runs fn_71007e8374.
// Returns 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityShinespark.h"
#include "game/CFootstepPlatformComponent.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkFootstepStatic_b45a2.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkPlayer;
struct UnkAbility;
struct UnkAbilitySet;
struct UnkFootstepMode;

struct UnkStepMode_ovb0138 {
    u8 pad_0x0[0x10];
    u32 kind;
};

struct UnkStepMovement_ovb0138 {
    u8 pad_0x0[0x2d08];
    UnkStepMode_ovb0138* mode;
    u8 pad_0x2d10[0x8];
    u32 count;
    UnkStepMode_ovb0138* modes[1];
} __attribute__((packed));

struct UnkStepPlayer_ovb0138 {
    u8 pad_0x0[0x208];
    UnkStepMovement_ovb0138* movement;
    u8 pad_0x210[0x2e0 - 0x210];
    UnkAbilitySet* abilities;
};

struct UnkStepShinesparkState_ovb0138 {
    u8 pad_0x0[0x10];
    s32 state;
};

struct UnkStepShinespark_ovb0138 : ReflectedObject {
    u8 pad[0x6b0 - sizeof(ReflectedObject)];
    UnkStepShinesparkState_ovb0138* charge;
};

struct UnkStepSenderObject_ovb0138 {
    u8 pad_0x0[0x18];
    u64 id;
};

struct UnkStepSender_ovb0138 {
    u8 pad_0x0[0x10];
    UnkStepSenderObject_ovb0138* object;
};

struct UnkStepEvent_ovb0138 {
    u8 pad_0x0[0x18];
    UnkStepSender_ovb0138* sender;
};

struct UnkFootstepPlatform_ovb0138 {
    u8 pad_0x0[0xd0];
    bool stepped;
};

void fn_71007e8374(UnkFootstepPlatform_ovb0138* self);

static inline UnkStepPlayer_ovb0138* Player() {
    return reinterpret_cast<UnkStepPlayer_ovb0138*>(fn_7100dec788(g_unk_7101d47310));
}

static inline ReflectedObject* PlayerAbility(const base::global::CStrId& (*id)()) {
    if (!Player()->abilities)
        return nullptr;
    UnkAbilitySet* abilities = Player()->abilities;
    return reinterpret_cast<ReflectedObject*>(fn_71003012f8(abilities, id()));
}

// The mode of the given kind (as fn_71007e8744 in CFootstepPlatformComponent.cpp finds it).
static inline UnkStepMode_ovb0138* FindMode(UnkStepMovement_ovb0138* movement, u32 kind) {
    UnkStepMode_ovb0138** it = movement->modes;
    u64 size = (u64)movement->count << 3;
    // the byte size, not the count, is tested for zero and counted down to zero
    asm("" : "+r"(size));
    if (size != 0) {
        do {
            UnkStepMode_ovb0138* mode = *it;
            if (mode->kind == kind)
                return mode;
            ++it;
            size -= 8;
        } while (size != 0);
    }
    return nullptr;
}

u32 fn_71007e81a0(UnkFootstepPlatform_ovb0138* self, UnkStepEvent_ovb0138* event) {
    ReflectedObject* aura = PlayerAbility(fn_7100308c74);
    if (aura && fn_710009d50c(aura->refl_GetDynamicClass(), fn_7100306914())) {
        if (fn_7100309568(reinterpret_cast<UnkAbility*>(aura)) - 3 < 4)
            return 0;
    }
    ReflectedObject* spark = PlayerAbility(fn_7100327d14);
    if (spark && fn_710009d50c(spark->refl_GetDynamicClass(), fn_71003255a4())) {
        UnkStepShinesparkState_ovb0138* charge = static_cast<UnkStepShinespark_ovb0138*>(spark)->charge;
        if (charge && charge->state == 4)
            return 0;
    }
    if (UnkStepMovement_ovb0138* movement = Player()->movement) {
        u32 kind = fn_71009a60fc();
        if (kind <= 14) {
            UnkStepMode_ovb0138* mode = FindMode(movement, kind);
            if (mode && movement->mode == mode && fn_71009ae798(reinterpret_cast<UnkFootstepMode*>(mode)))
                return 0;
        }
        if (fn_71009e12d0(movement))
            return 0;
    }
    u64 id = event->sender->object->id;
    if (g_unk_717271fae0->id == id || g_unk_717271fad8->id == id)
        self->stepped = true;
    else
        fn_71007e8374(self);
    return 0;
}
