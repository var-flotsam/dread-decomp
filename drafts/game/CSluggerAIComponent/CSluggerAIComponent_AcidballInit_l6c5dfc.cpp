// CSluggerAIComponent unit: one-time setup of the acid ball attack. Tells the owner's animation which
// attack notification value is in effect, aims the track and sends its progress, then initialises the four
// acid ball animations. Names and layouts are placeholders.
#include <algorithm>

#include "../../../src/game_s2/UnkSpitSend.h"
#include "../../../src/game_s7/UnkIter.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "reflected/CCharClassAIAttackNotificationEvent.h"
#include "types.h"

struct UnkAimAction_b8fb48;
struct UnkAimSamples_b8fb48;

const base::math::Matrix44& fn_710002614c(const base::math::Matrix44* m);
UnkTrackAction* fn_710070d500(UnkTrack* track);
void fn_7100b8fb48(UnkAimAction_b8fb48* self, const base::math::Matrix44* parent, const u64* bone, UnkAimSamples_b8fb48* out,
                   f32 start, f32 end, f32 step);

extern u64 g_unk_710164a758;
extern u64 g_unk_710164a760;
extern UnkAimSamples_b8fb48 g_unk_7172708028;
extern UnkAimSamples_b8fb48 g_unk_7172708050;
__attribute__((visibility("hidden"))) extern bool g_unk_7172708000;

struct UnkSlugEvent {
    virtual const base::reflection::CClass* GetClass();
};

// The notification values by event: the events at +0xa8 and the value of each at +0xb0.
struct UnkSlugNotifications {
    u8 pad_0x0[0xa8];
    UnkSlugEvent** events;  // 0xa8
    u32* values;            // 0xb0
    u32 count;              // 0xb8
};

struct UnkSlugTrackRef {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkSlugTrackEntry {
    u8 pad_0x0[0x38];
    UnkSlugTrackRef* ref;  // 0x38
};

struct UnkSlugBits {
    u64 field_0x0;
    u32 bits;
    explicit UnkSlugBits(u32 b) : field_0x0(0), bits(b) {}
};

struct UnkSlugFloat {
    u64 field_0x0;
    f32 value;
    explicit UnkSlugFloat(f32 v) : field_0x0(0), value(v) {}
};

struct UnkSlugOwner {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkSlugger_l6c5dfc {
    u8 pad_0x0[0x30];
    UnkSlugOwner* owner;  // 0x30
};

bool fn_71006c6274(UnkSlugger_l6c5dfc* self, const u64* name, UnkStruct_71007142e8* motion);

static inline bool InitAcidball(UnkSlugger_l6c5dfc* self) {
    if (!self->owner)
        return false;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return false;
    const u64 notification = 0xe8213fb1bac31e81;
    const u64 track = 0xf4061ff25a2163d6;
    UnkSlugNotifications* entry =
        static_cast<UnkSlugNotifications*>(fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                                                          reinterpret_cast<void*>(notification)));
    if (!entry)
        return false;

    UnkSlugEvent** it = entry->events;
    UnkSlugEvent** last = it + entry->count;
    for (; it != last; ++it) {
        if ((*it)->GetClass() == CCharClassAIAttackNotificationEvent::refl_GetClass())
            break;
    }
    u32 value;
    if (entry->events + entry->count == it)
        value = 0xbf800000;
    else
        value = entry->values[static_cast<u32>(it - entry->events)];

    UnkSlugTrackEntry* slot = static_cast<UnkSlugTrackEntry*>(fn_7101177d2c(animation, track));
    f32 progress = slot ? fn_7101177ea0(animation, track) : -1.0f;

    bool aimed = false;
    base::reflection::UnkReflTypeIdArg mode, mask, mode2, mask2;
    {
        mode.id = 2;
        UnkSlugBits desc(value);
        mask.id = base::global::timeline::AllLayers().bits;
        if (CAnimationComponent_SendActionToTrack(animation, notification, track, &mode, &g_action_blend_time_zero, &desc,
                                                  &mask)) {
            UnkTrackAction* action = fn_710070d500(CAnimationComponent_FindTrackByNameHash(animation, track));
            if (action && fn_710009d50c(action->vf_0x18(), fn_7100b8f4e8())) {
                const base::math::Matrix44* parent = reinterpret_cast<const base::math::Matrix44*>(reinterpret_cast<u8*>(self->owner) + 0x38);
                fn_7100b8fb48(reinterpret_cast<UnkAimAction_b8fb48*>(action), &fn_710002614c(parent), &g_unk_710164a758,
                              &g_unk_7172708028, 0.0f, 90.0f, 1.0f);
                fn_7100b8fb48(reinterpret_cast<UnkAimAction_b8fb48*>(action), &fn_710002614c(parent), &g_unk_710164a760,
                              &g_unk_7172708050, 0.0f, 90.0f, 1.0f);
                aimed = true;
            }
        }
    }
    if (slot && progress >= 0.0f) {
        u64 hash = slot->ref->hash;
        mode2.id = 2;
        UnkSlugFloat desc(progress);
        mask2.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, hash, track, &mode2, &g_action_blend_time_zero, &desc, &mask2);
    }
    if (!aimed)
        return false;

    u64 fromwalk_init = StringCrc64("attack_acidball_fromwalk_init", 0x1d);
    u64 init = StringCrc64("attack_acidball_init", 0x14);
    u64 fromwalk_turn_init = StringCrc64("attack_acidball_fromwalk_turn_init", 0x22);
    u64 turn_init = StringCrc64("attack_acidball_turn_init", 0x19);
    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    bool ok = fn_71006c6274(self, &fromwalk_init, &motion);
    ok &= fn_71006c6274(self, &init, &motion);
    ok &= fn_71006c6274(self, &fromwalk_turn_init, &motion);
    ok &= fn_71006c6274(self, &turn_init, &motion);
    return ok;
}

void fn_71006c5dfc(UnkSlugger_l6c5dfc* self) {
    if (g_unk_7172708000)
        return;
    g_unk_7172708000 = InitAcidball(self);
}
