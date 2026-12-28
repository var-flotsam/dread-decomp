// CChozoWarriorXChangeWallAttack's unit: the event handler of the wall change. At the jump's own event it sends the
// owner's animation the action the AI picks and drops the listener; when a wall jump's end action is over, it turns
// the owner around and sends the closing action.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/CAttackDtor.h"
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CChozoWarriorAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkTU1730.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkWallParams_l480aa8 {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    base::math::CVector3D field_0x18;
    bool field_0x24;
    base::math::CVector3D field_0x28;
    bool field_0x34;
    u32 field_0x38;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkEventAction_l480aa8 {
    u8 pad_0x0[0x38];
    base::global::StringPoolEntry* name;  // 0x38
};

struct UnkEventData_l480aa8 {
    u8 pad_0x0[0x10];
    UnkEventAction_l480aa8* action;
};

struct UnkEvent_l480aa8 {
    u32 kind;
    u8 pad_0x4[4];
    UnkEventData_l480aa8* data;
};

struct UnkOwner_l480aa8 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;
    u8 pad_0x78[0x1a0];
    UnkEffectSink* movement;  // 0x218
    UnkWeakTarget* animation;  // 0x220
    u8 pad_0x228[0x18];
    ReflectedObject* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkOwner_l480aa8, movement) == 0x218, "UnkOwner_l480aa8 layout");

struct UnkChangeWallAttack_l480aa8 {
    u8 pad_0x0[0x8];
    UnkOwner_l480aa8* owner;
    u8 pad_0x10[0x38];
    u8 link[0x18];  // 0x48
    WeakHandle* handle;  // 0x60
};

static inline bool IsChozoWarrior_l480aa8(ReflectedObject* ai) {
    return fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100497f2c());
}

// A request's mode or layer mask, passed by value (in memory: it has a copy constructor).
struct UnkActionArg_l480aa8 {
    base::reflection::UnkReflTypeIdArg arg;

    UnkActionArg_l480aa8(u32 value) { arg.id = value; }
    UnkActionArg_l480aa8(const UnkActionArg_l480aa8&);
};

static inline void SendAction_l480aa8(void* animation, u64 hash, UnkActionArg_l480aa8 mode, UnkActionArg_l480aa8 mask) {
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode.arg, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, &mask.arg);
}

bool fn_7100480aa8(UnkChangeWallAttack_l480aa8* self, const UnkEvent_l480aa8* event) {
    if (event->kind == 1) {
        UnkEventAction_l480aa8* action = event->data->action;
        if (action->name->Key() == 0x318c3cc91bcee66f) {
            ReflectedObject* ai = self->owner->ai;
            ReflectedObject* warrior = ai && IsChozoWarrior_l480aa8(ai) ? ai : nullptr;
            UnkWeakTarget* animation = self->owner->animation;
            if (warrior && animation) {
                {
                    u64 hash = fn_710049c59c(reinterpret_cast<UnkWarriorAI_l49c59c*>(warrior)).data->Key();
                    SendAction_l480aa8(animation, hash, 2, base::global::timeline::AllLayers().bits);
                }
                if (WeakHandle* handle = self->handle) {
                    if (handle->target)
                        fn_710117b3f0(handle->target, self->link);
                    ResetRef(&self->handle);
                }
                return false;
            }
        } else {
            ++action->name->reads;
            if (action->name != &g_string_pool->empty &&
                CRntString_Contains(&action->name->string, "attack_walljump_end")) {
                UnkEffectSink* movement = self->owner->movement;
                ReflectedObject* ai = self->owner->ai;
                ReflectedObject* warrior = ai && IsChozoWarrior_l480aa8(ai) ? ai : nullptr;
                UnkWeakTarget* animation = self->owner->animation;
                if (movement && warrior && animation) {
                    UnkWallParams_l480aa8 params;
                    params.field_0xc = 0;
                    params.field_0x14 = 0;
                    params.field_0x18 = {};
                    params.field_0x24 = false;
                    params.field_0x28 = {};
                    params.field_0x34 = false;
                    params.vtable = g_unk_7101a2e208 + 2;
                    params.field_0x3d = 0;
                    params.field_0x38 = 3;
                    fn_71010c7e6c(movement, &params, 1);
                    fn_710049c2f4(warrior, fn_710002614c(&self->owner->xform).m[2]);
                    SendAction_l480aa8(animation, 0x5608a6bc2d9bf7b1, 2, base::global::timeline::AllLayers().bits);
                    return false;
                }
            }
        }
    }
    return true;
}
