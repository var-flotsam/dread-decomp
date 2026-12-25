// Unit 1445 (CCharacterMovement): builds the owner's fall-end animation request: the fall-end track fills it
// when one plays, else its id is the AI's or the id table's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "game/UnkGameManagerIdTable.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

// The track that fills the request in.
struct UnkFallEndTrack_l9784b4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
};

struct UnkFallEndActor_l9784b4;

// Gives the name of the animation to play.
struct UnkFallEndNamer_l9784b4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual const base::global::CStrId& vf_0x48(UnkFallEndActor_l9784b4* actor);
};

struct UnkFallEndAI_l9784b4 {
    u8 pad_0x0[0x1610];
    UnkFallEndNamer_l9784b4* namer;  // 0x1610
};

struct UnkFallEndActor_l9784b4 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkFallEndAI_l9784b4* ai;  // 0x240
};

struct UnkCharacterMovement_l9784b4 {
    u8 pad_0x0[0x30];
    UnkFallEndActor_l9784b4* actor;  // 0x30
};


ActionInsertRequest fn_71009784b4(UnkCharacterMovement_l9784b4* self) {
    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);

    UnkTrackQuery query = {fn_7100d2ffa8(), nullptr, -1.0f};
    UnkAnimationComponent* animation = self->actor->animation;
    if (animation)
        fn_710117b08c(animation, &query);
    if (query.result) {
        reinterpret_cast<UnkFallEndTrack_l9784b4*>(query.result)->vf_0x18(&request);
    } else {
        UnkFallEndActor_l9784b4* actor = self->actor;
        if (actor->ai && actor->ai->namer)
            request.action = actor->ai->namer->vf_0x48(actor).data->Key();
        else
            request.action = GameManagerIdTable().field_0xfe8.data->Key();
    }
    return request;
}
