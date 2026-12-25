// The CSamusAirMovementState::CParams unit: refreshes the air state's cached flags (ignore-jump track, rising,
// height, double jump owned, shinespark ready) from the owner, its movement and its config.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityLayout.h"
#include "game/CAbilityShinespark.h"
#include "game/CInventoryComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "reflected/CCharClassIgnoreJumpTrack.h"
#include "types.h"

struct UnkAirState_l989278;

// As src/lifted/lifted_098.cpp defines it.
u32 fn_710098b734(char* p0);

struct UnkAirOwner_l98908c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x270 - 0x228];
    UnkInventory* inventory;  // 0x270
    u8 pad_0x278[0x2e0 - 0x278];
    UnkAbilitySet* abilities;  // 0x2e0
};

struct UnkAirMovement_l98908c {
    u8 pad_0x0[0x1dc];
    f32 speed_y;  // 0x1dc
    u8 pad_0x1e0[0x200 - 0x1e0];
    f32 field_0x200;
};

struct UnkAirConfig_l98908c {
    u8 pad_0x0[0x98];
    f32 field_0x98;
    f32 field_0x9c;
    u8 pad_0xa0[0xc0 - 0xa0];
    f32 field_0xc0;
};

struct UnkAirParams_l98908c {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkAirOwner_l98908c* owner;        // 0x30
    UnkAirMovement_l98908c* movement;  // 0x38
    UnkAirConfig_l98908c* config;      // 0x40
    u8 pad_0x48[0x190 - 0x48];
    f32 field_0x190;
    u8 pad_0x194[0x19c - 0x194];
    s32 field_0x19c;
    u8 pad_0x1a0[0x211 - 0x1a0];
    bool no_ignore_jump;      // 0x211
    bool buffer_input;        // 0x212
    bool rising;              // 0x213
    bool field_0x214;
    bool field_0x215;
    bool field_0x216;
    bool field_0x217;
    bool has_double_jump;     // 0x218
    bool shinespark_ready;    // 0x219
};
static_assert(__builtin_offsetof(UnkAirParams_l98908c, shinespark_ready) == 0x219, "layout");

struct UnkAirGame_l98908c {
    u8 pad_0x0[0x430];
    bool field_0x430;
};

// An item's qualified id, built on first use.
static inline const CGameBBPropID& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

void fn_710098908c(UnkAirState_l989278* state) {
    UnkAirParams_l98908c* self = reinterpret_cast<UnkAirParams_l98908c*>(state);
    UnkTrackQuery query = {fn_7100d0dbe8(), nullptr, -1.0f};
    UnkAirOwner_l98908c* owner = self->owner;
    CCharClassIgnoreJumpTrack* track = nullptr;
    if (owner && owner->animation) {
        fn_710117b08c(owner->animation, &query);
        track = static_cast<CCharClassIgnoreJumpTrack*>(query.result);
    }
    self->no_ignore_jump = track == nullptr;
    self->buffer_input = track ? track->bBufferInput : false;

    UnkAirMovement_l98908c* movement = self->movement;
    self->rising = movement->speed_y > 0.0f;
    self->field_0x214 = movement->field_0x200 <= self->config->field_0xc0;
    self->field_0x215 = fn_710098b734(reinterpret_cast<char*>(self)) & 1;

    UnkAirConfig_l98908c* config = self->config;
    f32 value = self->field_0x190;
    self->field_0x216 = value < config->field_0x98;
    self->field_0x217 = value < config->field_0x9c;

    bool has_double_jump = false;
    if (self->field_0x19c == 0 && !reinterpret_cast<UnkAirGame_l98908c*>(g_unk_7101d47310)->field_0x430)
        has_double_jump = fn_71011428bc(self->owner->inventory, ItemId(g_unk_717275a898));  // ITEM_DOUBLE_JUMP
    self->has_double_jump = has_double_jump;

    CAbility* ability = reinterpret_cast<CAbility*>(fn_71003012f8(self->owner->abilities, fn_7100327d14()));
    CAbility* shinespark = fn_710009d50c(ability->GetClass(), fn_71003255a4()) ? ability : nullptr;
    self->shinespark_ready = shinespark->Virtual<bool>(0xa8);
}
