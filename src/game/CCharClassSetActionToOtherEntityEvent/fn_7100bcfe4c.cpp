// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/AnimTime.h"
#include "game/CAttackComponent.h"
#include "game/UnkGameManager.h"
#include "types.h"
#include "game/UnkTU2553.h"

using base::global::CStrId;

extern "C" int rand();

struct UnkWeakTarget;

struct UnkOtherActionActor {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
    u8 pad_0x228[0x30];
    UnkActionTimeline* attack;  // 0x258
};

struct UnkOtherEntityRef {
    u8 pad_0x0[0x30];
    u64 key;  // 0x30
};

struct UnkSetActionToOtherEntityEvent {
    u8 pad_0x0[0x10];
    UnkOtherEntityRef* entity;  // 0x10
    bool flag;                  // 0x18
    s32 value;                  // 0x1c
    CStrId action;              // 0x20
    bool bIsAttack;             // 0x28
    f32 chance;                 // 0x2c
};

static inline f32 Random(f32 lo, f32 hi) {
    return lo + (f32)((rand() & 0x7fff) * (1.0 / 32767.0)) * (hi - lo);
}

static inline bool IsAttackOnActor(UnkOtherActionActor& actor, UnkSetActionToOtherEntityEvent& event) {
    return actor.attack && event.bIsAttack;
}

void CCharClassSetActionToOtherEntityEvent_ApplyActionToEntityWithProbability(UnkSetActionToOtherEntityEvent* self) {
    if (fn_7100deac04(g_unk_7101d47310))
        return;
    alignas(8) u32 flags;
    UnkOtherActionActor* actor;
    {
        UnkGameManager* manager = g_unk_7101d47310;
        u32 flags_value = g_unk_71727bebb8;
        UnkOtherEntityRef* entity = self->entity;
        u64 key = entity->key;
        flags = flags_value;
        actor = reinterpret_cast<UnkOtherActionActor*>(fn_7100debbc8(manager, &key, &flags));
    }
    if (!actor)
        return;
    if (self->action.data == &g_string_pool->empty)
        return;
    if (self->chance < 1.0f && !(Random(0.0f, 1.0f) <= self->chance))
        return;
    if (IsAttackOnActor(*actor, *self)) {
        fn_7101137a38(actor->attack, &self->action, self->flag, self->value, -1.0f);
        return;
    }
    if (void* animation = actor->animation) {
        u32 flag = self->flag;
        u64 hash = self->action.data->string.key;
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = flag;
        f32 v = (f32)self->value;
        AnimTimeRef value;
        value.origin = kAnimTimeAbsolute;
        value.unit = kAnimTimeFrames;
        value.value = v;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default, &value, &mask);
    }
}
