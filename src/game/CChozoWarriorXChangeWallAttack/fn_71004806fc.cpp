// CChozoWarriorXChangeWallAttack's start: after the base start, when the owner's AI (+0x240) is a
// CChozoWarriorXAIComponent and the owner tracks an object (+0x220), sends it a mode-2 request under the
// id the AI reports (fn_710049c59c) and 0xf4061ff25a2163d6; then hooks the callback fn_7100481424 up to
// the tracked object as src/game/CBigFistAttack/CBigFistAttack_Start_A2_b72.cpp does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/CAttackDtor.h"
#include "../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActionSend.h"
#include "game/UnkAttack.h"
#include "game_s2/WeakHandle.h"
#include "game/CChozoWarriorAIComponent.h"
#include "types.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"

using base::reflection::ReflectedObject;

struct UnkAttackBase;
void fn_7100481424();

struct UnkChangeWallLink_b0266 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkChangeWallStart_b0266 {
    u8 pad_0x0[0x8];
    char* owner;
    u8 pad_0x10[0x38];
    UnkChangeWallLink_b0266 link;  // 0x48
    UnkWeakRef handle;         // 0x60
};

static inline ReflectedObject* Ai_b0266(char* owner) { return *reinterpret_cast<ReflectedObject**>(owner + 0x240); }

// CLEANUP(steering): barrier: keeps self, not the link's address, live across the calls; the owner's members are
// read at their offsets
void fn_71004806fc(UnkChangeWallStart_b0266* self) {
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    ReflectedObject* ai = Ai_b0266(self->owner);
    bool is_wx = ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710048db44());
    char* owner = self->owner;
    if (is_wx) {
        if (void* target = *reinterpret_cast<void**>(owner + 0x220)) {
            u64 hash = fn_710049c59c(reinterpret_cast<UnkWarriorAI_l49c59c*>(ai)).data->Key();
            UnkSendAction(target, hash, 0xf4061ff25a2163d6ull, 2, base::global::timeline::AllLayers().bits);
            owner = self->owner;
        }
    }
    UnkChangeWallLink_b0266* link = &self->link;
    link->context = self;
    link->callback = fn_7100481424;
    UnkWeakTarget* track = *reinterpret_cast<UnkWeakTarget**>(owner + 0x220);
    if (WeakHandle* handle = self->handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        if (WeakHandle* p = self->handle.handle) {
            if (--p->ref_count == 0)
                p->vf_0x10();
            self->handle.handle = nullptr;
        }
    }
    if (track) {
        // keeps self (not &self->handle.handle) live across the calls
        asm("" : "+r"(self));
        fn_7100316018(track, &self->handle);
        fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
    }
}
