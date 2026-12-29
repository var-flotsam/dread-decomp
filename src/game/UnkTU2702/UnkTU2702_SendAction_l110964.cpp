// Unit 2702 (tools/tu_map.py, CAIComponent): sends the owner's (+0x30) animation (+0x220) the id
// `id` under `*kind` with `*mode` and the values `a` and `b`; when the owner has a
// CCharClassSetAnimStateTrack record whose sources name a track the animation has, the id's name
// followed by those sources is sent instead. Says whether the send went through.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU2702.h"
#include "reflected/CCharClassSetAnimStateTrack.h"
#include "game/UnkActionSend.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkTrackOwner_l110964 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkTrackAI_l110964 {
    u8 pad_0x0[0x30];
    UnkTrackOwner_l110964* owner;  // 0x30
};

// The id's text, counting the read.
static inline const CRntString* UseText(const CStrId& id) {
    ++id.data->reads;
    return &id.data->String();
}

// A blend over `time` that takes in every bone.
static inline ActionBlendTime BlendOver(AnimTime time) { return ActionBlendTime{kNoBoneMask, time}; }

bool fn_7101110964(UnkInPathPatrolAI_l38ce9c* ai, const CStrId* id, const UnkAnimKey_l38ce9c* key,
                   const UnkAnimFlags_l38ce9c* flags, f32 a, f32 b) {
    UnkTrackAI_l110964* self = reinterpret_cast<UnkTrackAI_l110964*>(ai);
    const u64* kind = reinterpret_cast<const u64*>(key);
    const u32* mode = reinterpret_cast<const u32*>(flags);
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return false;
    UnkTrackQuery query;
    query.cls = fn_7100c4c1b8();
    query.result = nullptr;
    query.value = -1.0f;
    fn_710117b08c(self->owner->animation, &query);
    if (query.result) {
        const CRntString* name = UseText(*id);
        UnkTunableLine full;
        CRntString_Assign(full.Str(), name);
        const CRntString* sources = UseText(static_cast<CCharClassSetAnimStateTrack*>(query.result)->sAnimState);
        UnkTunableLine suffix;
        CRntString_Assign(suffix.Str(), sources);
        CRntString_Append(full.Str(), suffix.Str());
        u64 hash = full.Str()->key;
        if (fn_7101176e78(reinterpret_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(hash),
                          nullptr)) {
            return UnkSendAction(animation, hash, *kind, *mode, BlendOver(AnimTime{a, kAnimTimeSeconds}),
                                 AnimTimeRef{kAnimTimeAbsolute, kAnimTimeFrames, b},
                                 base::global::timeline::AllLayers().bits);
        }
    }
    return UnkSendAction(animation, id->data->Key(), *kind, *mode, BlendOver(AnimTime{a, kAnimTimeSeconds}),
                         AnimTimeRef{kAnimTimeAbsolute, kAnimTimeFrames, b},
                         base::global::timeline::AllLayers().bits);
}
