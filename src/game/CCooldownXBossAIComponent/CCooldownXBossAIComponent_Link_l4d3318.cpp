// CCooldownXBossAIComponent unit: while the component is active, links its two lazily resolved targets and
// clears a flag on the first one's component; hooks a callback up to the picked object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCutsceneComponent.h"
#include "game/CGameLink.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkModeFlags.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU437.h"
#include "types.h"

struct CEntity;

void fn_71004d57e8();

struct UnkCooldownState_l4d3318 {
    u8 pad_0x0[0x503];
    bool field_0x503;  // 0x503
};

struct UnkCooldownObject_l4d3318 {
    u8 pad_0x0[0x200];
    UnkCooldownState_l4d3318* state;  // 0x200
};

// The target of a link resolved from its path on first use (state 1 becomes 2).
static inline CEntity* Target(CGameLink<CEntity>& link) {
    if (link.state == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(&link.path);
            fn_710031d208(&link.handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        link.state = 2;
    }
    return link.Target();
}

struct UnkCooldownBoss_l4d3318 {
    u8 pad_0x0[0x15790];
    CGameLink<CEntity> first;  // 0x15790
    CGameLink<CEntity> second;  // 0x157d0
    u8 pad_0x15810[0x15837 - 0x15810];
    bool active;  // 0x15837
};
static_assert(__builtin_offsetof(UnkCooldownBoss_l4d3318, active) == 0x15837, "");

void fn_71004d3318(UnkCooldownBoss_l4d3318* self) {
    void* object;
    if (self->active && Target(self->second)) {
        object = fn_71004067a4(Target(self->second));
        if (Target(self->first))
            fn_71007a9268(static_cast<UnkSideFound_b49*>(object), Target(self->first));
        if (g_unk_71726bc570->field_0xb8 && g_unk_71726bc570->unk_0xb9[1]) {
            if (Target(self->first)) {
                UnkCooldownObject_l4d3318* other =
                    static_cast<UnkCooldownObject_l4d3318*>(fn_71004067a4(Target(self->first)));
                if (other && other->state)
                    other->state->field_0x503 = false;
            }
        }
    } else {
        if (self->first.state == 0)
            return;
        object = fn_71004067a4(Target(self->first));
    }
    if (object) {
        fn_71007a8280(object);
        fn_71011995c0(g_unk_7101d47330, UnkCallback_kr{self, fn_71004d57e8});
    }
}
