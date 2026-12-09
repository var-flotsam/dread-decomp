// CShakernautAIComponent unit (tools/tu_map.py): fn_71006ad944 stops two animation layers, sends the current
// track a progress value under the name g_unk_71727064a0, and, when the track's action aims, plays an eye effect
// once. Names and layouts are placeholders.
#include "../../../src/game_aca57c/UnkBufferString.h"
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/global/CRntString.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU57.h"
#include "types.h"

struct UnkAimAction_b8fb48;
struct UnkAimSamples_b8fb48;
void fn_7100b8fb48(UnkAimAction_b8fb48* self, const base::math::Matrix44* parent, const u64* bone, UnkAimSamples_b8fb48* out,
                   f32 start, f32 end, f32 step);

extern char g_unk_7172706401;
extern UnkAimSamples_b8fb48 g_unk_7172706408;
extern char g_unk_71727064a0[];

struct UnkTrackName_l6ad944 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkTrackHandle_l6ad944 {
    u8 pad_0x0[0x38];
    UnkTrackName_l6ad944* name;
};

struct UnkShakernautActor_l6ad944 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;
    u8 pad_0x78[0x220 - 0x38 - sizeof(base::math::Matrix44)];
    void* animation;
};

struct UnkShakernautAI_l6ad944 {
    u8 pad_0x0[0x30];
    UnkShakernautActor_l6ad944* owner;
};

struct UnkSendProgress_l6ad944 {
    u64 field_0x0;
    f32 value;
};

void fn_71006ad944(UnkShakernautAI_l6ad944* self) {
    if (g_unk_7172706401)
        return;
    if (!self->owner->animation)
        return;
    const u64 track = 0xf4061ff25a2163d6;
    UnkTrackHandle_l6ad944* handle =
        static_cast<UnkTrackHandle_l6ad944*>(fn_7101177d2c(static_cast<UnkAnimationComponent*>(self->owner->animation), track));
    fn_7101178e08(static_cast<UnkActorTarget*>(self->owner->animation), 6, false, false, -1.0f);
    fn_710117662c(static_cast<UnkActorTarget*>(self->owner->animation), 11, 0, false, false, -1.0f);
    f32 progress = handle ? fn_7101177ea0(static_cast<UnkAnimationComponent*>(self->owner->animation), track) : -1.0f;

    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> name;
    CRntString_AssignStrId(name.Str(), g_unk_71727064a0);
    base::reflection::UnkReflTypeIdArg mode, mask, mode2, mask2, mode3, mask3;
    {
        UnkSendProgress_l6ad944 desc = {0, 0};
        mode.id = 2;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(self->owner->animation, name.Str()->key, track, &mode, &g_action_blend_time_zero,
                                              &desc, &mask);
    }

    UnkTrack* current = CAnimationComponent_FindTrackByNameHash(self->owner->animation, track);
    UnkTrackAction* action = fn_710070d500(current);
    if (action && fn_710009d50c(action->vf_0x18(), fn_7100b8f4e8())) {
        g_unk_7172706401 = 1;
        const base::math::Matrix44& transform = fn_710002614c(&self->owner->transform);
        u64 bone = StringCrc64("DC_FX_Eye", 9);
        fn_7100b8fb48(reinterpret_cast<UnkAimAction_b8fb48*>(action), &transform, &bone, &g_unk_7172706408, -45.0f, 90.0f,
                      1.0f);
    }
    fn_7101178e08(static_cast<UnkActorTarget*>(self->owner->animation), 11, false, false, -1.0f);
    fn_710117662c(static_cast<UnkActorTarget*>(self->owner->animation), 6, 0, false, false, -1.0f);
    void* animation = self->owner->animation;
    if (handle) {
        u64 hash = handle->name->hash;
        mode2.id = 2;
        UnkSendProgress_l6ad944 desc2 = {0, progress};
        mask2.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, hash, track, &mode2, &g_action_blend_time_zero, &desc2, &mask2);
    } else {
        mode3.id = 2;
        mask3.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, 0xe2ea001660c8ac66, track, &mode3, &g_action_blend_time_default,
                                              &g_anim_time_ref_start, &mask3);
    }
}
