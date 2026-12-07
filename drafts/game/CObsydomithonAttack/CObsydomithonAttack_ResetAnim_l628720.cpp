// CObsydomithonAttack unit: resets the owner's animation layers and sends the aim track its action, samples the aim
// action once, then reads the collider-state track's value into a global. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "types.h"

struct UnkAimAction_b8fb48;
struct UnkAimSamples_b8fb48;

void fn_7100b8fb48(UnkAimAction_b8fb48* self, const base::math::Matrix44* parent, const u64* bone, UnkAimSamples_b8fb48* out,
                   f32 start, f32 end, f32 step);

struct UnkActionEntry_l628720 {
    u8 pad_0x0[0x10];
    f32 field_0x10;
    u8 pad_0x14[0xc];
    u64* ids_a;  // 0x20
    u32 count_a;  // 0x28
    u8 pad_0x2c[0x74];
    u64* ids_b;  // 0xa0
    u32 count_b;  // 0xa8
    u8 pad_0xac[0x74];
    u64* ids_c;  // 0x120
    u32 count_c;  // 0x128
};

struct UnkActionRange_l628720 {
    UnkActionEntry_l628720** first;
    s64 count;
    UnkActionRange_l628720() : first(nullptr), count(0) {}
    UnkActionRange_l628720(const UnkActionRange_l628720& o) : first(o.first), count(o.count) {}
};

struct UnkColliderTrack_l628720 {
    u8 pad_0x0[0x24];
    s32 field_0x24;
    f32 field_0x28;
    u8 pad_0x2c[0x144];
    void* entries;  // 0x170
};

UnkActionRange_l628720 fn_710006b990(void* entries, const base::reflection::CClass* key);

struct UnkAnimTrackInfo_l628720 {
    u8 pad_0x0[0x30];
    void* hash;  // 0x30
};
struct UnkAnimTrack_l628720 {
    u8 pad_0x0[0x38];
    UnkAnimTrackInfo_l628720* info;  // 0x38
};

struct UnkAimGlobals_l628720 {
    bool done;
    u8 pad_0x1[0x6f];
    u8 samples_a[0x28];  // 0x70
    u8 samples_b[0x28];  // 0x98
};
__attribute__((visibility("hidden"))) extern UnkAimGlobals_l628720 g_unk_71726f8dc8;
extern u64 g_unk_710164a318;
extern f32 g_unk_7101a57428;
extern UnkAnimTrackInfo_l628720* g_unk_71726f8e08;
extern u64 g_unk_71726f8e30;

struct UnkObsyOwner_l628720 {
    u8 pad_0x0[0x38];
    u8 field_0x38[0x40];
    UnkAnimationComponent* animation_unused;
};
struct UnkObsyActor_l628720 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 field_0x38;
    u8 pad_0x78[0x1a8];
    UnkAnimationComponent* animation;  // 0x220
};
struct UnkObsyAttack_l628720 {
    u8 pad_0x0[8];
    UnkObsyActor_l628720* owner;  // 0x8
};

void fn_7100628720(UnkObsyAttack_l628720* self) {
    if (g_unk_71726f8dc8.done)
        return;
    if (!self->owner)
        return;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return;
    const u64 track = 0xf4061ff25a2163d6;
    UnkAnimTrack_l628720* found = static_cast<UnkAnimTrack_l628720*>(fn_7101177d2c(animation, track));
    f32 progress = found ? fn_7101177ea0(animation, track) : -1.0f;
    UnkActorTarget* target = reinterpret_cast<UnkActorTarget*>(animation);

    u32 layer_c, layer_d;
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
    struct {
        u64 zero;
        f32 value;
    } send;
    u32 layer_a = 8;
    fn_71011785a8(reinterpret_cast<UnkShakernautCtrl_b53*>(animation), reinterpret_cast<UnkShakernautId_b53*>(&layer_a), false, false);
    u32 layer_b = 4;
    fn_7101178564(reinterpret_cast<UnkShakernautCtrl_b53*>(animation), reinterpret_cast<UnkShakernautId_b53*>(&layer_b), true, false);
    fn_7101178e08(target, 6, false, false, -1.0f);
    fn_710117662c(target, 11, 0, false, false, -1.0f);
    base::reflection::refl_EmitU32(animation, 0x8d045f916fcc75ad, track, 2, &g_action_blend_time_zero, &g_anim_time_ref_start);
    CAnimationComponent_FindTrackByNameHash(animation, track);

    UnkTrackAction* action = fn_710070d500(nullptr);
    if (action) {
        if (fn_710009d50c(action->vf_0x18(), fn_7100b8f4e8())) {
            UnkAimAction_b8fb48* aim = reinterpret_cast<UnkAimAction_b8fb48*>(action);
            fn_7100b8fb48(aim, &fn_710002614c(&self->owner->field_0x38), &g_unk_710164a318,
                          reinterpret_cast<UnkAimSamples_b8fb48*>(g_unk_71726f8dc8.samples_a), 0.0f, 360.0f, 1.0f);
            layer_c = 4;
            fn_71011785a8(reinterpret_cast<UnkShakernautCtrl_b53*>(animation), reinterpret_cast<UnkShakernautId_b53*>(&layer_c), true, false);
            layer_d = 8;
            fn_7101178564(reinterpret_cast<UnkShakernautCtrl_b53*>(animation), reinterpret_cast<UnkShakernautId_b53*>(&layer_d), true, false);
            fn_7100b8fb48(aim, &fn_710002614c(&self->owner->field_0x38), &g_unk_710164a318,
                          reinterpret_cast<UnkAimSamples_b8fb48*>(g_unk_71726f8dc8.samples_b), 0.0f, 360.0f, 1.0f);
            g_unk_71726f8dc8.done = true;
        }
    }
    fn_7101178e08(target, 11, false, false, -1.0f);
    fn_710117662c(target, 6, 0, false, false, -1.0f);

    if (found && progress >= 0.0f) {
        mode.id = 2;
        send = {0, progress};
        mask.id = base::reflection::UnkReflTypeId<base::reflection::UnkReflTypeIdTag>::id();
        CAnimationComponent_SendActionToTrack(animation, found->info->hash ? reinterpret_cast<u64>(found->info->hash) : 0, track, &mode,
                                              &g_action_blend_time_zero, &send, &mask);
    }

    g_unk_7101a57428 = -1.0f;
    UnkColliderTrack_l628720* collider = static_cast<UnkColliderTrack_l628720*>(
        fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(animation), g_unk_71726f8e08->hash));
    if (collider) {
        UnkActionRange_l628720 range = fn_710006b990(&collider->entries, fn_7100d212c8());
        UnkActionEntry_l628720** end = range.first + range.count;
        for (UnkActionEntry_l628720** it = range.first; range.count && it != end; ++it) {
            UnkActionEntry_l628720* entry = *it;
            if (!entry)
                continue;
            bool hit = false;
            for (u32 i = 0; i < entry->count_a && !hit; ++i)
                hit = entry->ids_a[i] == g_unk_71726f8e30;
            for (u32 i = 0; i < entry->count_b && !hit; ++i)
                hit = entry->ids_b[i] == g_unk_71726f8e30;
            for (u32 i = 0; i < entry->count_c && !hit; ++i)
                hit = entry->ids_c[i] == g_unk_71726f8e30;
            if (hit) {
                g_unk_7101a57428 = (collider->field_0x28 * entry->field_0x10) / static_cast<f32>(collider->field_0x24);
                break;
            }
        }
    }
    if (g_unk_7101a57428 <= -0.001f)
        g_unk_7101a57428 = 0.0f;
}
