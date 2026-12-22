// behaviortree::CEmmySearchingAction's unit (unit 805): the search's start. Resets the action's state, plays the
// two search sounds the AI's blackboard asks for at the actor's position (else forgets the animations they go
// with) and tells the AI it searches. Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBlackboard.h"
#include "game/UnkActor.h"
#include "game/UnkTU2523.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "game/behaviortree/CEmmyStateAction.h"
#include "game/sound/UnkSoundDesc.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CFilePathStrId;

extern UnkPropertyName g_unk_71726df1b8;
// The search sounds' path, set by the unit's static initialiser.
static CFilePathStrId s_search_sound asm("g_unk_71726df1e8")("actors/emmyprototype02/emmy_suspicion.wav", true);

struct UnkEmmyAI_l516f9c : base::reflection::ReflectedObject {
    u8 pad_0x8[0x1258];
    CBlackboard blackboard;  // 0x1260
};

struct UnkEmmyAnimLink_l516f9c {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
    WeakHandle* handle;  // 0x18

    // Stops listening to the animation the handle points at, and drops the handle.
    void Detach() {
        if (WeakHandle* h = handle) {
            if (UnkWeakTarget* target = h->target)
                fn_710117b3f0(target, this);
            ResetRef(&handle);
        }
    }
};

struct UnkEmmySearchingAction_l516f9c {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0x10];
    u64 animation;   // 0x30
    u64 animation2;  // 0x38
    UnkEmmyAnimLink_l516f9c link;  // 0x40
    u32 field_0x60;
    bool field_0x64;
    u8 pad_0x65[0x12a8c];
    bool stopped;  // 0x12af1
    u8 pad_0x12af2[0x42];
    bool field_0x12b34;
    bool pending;       // 0x12b35
    bool targetPlayed;  // 0x12b36
    u8 pad_0x12b37;
    u64 targetAnimation;  // 0x12b38
};
static_assert(__builtin_offsetof(UnkEmmySearchingAction_l516f9c, targetAnimation) == 0x12b38, "layout");

void fn_71005553a8(char* self, bool refresh);

// Plays `desc` with the search sounds' path at the actor's position.
inline void PlaySearchSound_l516f9c(UnkEmmySearchingAction_l516f9c* self, UnkSoundDesc& desc) {
    desc.kind.field_0x0 = 0;
    desc.path = s_search_sound;
    desc.field_0x6d = true;
    const UnkActor* actor = self->actor;
    const f32 x = actor->field_0x44;
    const f32 y = actor->field_0x54;
    const f32 z = actor->field_0x64;
    desc.position[0] = x;
    desc.position[1] = y;
    desc.position[2] = z;
    desc.field_0x38 = 1.0f;
    desc.field_0x3c = 3001.0f;
    desc.field_0x40 = 3000.0f;
    desc.field_0x44 = 1.0f;
    fn_7100d7c2f0(reinterpret_cast<UnkEntityWithSound*>(self->actor), &desc.kind.field_0x0, false, true, true);
}

void fn_7100516f9c(UnkEmmySearchingAction_l516f9c* self) {
    fn_710051dae0(reinterpret_cast<UnkPatrolBase_ovb0118*>(self));
    self->field_0x60 = 0;
    self->animation = ~0ull;
    self->animation2 = ~0ull;
    self->field_0x12b34 = true;
    self->pending = false;
    self->stopped = false;
    self->field_0x64 = false;
    self->targetPlayed = false;
    self->targetAnimation = ~0ull;

    UnkEmmyAI_l516f9c* ai = static_cast<UnkEmmyAI_l516f9c*>(self->actor->field_0x240);
    if (ai && !fn_710009d50c(ai->refl_GetDynamicClass(), fn_710053b934()))
        ai = nullptr;

    bool first = false;
    CBlackboard* blackboard = &ai->blackboard;
    CBlackboard::CSection* section = fn_7101047270(blackboard, g_unk_71726b7cb8);
    if (section && (fn_710006d11c(section, reinterpret_cast<const base::global::CStrId*>(&g_unk_71726df1a8), &first), first)) {
        static UnkSoundDesc s_first asm("g_unk_71726df200");
        PlaySearchSound_l516f9c(self, s_first);
    } else {
        self->animation = ~0ull;
        self->link.Detach();
    }

    bool second = false;
    section = fn_7101047270(blackboard, g_unk_71726b7cb8);
    if (section && (fn_710006d11c(section, reinterpret_cast<const base::global::CStrId*>(&g_unk_71726df1b8), &second), second)) {
        static UnkSoundDesc s_second asm("g_unk_71726df270");
        PlaySearchSound_l516f9c(self, s_second);
    } else {
        self->animation2 = ~0ull;
        self->link.Detach();
    }

    fn_71005553a8(reinterpret_cast<char*>(ai), true);
}
