// CEmmyProtoAIComponent's unit (tools/tu_map.py unit 791): sends the owner "groundwalk", resets the slots of its
// model and registers the component with the kind-3 entry of the targeted actor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/DeferredSet.h"
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkSlots.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU811.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CEmmyChaseAction.h"
#include "types.h"

using base::global::CStrId;

struct UnkEmmyActor_b55;
struct UnkActorTarget;
extern u32 g_unk_7101649db8;
extern const base::math::CVector4D g_unk_7101649d08 __attribute__((visibility("hidden")));

struct UnkEmmyAI_l5447a0;
void fn_71005447a0(UnkEmmyAI_l5447a0* self);
void fn_71004fd6a0(base::DeferredSet<void>* set, void* item);

struct UnkEmmyModel_l4faea8 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;  // 0x138
};

struct UnkEmmyRender_l4faea8 {
    u8 pad_0x0[0x50];
    UnkEmmyModel_l4faea8* model;  // 0x50
};


struct UnkGrabEntry_l4faea8 {
    u8 pad_0x0[0x10];
    u32 id;  // 0x10
    u8 pad_0x14[0x48 - 0x14];
    base::DeferredSet<void> set;  // 0x48
};

struct UnkGrabInfo_l4faea8 {
    u8 pad_0x0[0x2d18];
    base::UnkCountedArray<UnkGrabEntry_l4faea8*, 16> entries;  // 0x2d18
};

struct UnkGrabActor_l4faea8 {
    u8 pad_0x0[0x208];
    UnkGrabInfo_l4faea8* info;  // 0x208
};

struct UnkEmmyProto_l4faea8 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1260 - 0x38];
    CBlackboard blackboard;  // 0x1260
    u8 pad_after[0x2a710 - 0x1260 - sizeof(CBlackboard)];
    base::DeferredSet<void>* registered;  // 0x2a710

    bool vf_0x818() { return reinterpret_cast<bool (*)(UnkEmmyProto_l4faea8*)>(vtable[0x818 / 8])(this); }

    UnkGrabActor_l4faea8* Target() {
        return reinterpret_cast<UnkGrabActor_l4faea8*>(fn_7100d7c990(owner));
    }

    void Unregister() {
        if (registered) {
            fn_71004fd510(registered, &registered);
            registered = nullptr;
        }
    }

    void Register(base::DeferredSet<void>* set) {
        Unregister();
        registered = set;
        fn_71004fd6a0(registered, &registered);
    }
};
static_assert(__builtin_offsetof(UnkEmmyProto_l4faea8, registered) == 0x2a710, "layout");

// The typed value lives in the caller's frame for the whole function: the original gives it its own slot.
static inline void SetSectionId(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name, CStrId* value,
                                UnkTypedValue& v) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            v.type = base::reflection::ValueType<CStrId>();
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

void fn_71004faea8(UnkEmmyProto_l4faea8* self) {
    UnkTypedValue v;
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
    fn_71005447a0(reinterpret_cast<UnkEmmyAI_l5447a0*>(self));
    fn_7100544a34(reinterpret_cast<UnkEmmyActor_b55*>(self), g_unk_71726debd0, true);
    SetSectionId(&self->blackboard, g_unk_71726b7cb8, &g_unk_71726debd8, &base::global::CStrId::Empty(), v);
    if (static_cast<UnkActorTarget*>(self->owner->field_0x220)) {
        u32 layer = g_unk_7101649db8;
        fn_710117662c(static_cast<UnkActorTarget*>(self->owner->field_0x220), 8, layer, false, false, -1.0f);
        fn_710117662c(static_cast<UnkActorTarget*>(self->owner->field_0x220), 10, layer + 1, false, false, -1.0f);
        UnkActorTarget* target = static_cast<UnkActorTarget*>(self->owner->field_0x220);
        u64 hash = StringCrc64("groundwalk", 10);
        mode.id = 2;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(target, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_zero, &g_anim_time_ref_start, &mask);
        fn_7101176a88(static_cast<UnkActorTarget*>(self->owner->field_0x220), 1);
    }
    fn_7100547428(reinterpret_cast<UnkEmmyActor_b55*>(self), 2,
                  fn_7100d7c990(self->owner), true);

    if (UnkEmmyModel_l4faea8* model = static_cast<UnkEmmyRender_l4faea8*>(self->owner->field_0x228)->model) {
        u32 count = model->slots->info->count;
        for (u32 i = 0; i < count; ++i)
            fn_71001c2764(model->slots, i, 1, &g_unk_7101649d08, 1, true);
    }

    if (self->vf_0x818() && self->Target()->info) {
        if (UnkGrabEntry_l4faea8* found = base::FindState(self->Target()->info->entries, 3))
            self->Register(&found->set);
    }
}
