// Unit 811 (CEmmyAIComponent hint): whether the EMMI senses the player this frame (moving, making noise or
// busy) within `radius` of the owner; stamps the time it did, or clears the stamp when the player hid.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/CMeleeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkPlayerPart_b62a3.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU39.h"
#include "game/UnkVec3Bits.h"
#include "types.h"

struct UnkPlayerMovementCache;

struct UnkPlayerPart2_b62a3;
bool fn_710083eb28(UnkPlayerPart_b62a3*);
bool fn_7100300cf4(UnkPlayerPart2_b62a3*);

// A circle around a point.
struct UnkCircle_l54a798 : UnkLavaDropsShape_A2_b71 {
    UnkCircle_l54a798(const UnkVec3Bits& center, f32 radius) : UnkLavaDropsShape_A2_b71(&center, radius) {}
};

struct UnkFrameTime_l54a798 {
    u8 pad_0x0[0x2c];
    f32 now;  // 0x2c
};

struct UnkPlayerMovement_l54a798 {
    u8 pad_0x0[0xf9];
    bool alertsOnMove;  // 0xf9
};

struct UnkMorphState_l54a798 {
    u8 pad_0x0[0x58];
    f32 time;  // 0x58
};

struct UnkSensedPlayer_l54a798 {
    u8 pad_0x0[0x200];
    UnkPlayerMovement_l54a798* movement;  // 0x200
    void* field_0x208;
    u8 pad_0x210[0x10];
    UnkAnimationComponent* charClass;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkPlayerPart_b62a3* field_0x2a8;
    u8 pad_0x2b0[0x30];
    UnkPlayerPart2_b62a3* field_0x2e0;
    u8 pad_0x2e8[0x10];
    UnkMeleeComponent* melee;  // 0x2f8
};

f32 fn_7100d7be34(void* player);
UnkMorphState_l54a798* fn_710054aae8(UnkSensedPlayer_l54a798* player);

struct UnkSenseContext_l54a798 {
    u8 pad_0x0[0x602];
    bool ignoreHiding;  // 0x602
};

struct UnkSenseState_l54a798 {
    bool shown;  // 0x0
    u8 pad_0x1[0xb];
    bool enabled;  // 0xc
    u8 pad_0xd[0x3];
    f32 lastSensed;  // 0x10

    void Forget() { lastSensed = -3.40282347e38f; }
};

struct UnkEmmyAI_l54a798 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x14c14 - 0x38];
    UnkSenseState_l54a798 sense;  // 0x14c14
    u8 pad_0x14c28[0x29350 - 0x14c28];
    u8 cooldown[0x29ee0 - 0x29350];  // 0x29350, a timer
    UnkSenseContext_l54a798* context;  // 0x29ee0
};
static_assert(__builtin_offsetof(UnkEmmyAI_l54a798, sense) == 0x14c14, "UnkEmmyAI_l54a798 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54a798, context) == 0x29ee0, "UnkEmmyAI_l54a798 layout");

// Whether the player's fire component has just shot (its time since the last shot is 0).
static inline bool IsMorphOver(UnkSensedPlayer_l54a798* player) {
    UnkMorphState_l54a798* morph = fn_710054aae8(player);
    return morph && morph->time <= 0.0f;
}

// Whether a part of the player is busy with something the EMMI notices.
static inline bool IsPartBusy(UnkPlayerPart_b62a3* part) {
    return part->field_0x178 || fn_710083eb28(part) || fn_7100df59a8(g_unk_7101d47310);
}

// Whether the player moves fast enough or makes noise.
static inline bool IsAudible(UnkSensedPlayer_l54a798* player, UnkPlayerMovement_l54a798* movement, void* current) {
    f32 threshold = player == current ? 0.1f : 50.0f;
    if (fn_7100d7be34(player) > threshold) {
        if (movement->alertsOnMove && player->field_0x208 &&
            !fn_71009e75e8(static_cast<UnkFlagged*>(player->field_0x208))) {
            if (player->field_0x208)
                fn_71009e6434(static_cast<UnkHelper*>(player->field_0x208));
        }
        return true;
    }
    UnkAnimationComponent* charClass = player->charClass;
    return charClass && fn_710117b348(charClass, fn_7100c3d378());
}

// The body the EMMI's target moves with, if it has one.
static inline void* GetTargetBody(UnkActor* owner) {
    auto* target = reinterpret_cast<UnkSensedPlayer_l54a798*>(fn_7100d7c990(owner));
    if (target && target->movement)
        return fn_71010d7a6c(reinterpret_cast<UnkPlayerMovementCache*>(target->movement));
    return nullptr;
}

static inline UnkVec3Bits GetPosition(UnkActor* actor) {
    return UnkVec3Bits::CopyBits(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// Whether a circle of `radius` around the actor touches the body.
static inline bool IsBodyWithin(UnkActor* actor, f32 radius, void* body) {
    UnkCircle_l54a798 circle(GetPosition(actor), radius);
    return fn_7100d57ca0(&circle, circle.body, body, nullptr, 0);
}

bool fn_710054a798(UnkEmmyAI_l54a798* self, f32 radius) {
    if (!self->sense.enabled || !self->sense.shown)
        return false;
    if (fn_710002fb70(self->cooldown))
        return false;
    UnkAnimationComponent* charClass = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (!charClass || fn_710117b348(charClass, fn_7100c78d04()))
        return false;

    auto* player = reinterpret_cast<UnkSensedPlayer_l54a798*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return false;
    UnkPlayerMovement_l54a798* movement = player->movement;

    bool hiding = !self->context->ignoreHiding && fn_7100df5740(g_unk_7101d47310);
    void* current = fn_7100defcd4(g_unk_7101d47310);
    bool sensed = !hiding && IsAudible(player, movement, current);
    if (!sensed) {
        // Whether the player is busy with something the EMMI notices.
        sensed = (player->melee && fn_710092b604(player->melee)) ||
                 (player == reinterpret_cast<UnkSensedPlayer_l54a798*>(fn_7100defcd4(g_unk_7101d47310)) &&
                  IsMorphOver(player)) ||
                 (player->field_0x2a8 && IsPartBusy(player->field_0x2a8)) ||
                 (player->field_0x2e0 && fn_7100300cf4(player->field_0x2e0));
    }
    if (sensed) {
        void* body = GetTargetBody(self->owner);
        if (IsBodyWithin(self->owner, radius, body)) {
            self->sense.lastSensed = reinterpret_cast<UnkFrameTime_l54a798*>(g_unk_7101d47328)->now;
            return true;
        }
    } else if (!hiding) {
        return false;
    }
    if (hiding)
        self->sense.Forget();
    return false;
}
