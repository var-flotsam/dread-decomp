// CShelmitPlasmaRayAttack's unit (tools/tu_map.py): whether the plasma ray may start. After the base check, a
// Shelmit in state 0 that nothing holds needs its charge full, and one in state 1 a clear line and the manager's
// leave; in both the owner's target must still be alive.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttack.h"
#include "game/CLifeComponent.h"
#include "game/CShelmitAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkPlasmaRayAttack_ovb0126;
bool fn_71006b5c00(UnkPlasmaRayAttack_ovb0126* self);
struct UnkActorTracker_l6bd1e0;
bool fn_71006bd1e0(UnkActorTracker_l6bd1e0* self, UnkActor* actor);

struct UnkShelmitAI_l6b5e10 {
    u8 pad_0x0[0x14784];
    u32 state;  // 0x14784
    u8 pad_0x14788[0x20];
    f32 charge;  // 0x147a8
};
static_assert(__builtin_offsetof(UnkShelmitAI_l6b5e10, charge) == 0x147a8, "layout");

static inline UnkManager_71726af468* Manager() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return g_unk_71726af468;
}

// The component as the Shelmit's AI, or null when it is another.
inline UnkShelmitAI_l6b5e10* CastToShelmitAI(ReflectedObject* component, bool is_shelmit) {
    return is_shelmit ? reinterpret_cast<UnkShelmitAI_l6b5e10*>(component) : nullptr;
}

// Whether the attack is ready: `can_fire`, unless the owner's target is dead.
inline s32 WhileTargetAlive(const CAttack* attack, bool can_fire) {
    s32 ready = can_fire;
    UnkActor* target = OwnerActor(attack) ? fn_7100d7c990(OwnerActor(attack)) : nullptr;
    if (target) {
        void* life = target->field_0x1b8;
        if (can_fire && life)
            ready = !fn_7101161088(life);
    }
    return ready;
}

bool fn_71006b5e10(CAttack* self, void* arg, u32 mode) {
    if (!fn_7100360b84(self, arg, mode))
        return false;

    s32 ready = true;
    if (OwnerActor(self) && OwnerActor(self)->field_0x240) {
        auto* component = static_cast<ReflectedObject*>(OwnerActor(self)->field_0x240);
        bool is_shelmit = fn_710009d50c(component->refl_GetDynamicClass(), fn_71006b98c0());
        UnkShelmitAI_l6b5e10* ai = CastToShelmitAI(component, is_shelmit);
        if (is_shelmit && ai->state == 0 && !fn_71006bc178(reinterpret_cast<UnkShelmitAI_sis*>(ai))) {
            ready = WhileTargetAlive(self, ai->charge >= 1.0 - 0.001f);
        }
        if (ready && ai && reinterpret_cast<UnkShelmitAI_l6b5e10*>(component)->state == 1) {
            ready = WhileTargetAlive(
                self, fn_71006b5c00(reinterpret_cast<UnkPlasmaRayAttack_ovb0126*>(self)) &&
                          fn_71006bd1e0(reinterpret_cast<UnkActorTracker_l6bd1e0*>(reinterpret_cast<u8*>(Manager()) + 0x3f0),
                                        OwnerActor(self)));
        }
    }
    return ready;
}
