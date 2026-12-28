// CSamusMovementState::CParams's unit (tools/tu_map.py): starts a movement state's turn. When the owner's
// animation has a tweak-turn track, the track fills a transition that is played; otherwise the state's own
// action is sent with mode 2 (or 0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkActionSend.h"
#include "types.h"

// The tweak-turn track that fills the transition in.
struct UnkTurnTrack_l9b13a8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);

    u8 pad_0x8[0x2c];
    bool field_0x34;
};
static_assert(__builtin_offsetof(UnkTurnTrack_l9b13a8, field_0x34) == 0x34, "layout");

struct UnkTurnMovement_l9b13a8 {
    void** vtable;
    u8 pad_0x8[0x5c];
    u8 field_0x64[4];

    void vf_0x208(void* arg) {
        reinterpret_cast<void (*)(UnkTurnMovement_l9b13a8*, void*)>(vtable[0x208 / 8])(this, arg);
    }
};

struct UnkTurnOwner_l9b13a8 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    void* field_0x2a8;  // 0x2a8
};

struct UnkTurnState_l9b13a8 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkTurnOwner_l9b13a8* owner;        // 0x30
    UnkTurnMovement_l9b13a8* movement;  // 0x38
    u8 pad_0x40[0x119];
    bool field_0x159;  // 0x159

    u64 vf_0x148() { return reinterpret_cast<u64 (*)(UnkTurnState_l9b13a8*)>(vtable[0x148 / 8])(this); }
    void vf_0x150(const s64* id) {
        reinterpret_cast<void (*)(UnkTurnState_l9b13a8*, const s64*)>(vtable[0x150 / 8])(this, id);
    }
};
static_assert(__builtin_offsetof(UnkTurnState_l9b13a8, field_0x159) == 0x159, "layout");

void fn_710083a3a0(void* component);

static const u64 kTurnKind = 0xf4061ff25a2163d6ull;

bool fn_71009b13a8(UnkTurnState_l9b13a8* self, bool flag) {
    UnkTrackQuery query = {fn_7100d34868(), nullptr, -1.0f};
    UnkAnimationComponent* animation = self->owner->animation;
    if (animation)
        fn_710117b08c(animation, &query);
    if (animation && query.result) {
        ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
        UnkTurnTrack_l9b13a8* track = reinterpret_cast<UnkTurnTrack_l9b13a8*>(query.result);
        track->vf_0x18(&request);
        if (request.action == -1)
            return false;
        if (flag)
            request.insertFlags.bits |= 1;
        if (!CAnimationComponent_SendActionRequestRecordToTrack(
                reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
                reinterpret_cast<const UnkRequest_7101176ea8*>(&request), kTurnKind))
            return false;
        self->vf_0x150(&request.action);
        if (reinterpret_cast<UnkTurnTrack_l9b13a8*>(query.result)->field_0x34)
            self->movement->vf_0x208(self->movement->field_0x64);
    } else {
        s64 id = self->vf_0x148();
        u32 mode = flag ? 2 : 0;
        if (!UnkSendAction(self->owner->animation, id, kTurnKind, mode, base::global::timeline::AllLayers().bits))
            return false;
        self->vf_0x150(&id);
    }
    self->field_0x159 = false;
    if (void* component = self->owner->field_0x2a8)
        fn_710083a3a0(component);
    return true;
}
