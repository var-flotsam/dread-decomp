// CQuetzoaXAIComponent unit: what the component does when the boss is defeated. It posts the "defeated" message,
// runs the base handler (fn_71003aea40), resolves the linked spawn point and places the actor it spawned at
// the owner's position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <atomic>

#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CCoreXAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMlogMessage_b42a1.h"
#include "game/UnkTU2704.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

void fn_71004db4bc(void* component);

// The object the link's handle counts.
struct UnkQuetzoaXLinkTarget_l63fbec : base::RefCounted {
    std::atomic<void*> entity;  // 0x10

    void* Get() const { return entity.load(std::memory_order_relaxed); }
};

// A link to a spawn point, resolved from its key on first use (state 1 -> 2).
struct UnkQuetzoaXLink_l63fbec {
    u8 key[0x28];
    u32 state;  // 0x28
    u8 pad_0x2c[4];
    base::CountedRef handle;  // 0x30

    UnkQuetzoaXLinkTarget_l63fbec* Resolve() {
        if (state == 1) {
            {
                UnkRefPtr fresh = fn_710023b580(key);
                fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return static_cast<UnkQuetzoaXLinkTarget_l63fbec*>(handle.ptr);
    }
};

struct UnkQuetzoaXAI_l63fbec {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x14b90 - 0x38];
    UnkQuetzoaXLink_l63fbec spawn_link;  // 0x14b90
};
static_assert(__builtin_offsetof(UnkQuetzoaXAI_l63fbec, spawn_link) == 0x14b90, "layout");

static inline UnkMlogMessage_b42a1 MlogMessage(CStrId text) { return UnkMlogMessage_b42a1(text); }

// CLEANUP(steering): always_inline: UnkMlogMessage_b42a1.h keeps the message constructor and destructor inline
void fn_710063fbec(UnkQuetzoaXAI_l63fbec* self, void* arg) {
    UnkMlogMessage_b42a1 message = MlogMessage(CStrId("#MLOG_DEFEAT_BOSS_SUPER_QUETZOA", true));
    fn_7100456b7c(reinterpret_cast<u8*>(g_unk_7101d47310) + 0x2128, &message);
    fn_71003aea40(reinterpret_cast<UnkBossAIComponent*>(self), arg);

    UnkQuetzoaXLinkTarget_l63fbec* target = self->spawn_link.Resolve();
    if (target && target->Get()) {
        if (UnkSpawnRegistered_ovb0065* registered = fn_7100360044(target->Get())) {
            UnkActor* actor = reinterpret_cast<UnkActor*>(
                fn_7101129b08(reinterpret_cast<UnkObj_7101129240*>(registered), false));
            if (actor) {
                base::math::Vector3 position(self->owner->field_0x44, self->owner->field_0x54,
                                             self->owner->field_0x64);
                actor->vf_0xd0(&position, true);
                if (auto* ai = static_cast<base::reflection::ReflectedObject*>(actor->field_0x240)) {
                    if (fn_710009d50c(ai->refl_GetDynamicClass(), fn_71004d94cc())) {
                        fn_71004db440(ai, self->owner);
                        fn_71004db4bc(ai);
                    }
                }
                if (actor->field_0x2a0)
                    fn_7100861148(reinterpret_cast<UnkStruct_7100861148*>(actor->field_0x2a0));
            }
        }
    }
}
