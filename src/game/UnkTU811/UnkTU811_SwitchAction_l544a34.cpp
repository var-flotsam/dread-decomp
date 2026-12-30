// UnkTU811 (CEmmyAIComponent's unit): switches the E.M.M.I. to an action (patrol, search or chase). The action is
// kept in the blackboard; when it changes, the animation's layers 6 to 9 are set for the new one, and going into a
// chase from the other two may start a timeline entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/UnkActor.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU811.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkTypedValue.h"
#include "game/behaviortree/CEmmyChaseAction.h"
#include "game/behaviortree/CEmmyPatrolAction.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "types.h"

using base::global::CStrId;

struct UnkEnumType;
UnkEnumType* fn_710009ffd4();  // base::global::TRntString256's type
extern u32 g_unk_7101649db8;

// The component as fn_7100544a34's callers name it.
struct UnkEmmyActor_b55 {
    virtual void vf_0();

    u8 pad_0x8[0x28];
    char* field_0x30;
    u8 pad_0x38[0x29eed];
    u8 field_0x29f25;
};

struct UnkEmmyAI_l544a34 {
    u8 pad_0x0[0x30];
    UnkActor* entity;  // 0x30
    u8 pad_0x38[0x1260 - 0x38];
    CBlackboard blackboard;  // 0x1260
    u8 pad_after_blackboard[0x27720 - 0x1260 - sizeof(CBlackboard)];
    bool field_0x27720;
};
static_assert(__builtin_offsetof(UnkEmmyAI_l544a34, field_0x27720) == 0x27720, "UnkEmmyAI_l544a34 layout");

static inline const CStrId& Id(const char* storage) { return *reinterpret_cast<const CStrId*>(storage); }

// Stores `text` under `name` in the section `section` names, unless the blackboard is locked. The text is copied
// into a string with inline storage only when it is stored.
static inline void SetSectionString_l544a34(CBlackboard* blackboard, const CStrId& section, char* name,
                                            const char* text) {
    if (CBlackboard::CSection* found = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            UnkBufferString<0x100, g_inline_string_256_allocator_vtable> value(text);
            v.type = reinterpret_cast<const base::reflection::CType*>(fn_710009ffd4());
            v.value = &value;
            fn_7100332c80(found, reinterpret_cast<UnkPropertyName*>(name), &v);
        }
    }
}

void fn_7100544a34(UnkEmmyActor_b55* actor, char* data, bool on) {
    auto* self = reinterpret_cast<UnkEmmyAI_l544a34*>(actor);
    const CStrId& action = Id(data);
    CStrId current;
    if (CBlackboard::CSection* section = fn_7101047270(&self->blackboard, GameManagerIdTable().field_0x1b58))
        fn_710051d464(section, g_unk_71726e20a8, &current);
    if (action == current)
        return;

    SetSectionString_l544a34(&self->blackboard, GameManagerIdTable().field_0x1b58, g_unk_71726e20a8, action.Text());
    if (!self->entity->field_0x220)
        return;

    if (action == Id(g_unk_71726ded60)) {
        fn_7101178e08(static_cast<UnkActorTarget*>(self->entity->field_0x220), 7, false, false, -1.0f);
        fn_7101178e08(static_cast<UnkActorTarget*>(self->entity->field_0x220), 8, false, false, -1.0f);
        fn_7101178e08(static_cast<UnkActorTarget*>(self->entity->field_0x220), 9, false, false, -1.0f);
        fn_710117662c(static_cast<UnkActorTarget*>(self->entity->field_0x220), 6, g_unk_7101649db8, false, false,
                      -1.0f);
    } else if (action == Id(g_unk_71726df1a0)) {
        fn_7101178e08(static_cast<UnkActorTarget*>(self->entity->field_0x220), 6, false, false, -1.0f);
        fn_7101178e08(static_cast<UnkActorTarget*>(self->entity->field_0x220), 8, false, false, -1.0f);
        fn_7101178e08(static_cast<UnkActorTarget*>(self->entity->field_0x220), 9, false, false, -1.0f);
        fn_710117662c(static_cast<UnkActorTarget*>(self->entity->field_0x220), 7, g_unk_7101649db8, false, false,
                      -1.0f);
    } else if (action == Id(g_unk_71726debd0)) {
        fn_7101178e08(static_cast<UnkActorTarget*>(self->entity->field_0x220), 6, false, false, -1.0f);
        fn_7101178e08(static_cast<UnkActorTarget*>(self->entity->field_0x220), 7, false, false, -1.0f);
        UnkActorTarget* animation = static_cast<UnkActorTarget*>(self->entity->field_0x220);
        const u32 layer = g_unk_7101649db8;
        fn_710117662c(animation, 8, layer, false, false, -1.0f);
        if (!self->field_0x27720)
            fn_710117662c(static_cast<UnkActorTarget*>(self->entity->field_0x220), 9, layer + 1, false, false, -1.0f);
        if (on && (current == Id(g_unk_71726ded60) || current == Id(g_unk_71726df1a0)) && self->field_0x27720 &&
            static_cast<UnkTimelineComponent*>(self->entity->field_0x2e8)) {
            u64 id = 0xe2bddc93bcc7c84a;
            if (fn_7100a2c13c(static_cast<UnkTimelineComponent*>(self->entity->field_0x2e8), &id)) {
                UnkTimelineComponent* timeline = static_cast<UnkTimelineComponent*>(self->entity->field_0x2e8);
                u32 layers = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, &id, &layers, false, -1.0f);
            }
        }
    }
}
