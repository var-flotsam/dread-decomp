// Unit 1452: while the grapple point is a CCharClassGrapplePointComponent, plays the owner's wide drag action:
// the one the point names, or the default one as the CCharClassTweakGrappleDragActionTrack changes it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMask.h"
#include "game/UnkTU1450.h"
#include "game/UnkTrackRecord_ovb0082.h"
#include "reflected/CCharClassGrapplePointComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkStruct_7101176ea8;
struct UnkRequest_7101176ea8;

// A request's flags (an 8-byte slot when built as a temporary).
struct alignas(8) UnkAltFlags_ovb0115 {
    u32 value;
    UnkAltFlags_ovb0115() { value = 0; }
};

// An animation request with a name: an ActionInsertRequest's fields (spelled out, as fn_71007121e0 fills
// them in) followed by the name.
struct UnkAltNamedRequest_ovb0115;
void fn_71007121e0(UnkAltNamedRequest_ovb0115* self, const CStrId& name, const UnkAltFlags_ovb0115& flags, ActionBlendTime time,
                   AnimTimeRef start);
struct UnkAltNamedRequest_ovb0115 {
    u64 action;
    ActionBlendTime time;  // 0x8
    AnimTimeRef start;     // 0x18
    u32 insertFlags;       // 0x24
    u32 layers;           // 0x28
    u8 pad_0x2c[4];
    union {
        CStrId name;  // 0x30
    };

    UnkAltNamedRequest_ovb0115(const CStrId& name, const UnkAltFlags_ovb0115& flags, ActionBlendTime time,
                               AnimTimeRef start) {
        fn_71007121e0(this, name, flags, time, start);
    }
    // The name's release, decrement and test in two steps.
    ~UnkAltNamedRequest_ovb0115() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (name.data && name.data != &pool->empty) {
                --name.data->ref_count;
                if (name.data->ref_count == 0) {
                    StringPool_Release(pool, name.data);
                    pool = g_string_pool;
                }
            }
            name.data = &pool->empty;
        }
    }
};

struct UnkGrappleSource_l981c6c {
    u8 pad_0x0[0x10];
    CCharClassGrapplePointComponent* point;  // 0x10
};

struct UnkAnimOwner_l981c6c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

// The id table's entry this function reads that its header has no member for.
struct UnkGrappleIds_l981c6c {
    u8 pad_0x0[0x1258];
    CStrId field_0x1258;
};

static inline UnkAnimationComponent* Animation(UnkUnit1452_b56* self) {
    return reinterpret_cast<UnkAnimOwner_l981c6c*>(fn_710097f1b8(self))->animation;
}

// An ActionInsertRequest whose two flag sets are copied by their own copy constructors.
struct UnkActionRequest_l981c6c {
    s64 action;
    ActionBlendTime time;  // 0x8
    AnimTimeRef start;     // 0x18
    UnkMask insert_flags;  // 0x24
    UnkMask layers;        // 0x28
};
static_assert(sizeof(UnkActionRequest_l981c6c) == sizeof(ActionInsertRequest), "layout");

// Plays an action on the main track, with bit 0 of the insert flags set when `flag` is.
static inline void Play(UnkUnit1452_b56* self, const UnkActionRequest_l981c6c& request, bool flag) {
    UnkAnimationComponent* animation = Animation(self);
    UnkActionRequest_l981c6c play = request;
    play.insert_flags.bits |= flag ? 0x11 : 0x10;
    CAnimationComponent_SendActionRequestRecordToTrack(reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                                                       reinterpret_cast<const UnkRequest_7101176ea8*>(&play),
                                                       0xf4061ff25a2163d6);
}

// Plays a named request, which ends here.
static inline void PlayRequest(UnkUnit1452_b56* self, UnkAltNamedRequest_ovb0115 request, bool flag) {
    Play(self, reinterpret_cast<const UnkActionRequest_l981c6c&>(request), flag);
}

// Plays the action `name`.
static inline void PlayNamed(UnkUnit1452_b56* self, const CStrId& name, bool flag) {
    PlayRequest(self,
                UnkAltNamedRequest_ovb0115(CStrId(name), UnkAltFlags_ovb0115(), ActionInsertRequest::DefaultTime(),
                                           ActionInsertRequest::DefaultStart()),
                flag);
}

// Lets the track the query finds change the request; false when there is none.
static inline bool ChangeByTrack(UnkUnit1452_b56* self, UnkTrackQuery query, ActionInsertRequest* request) {
    if (!fn_710117b08c(Animation(self), &query))
        return false;
    reinterpret_cast<UnkTrackRecord_ovb0082*>(query.result)->vf_0x18(request);
    return true;
}

// CLEANUP(steering): union: the request's name is read again after its count is lowered
void fn_7100981c6c(UnkUnit1452_b56* self, bool flag) {
    UnkGrappleSource_l981c6c* source = reinterpret_cast<UnkGrappleSource_l981c6c*>(fn_710097f1e0(self));
    if (!source)
        return;
    CCharClassGrapplePointComponent* point = source->point;
    if (!point || !fn_710009d50c(point->refl_GetDynamicClass(), CCharClassGrapplePointComponent::refl_GetClass()))
        return;

    if (CStrId(point->sGrappleDragWide).data != &g_string_pool->empty) {
        PlayNamed(self, point->sGrappleDragWide, flag);
    } else {
        u64 id = reinterpret_cast<const UnkGrappleIds_l981c6c&>(GameManagerIdTable()).field_0x1258.data->Key();
        ActionBlendTime time = ActionInsertRequest::DefaultTime();
        AnimTimeRef start = ActionInsertRequest::DefaultStart();
        u32 mask = base::global::timeline::AllLayers().bits;
        ActionInsertRequest request(id, time, start, 0, mask);
        if (ChangeByTrack(self, UnkTrackQuery{fn_7100c596dc(), nullptr, -1.0f}, &request))
            flag = true;
        Play(self, reinterpret_cast<const UnkActionRequest_l981c6c&>(request), flag);
    }
}
