// CCharClassMushroomPlatformComponent's unit (tools/tu_map.py unit 1345): the platform's state check. With a
// can-retract track playing, the track is sent a request and the machine goes to state 3; otherwise it goes to
// state 2 when the player or the tracked collider touches the platform.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../CSensorDoorComponent/UnkDoorStateMachine_b58.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/malloc.h"
#include "types.h"

struct UnkPlayer;
struct UnkFlagged;
struct UnkShape;
struct UnkBox2D;
struct UnkContactPoint_ov110 {
    u8 data[0x2c];
};
template <u32 N>
struct UnkContactBuffer {
    u32 count;
    UnkContactPoint_ov110 points[N];
};

extern base::global::CStrId g_unk_717272c198 __attribute__((visibility("hidden")));

struct UnkTrackSink_l88b368 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void Receive(const ActionInsertRequest* request);
};

struct UnkShape_l88b368 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void Update();

    u8 pad_0x8[0x40 - 0x8];
    u8 geometry[0x20];  // 0x40
    bool dirty;         // 0x60
};

struct UnkPlayer_l88b368 {
    u8 pad_0x0[0x200];
    UnkFlagged* movement;  // 0x200
};

struct UnkOwner_l88b368 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a0 - 0x228];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkPlatform_l88b368 {
    u8 pad_0x0[0x30];
    UnkOwner_l88b368* owner;  // 0x30
    u8 pad_0x38[0x208];
    u8 box[0x10];  // 0x240
    u8 pad_0x250[0x10];
    UnkDoorStateMachine_b58 machine;  // 0x260
};
static_assert(__builtin_offsetof(UnkPlatform_l88b368, machine) == 0x260, "layout");

struct UnkTimerSm_b60;
bool fn_710088b7dc(UnkTimerSm_b60* platform);

// Whether the shape, brought up to date, touches the box.
static inline bool Touches(const u8* box, UnkShape_l88b368* shape, UnkContactBuffer<4>& contacts) {
    contacts.count = 0;
    if (shape->dirty)
        shape->Update();
    return fn_710012b330(reinterpret_cast<const UnkBox2D*>(box), shape->geometry, &contacts, true);
}

static inline bool PlayerTouches(UnkPlatform_l88b368* self, UnkContactBuffer<4>& contacts) {
    auto* player = reinterpret_cast<UnkPlayer_l88b368*>(fn_7100dec788(g_unk_7101d47310));
    if (!player || !player->movement)
        return false;
    auto* shape = reinterpret_cast<UnkShape_l88b368*>(fn_7100976588(player->movement));
    return shape && Touches(self->box, shape, contacts);
}

void fn_710088b368(UnkPlatform_l88b368* self) {
    UnkTrackQuery query;
    query.cls = fn_7100bf7308();
    query.result = nullptr;
    query.value = -1.0f;
    fn_710117b08c(self->owner->animation, &query);
    UnkAnimationComponent* animation = self->owner ? self->owner->animation : nullptr;

    if (query.result) {
        if (!fn_710088b7dc(reinterpret_cast<UnkTimerSm_b60*>(self)))
            return;
        ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
        reinterpret_cast<UnkTrackSink_l88b368*>(query.result)->Receive(&request);
        if (animation)
            UnkSendAction(animation, 0xb12cbc38a8207d70, 0xf4061ff25a2163d6, 0, g_action_blend_time_default, request.start,
                          base::global::timeline::AllLayers().bits);
        RequestState_b58(&self->machine, 3);
    } else {
        UnkContactBuffer<4> contacts;
        bool touching = PlayerTouches(self, contacts);
        UnkGameManagerSub_0x608* scenario = g_unk_7101d47310->field_0x608;
        if (void* tracker = scenario ? scenario->field_0x820 : nullptr) {
            UnkCollisionContainer* collision = self->owner->collision;
            UnkCollisionObject* object = collision ? fn_71008640a4(collision, &g_unk_717272c198) : nullptr;
            if (object)
                touching |= fn_7100d5bfbc(static_cast<UnkTree*>(tracker), 0x2000,
                                          reinterpret_cast<UnkBvhCollider*>(object), nullptr, 0);
        }
        if (touching)
            RequestState_b58(&self->machine, 2);
    }
}
