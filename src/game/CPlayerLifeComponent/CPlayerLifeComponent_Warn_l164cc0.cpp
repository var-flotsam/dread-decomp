// CPlayerLifeComponent (unit 2716): the low-life warning on the owner's timeline. Without the hyper suit, and
// unless the owner's grab component says otherwise, life of 50 or less plays one of two keys (25 is the limit
// between them) and stops the other; in every other case both stop.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CGrabComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CPlayerLifeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

extern const u64 g_unk_710164d068;  // the key of life at 50 or less
extern const u64 g_unk_710164d070;  // the key of life at 25 or less

// The part of the player's life component this function reads.
struct UnkPlayerLifeView_l164cc0 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1c];
    f32 life;  // 0x54
};

static inline const CGameBBPropID& HyperSuitId() {
    CGameBBPropID& id = ItemQualifiedId(g_unk_717275a418);
    if (id.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&id, ItemSource(g_unk_717275a418), base::global::CStrId::Empty());
    return id;
}

static inline void StopWarnings(UnkPlayerLifeView_l164cc0* self) {
    fn_7100d7c94c(self->owner, &g_unk_710164d068);
    fn_7100d7c94c(self->owner, &g_unk_710164d070);
}

void fn_7101164cc0(UnkPlayerLife_ovb0049* component) {
    UnkPlayerLifeView_l164cc0* self = reinterpret_cast<UnkPlayerLifeView_l164cc0*>(component);
    bool warns = false;
    if (UnkInventory* inventory = static_cast<UnkInventory*>(fn_7100df55e4(g_unk_7101d47310)))
        warns = !fn_71011428bc(inventory, HyperSuitId());
    if (void* grab = self->owner->field_0x260)
        warns &= !fn_710113d83c(grab);
    if (!warns) {
        StopWarnings(self);
    } else if (self->life <= 50.0f) {
        if (self->life <= 25.0f) {
            fn_7100d7c94c(self->owner, &g_unk_710164d068);
            fn_7100d7c828(self->owner, &g_unk_710164d070, false);
        } else {
            fn_7100d7c94c(self->owner, &g_unk_710164d070);
            fn_7100d7c828(self->owner, &g_unk_710164d068, false);
        }
    } else {
        StopWarnings(self);
    }
}
