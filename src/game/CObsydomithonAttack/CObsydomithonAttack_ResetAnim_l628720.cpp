// CObsydomithonAttack's unit (tools/tu_map.py unit 945): once, resets the owner's animation layers and samples
// its aim action, then reads the collider-state track's ratio into a global. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/AnimTime.h"
#include "game/CAIAimAction.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "types.h"

using base::global::CStrId;
using base::math::Matrix44;

struct UnkActionEntries;
struct UnkActionEntry;

struct UnkActionRange {
    UnkActionEntry** first;
    s64 count;

    UnkActionRange() : first(nullptr), count(0) {}
    UnkActionRange(const UnkActionRange& other) : first(other.first), count(other.count) {}
};

// The entries filed under `key` in `entries` (fn_710006b990).
UnkActionRange fn_710006b990(UnkActionEntries* entries, u64 key);

struct UnkIdList_l628720 {
    CStrId* ids;
    u32 count;
    u8 pad_0xc[0x74];
};

struct UnkColliderEntry_l628720 {
    u8 pad_0x0[0x10];
    f32 frame;  // 0x10
    u8 pad_0x14[0xc];
    UnkIdList_l628720 lists[3];  // 0x20

    // Whether one of the entry's lists names the id whose string is `name`.
    bool Has(const void* name) const {
        for (const UnkIdList_l628720& list : lists)
            for (u32 i = 0; i < list.count; ++i)
                if (list.ids[i].data == name)
                    return true;
        return false;
    }
};

// Walks a run of entries, skipping the empty slots.
struct UnkEntryIter_l628720 {
    UnkColliderEntry_l628720** it;
    UnkColliderEntry_l628720** end;

    // True with `it` on an entry, false at the end.
    bool FindLive() {
        while (it != end) {
            if (*it)
                return true;
            ++it;
        }
        return false;
    }
};

struct UnkColliderTrack_l628720 {
    u8 pad_0x0[0x24];
    s32 frameCount;  // 0x24
    f32 length;      // 0x28
    u8 pad_0x2c[0x144];
    u8 entries[1];  // 0x170

    UnkActionRange EntriesOfClass(const base::reflection::CClass* cls) {
        return fn_710006b990(reinterpret_cast<UnkActionEntries*>(entries), reinterpret_cast<u64>(cls));
    }
};

struct UnkAimTrackAnimation_l628720 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkAimTrack_l628720 {
    u8 pad_0x0[0x38];
    UnkAimTrackAnimation_l628720* animation;  // 0x38
};

struct UnkAimSampleBuffer_l628720 {
    u8 data[0x28];
};

struct UnkAimGlobals_l628720 {
    u8 done;  // bit 0
    u8 pad_0x1[0x6f];
    UnkAimSampleBuffer_l628720 closed;  // 0x70
    UnkAimSampleBuffer_l628720 open;    // 0x98
};

__attribute__((visibility("hidden"))) extern UnkAimGlobals_l628720 g_unk_71726f8dc8;
extern CStrId g_unk_71726f8e08 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726f8e30 __attribute__((visibility("hidden")));
extern u64 g_unk_710164a318;
extern f32 g_unk_7101a57428;

struct UnkActor_l628720 {
    u8 pad_0x0[0x38];
    u8 transform[0x1e8];               // 0x38
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkAttack_l628720 {
    u8 pad_0x0[0x8];
    UnkActor_l628720* owner;  // 0x8
};

static inline void LayerOff(UnkAnimationComponent* animation, UnkFlags_7101176ea8 layer, bool a) {
    fn_71011785a8(reinterpret_cast<UnkShakernautCtrl_b53*>(animation),
                  reinterpret_cast<const UnkShakernautId_b53*>(&layer), a, false);
}

static inline void LayerOn(UnkAnimationComponent* animation, UnkFlags_7101176ea8 layer, bool a) {
    fn_7101178564(reinterpret_cast<UnkShakernautCtrl_b53*>(animation),
                  reinterpret_cast<const UnkShakernautId_b53*>(&layer), a, false);
}

// Samples the aim action over a full turn into `out`.
static inline void SampleAim(UnkAttack_l628720* self, UnkAimAction_b8fb48* aim, UnkAimSampleBuffer_l628720* out) {
    fn_7100b8fb48(aim, &fn_710002614c(reinterpret_cast<const Matrix44*>(self->owner->transform)), &g_unk_710164a318,
                  reinterpret_cast<UnkAimSamples_b8fb48*>(out), 0.0f, 360.0f, 1.0f);
}

void fn_7100628720(UnkAttack_l628720* self) {
    if (g_unk_71726f8dc8.done & 1)
        return;
    if (!self->owner)
        return;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return;
    const u64 track = 0xf4061ff25a2163d6;
    UnkAimTrack_l628720* found = static_cast<UnkAimTrack_l628720*>(fn_7101177d2c(animation, track));
    f32 time = found ? fn_7101177ea0(animation, track) : -1.0f;
    UnkActorTarget* target = reinterpret_cast<UnkActorTarget*>(animation);

    LayerOff(animation, 8, false);
    LayerOn(animation, 4, true);
    fn_7101178e08(target, 6, false, false, -1.0f);
    fn_710117662c(target, 11, 0, false, false, -1.0f);
    UnkSendAction(animation, 0x8d045f916fcc75ad, track, 2, g_action_blend_time_zero, g_anim_time_ref_start,
                  base::global::timeline::AllLayers().bits);

    UnkTrackAction* action = fn_710070d500(CAnimationComponent_FindTrackByNameHash(animation, track));
    if (action && fn_710009d50c(action->vf_0x18(), fn_7100b8f4e8())) {
        UnkAimAction_b8fb48* aim = reinterpret_cast<UnkAimAction_b8fb48*>(action);
        SampleAim(self, aim, &g_unk_71726f8dc8.closed);
        LayerOff(animation, 4, true);
        LayerOn(animation, 8, true);
        SampleAim(self, aim, &g_unk_71726f8dc8.open);
        g_unk_71726f8dc8.done = 1;
    }
    fn_7101178e08(target, 11, false, false, -1.0f);
    fn_710117662c(target, 6, 0, false, false, -1.0f);

    if (found && time >= 0.0f) {
        u64 hash = found->animation->hash;
        UnkSendAction(animation, hash, track, 2, g_action_blend_time_zero,
                      AnimTimeRef{kAnimTimeAbsolute, kAnimTimeFrames, time}, base::global::timeline::AllLayers().bits);
    }

    g_unk_7101a57428 = -1.0f;
    UnkColliderTrack_l628720* collider = static_cast<UnkColliderTrack_l628720*>(
        fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                      reinterpret_cast<void*>(g_unk_71726f8e08.data->Key())));
    if (collider) {
        UnkActionRange range = collider->EntriesOfClass(fn_7100d212c8());
        if (range.count) {
            UnkColliderEntry_l628720** first = reinterpret_cast<UnkColliderEntry_l628720**>(range.first);
            const void* name = g_unk_71726f8e30.data;
            UnkEntryIter_l628720 entry = {first, first + range.count};
            for (; entry.FindLive(); ++entry.it) {
                if ((*entry.it)->Has(name)) {
                    g_unk_7101a57428 = collider->length * (*entry.it)->frame / collider->frameCount;
                    break;
                }
            }
        }
    }
    if (!(g_unk_7101a57428 > -0.001f))
        g_unk_7101a57428 = 0.0f;
}
