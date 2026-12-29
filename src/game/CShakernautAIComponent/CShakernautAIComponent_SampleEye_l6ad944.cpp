// CShakernautAIComponent's unit: once (until g_unk_7172706401 is set), stops two animation layers, restarts the
// owner's main track, samples its aim action's "DC_FX_Eye" bone into g_unk_7172706408 and sends the track back at
// the time it had.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CRntString.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/AnimTime.h"
#include "game/CAIAimAction.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkShakernautAI_l6a6eac.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU57.h"
#include "types.h"

struct UnkAimAction_b8fb48;
struct UnkAimSamples_b8fb48;

extern bool g_unk_7172706401;
extern UnkAimSamples_b8fb48 g_unk_7172706408;
__attribute__((visibility("hidden"))) extern char g_unk_71727064a0[];

struct UnkShakernautAnimation_l6ad944 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkShakernautTrack_l6ad944 {
    u8 pad_0x0[0x38];
    UnkShakernautAnimation_l6ad944* animation;  // 0x38
};

struct UnkShakernautAI_l6ad944;

static inline AnimTimeRef AbsoluteFrames(f32 value) {
    AnimTimeRef at = {kAnimTimeAbsolute, kAnimTimeFrames, value};
    return at;
}

// A send's mode or layer mask, passed by value.
struct UnkSendWord_l6ad944 : base::reflection::UnkReflTypeIdArg {
    explicit UnkSendWord_l6ad944(u32 value) { id = value; }
    UnkSendWord_l6ad944(const UnkSendWord_l6ad944& other) { id = other.id; }
};

// Sends the action to the track from the given time.
static inline void Send(void* target, UnkSendWord_l6ad944 mode, const ActionBlendTime& blend, const AnimTimeRef& at,
                        u64 hash, u64 track, UnkSendWord_l6ad944 mask) {
    CAnimationComponent_SendActionToTrack(target, hash, track, &mode, &blend, &at, &mask);
}

void fn_71006ad944(UnkShakernautAI_l6ad944* component) {
    auto* self = reinterpret_cast<UnkShakernautAI_l6a6eac*>(component);
    if (g_unk_7172706401)
        return;
    if (!self->owner->field_0x220)
        return;
    const u64 track = 0xf4061ff25a2163d6;
    UnkShakernautTrack_l6ad944* entry = static_cast<UnkShakernautTrack_l6ad944*>(
        fn_7101177d2c(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), track));
    fn_7101178e08(static_cast<UnkActorTarget*>(self->owner->field_0x220), 6, false, false, -1.0f);
    fn_710117662c(static_cast<UnkActorTarget*>(self->owner->field_0x220), 11, 0, false, false, -1.0f);
    AnimTimeRef resume = AbsoluteFrames(
        entry ? fn_7101177ea0(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), track) : -1.0f);

    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> name;
    CRntString_AssignStrId(name.Str(), g_unk_71727064a0);
    const u64 sample = name.Str()->key;
    Send(self->owner->field_0x220, UnkSendWord_l6ad944(2), g_action_blend_time_zero, AbsoluteFrames(0.0f), sample, track,
         UnkSendWord_l6ad944(base::global::timeline::AllLayers().bits));

    UnkTrackAction* action = fn_710070d500(CAnimationComponent_FindTrackByNameHash(self->owner->field_0x220, track));
    if (action && fn_710009d50c(action->vf_0x18(), fn_7100b8f4e8())) {
        g_unk_7172706401 = true;
        const base::math::Matrix44* matrix = &fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        u64 bone = StringCrc64("DC_FX_Eye", 9);
        fn_7100b8fb48(reinterpret_cast<UnkAimAction_b8fb48*>(action), matrix, &bone, &g_unk_7172706408, -45.0f, 90.0f, 1.0f);
    }
    fn_7101178e08(static_cast<UnkActorTarget*>(self->owner->field_0x220), 11, false, false, -1.0f);
    fn_710117662c(static_cast<UnkActorTarget*>(self->owner->field_0x220), 6, 0, false, false, -1.0f);

    void* target = self->owner->field_0x220;
    if (entry) {
        const u64 hash = entry->animation->hash;
        Send(target, UnkSendWord_l6ad944(2), g_action_blend_time_zero, AnimTimeRef(resume), hash, track,
             UnkSendWord_l6ad944(base::global::timeline::AllLayers().bits));
    } else {
        Send(target, UnkSendWord_l6ad944(2), g_action_blend_time_default, g_anim_time_ref_start, 0xe2ea001660c8ac66, track,
             UnkSendWord_l6ad944(base::global::timeline::AllLayers().bits));
    }
}
