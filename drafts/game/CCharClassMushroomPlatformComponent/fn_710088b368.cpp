// Unit 1345 (tools/tu_map.py): the mushroom platform's check of its state machine at +0x260: when the owner's
// animation has a can-retract track, that track is told of a transition and the machine goes to state 3 (when the
// player stands on the platform); otherwise it goes to state 2 when the player or the tracked collider touches
// the platform. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkSmMachine_b60.h"
#include "game/UnkSmState_b60.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU1730.h"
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

struct __attribute__((packed, aligned(4))) UnkTrackBlend {
    u64 kind;
    f32 value;
};
static_assert(sizeof(UnkTrackBlend) == 0xc, "UnkTrackBlend layout");

struct UnkDesc16_l88b368 {
    u64 a, b;
};

// A transition: an id (-1 for none), the two descriptors of UnkSpitSend.h and a mask.
struct UnkTransition_l88b368 {
    s64 id;
    UnkDesc16_l88b368 desc;
    UnkTrackBlend blend;
    u32 field_0x24;
    u32 mask;

    UnkTransition_l88b368(UnkDesc16_l88b368 d, UnkTrackBlend b, u32 m) : id(-1), desc(d), blend(b), field_0x24(0), mask(m) {}
    UnkTransition_l88b368()
        : UnkTransition_l88b368(*reinterpret_cast<const UnkDesc16_l88b368*>(&g_unk_710164b958),
                                *reinterpret_cast<const UnkTrackBlend*>(&g_unk_7172769740), UnkAll_SpitSend().value) {}
};
static_assert(sizeof(UnkTransition_l88b368) == 0x30, "layout");

struct UnkTrackSink_l88b368 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void Receive(const UnkTransition_l88b368* transition);
};

struct UnkShape_l88b368 {
    virtual void vf_0x0();
    u8 pad_0x8[0x40 - 0x8];
    u8 geometry[0x20];  // 0x40
    bool dirty;         // 0x60
    void Update() {
        typedef void (*Fn)(UnkShape_l88b368*);
        (*reinterpret_cast<Fn**>(this))[0x98 / 8](this);
    }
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
    UnkSmMachine_b60 machine;  // 0x260
};
static_assert(__builtin_offsetof(UnkPlatform_l88b368, machine) == 0x260, "layout");

// Switches the machine to state `id` and clears the pending id.
static inline void SwitchState_l88b368(UnkSmMachine_b60* self, u32 id, UnkSmState_b60* current) {
    if (!current || current->id != id) {
        UnkSmState_b60* found = FindStateById(self->states, self->count, id);
        if (found) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, found);
            }
            self->previous = self->current;
            self->current = found;
            s32 previous_id = self->previous ? self->previous->id : 0x7fffffff;
            found->vf_0x10(previous_id);
            self->vf_0x20(self->previous, found);
        }
    }
    self->pending = 0x7fffffff;
}

static inline void RequestState_l88b368(UnkSmMachine_b60* self, u32 id) {
    self->pending = id;
    if (self->busy)
        return;
    SwitchState_l88b368(self, id, self->current);
}

struct UnkTimerSm_b60;  // src/game/UnkStateMachineSet_b60.cpp
bool fn_710088b7dc(UnkTimerSm_b60* platform);

void fn_710088b368(UnkPlatform_l88b368* self) {
    UnkTrackQuery query;
    query.cls = fn_7100bf7308();
    query.result = nullptr;
    query.value = -1.0f;
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
    fn_710117b08c(self->owner->animation, &query);
    UnkAnimationComponent* animation = self->owner ? self->owner->animation : nullptr;

    if (query.result) {
        if (!fn_710088b7dc(reinterpret_cast<UnkTimerSm_b60*>(self)))
            return;
        UnkTransition_l88b368 transition;
        reinterpret_cast<UnkTrackSink_l88b368*>(query.result)->Receive(&transition);
        if (animation) {
            mode.id = 0;
            mask.id = UnkAll_SpitSend().value;
            CAnimationComponent_SendActionToTrack(animation, 0xb12cbc38a8207d70, 0xf4061ff25a2163d6, &mode,
                                                  &g_unk_710164b958, &transition.blend, &mask);
        }
        RequestState_l88b368(&self->machine, 3);
    } else {
        bool touching = false;
        UnkPlayer_l88b368* player = reinterpret_cast<UnkPlayer_l88b368*>(fn_7100dec788(g_unk_7101d47310));
        if (player && player->movement) {
            UnkShape_l88b368* shape = reinterpret_cast<UnkShape_l88b368*>(fn_7100976588(player->movement));
            if (shape) {
                UnkContactBuffer<4> contacts;
                contacts.count = 0;
                if (shape->dirty)
                    shape->Update();
                touching = fn_710012b330(reinterpret_cast<const UnkBox2D*>(self->box), shape->geometry, &contacts, true);
            }
        }
        UnkGameManagerSub_0x608* scenario = g_unk_7101d47310->field_0x608;
        if (scenario) {
            void* tracker = scenario->field_0x820;
            if (tracker) {
                UnkCollisionContainer* collision = self->owner->collision;
                if (collision) {
                    UnkCollisionObject* object = fn_71008640a4(collision, &g_unk_717272c198);
                    if (object)
                        touching = touching | fn_7100d5bfbc(static_cast<UnkTree*>(tracker), 0x2000,
                                                            reinterpret_cast<UnkBvhCollider*>(object), nullptr, 0);
                }
            }
        }
        if (!touching)
            return;
        RequestState_l88b368(&self->machine, 2);
    }
}
