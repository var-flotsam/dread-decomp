// Unit 1345: the mushroom platform's state check. With a can-retract track playing, the track is told of a
// transition and the machine goes to state 3; otherwise it goes to state 2 when the player or the tracked
// collider touches the platform. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/AnimTime.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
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

struct UnkDesc16_l88b368 {
    u64 a, b;
};

// A transition: an id (-1 for none), a blend time, a time reference and a layer mask.
struct UnkTransition_l88b368 {
    s64 id;
    UnkDesc16_l88b368 desc;
    AnimTimeRef blend;
    u32 field_0x24;
    u32 mask;

    UnkTransition_l88b368(UnkDesc16_l88b368 d, AnimTimeRef b, u32 m)
        : id(-1), desc(d), blend(b), field_0x24(0), mask(m) {}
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

struct UnkMachine_l88b368;

struct UnkState_l88b368 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void OnEnter(s32 previous);
    virtual void OnExit(s32 next);

    UnkMachine_l88b368* machine;
    u32 id;
};

struct UnkMachine_l88b368 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkState_l88b368* previous, UnkState_l88b368* next);
    virtual void OnExited(UnkState_l88b368* current, UnkState_l88b368* next);

    void* owner;
    UnkState_l88b368* current;
    UnkState_l88b368* previous;
    u32 count;
    u32 states[0x20];  // UnkState_l88b368* entries, 4-byte aligned
    u32 pending;
    bool busy;

    UnkState_l88b368** States() { return reinterpret_cast<UnkState_l88b368**>(states); }

    // Looks up the registered state with `id`.
    bool Find(u32 id, UnkState_l88b368*& out) {
        UnkState_l88b368** p = States();
        UnkState_l88b368** end = p + count;
        while (p != end && (*p)->id != id)
            ++p;
        if (p == end)
            return false;
        out = *p;
        return out != nullptr;
    }

    void SwitchTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkState_l88b368* next;
        if (!Find(id, next))
            return;
        if (current) {
            current->OnExit(id);
            OnExited(current, next);
        }
        previous = current;
        current = next;
        next->OnEnter(previous ? previous->id : 0x7fffffff);
        OnEntered(previous, next);
    }

    void Request(u32 id) {
        pending = id;
        if (busy)
            return;
        SwitchTo(id);
        pending = 0x7fffffff;
    }
};

struct UnkPlatform_l88b368 {
    u8 pad_0x0[0x30];
    UnkOwner_l88b368* owner;  // 0x30
    u8 pad_0x38[0x208];
    u8 box[0x10];  // 0x240
    u8 pad_0x250[0x10];
    UnkMachine_l88b368 machine;  // 0x260
};
static_assert(__builtin_offsetof(UnkPlatform_l88b368, machine) == 0x260, "layout");

struct UnkTimerSm_b60;
bool fn_710088b7dc(UnkTimerSm_b60* platform);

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
        UnkTransition_l88b368 transition(*reinterpret_cast<const UnkDesc16_l88b368*>(&g_action_blend_time_default),
                                         g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
        reinterpret_cast<UnkTrackSink_l88b368*>(query.result)->Receive(&transition);
        if (animation) {
            base::reflection::UnkReflTypeIdArg mode;
            mode.id = 0;
            base::reflection::UnkReflTypeIdArg mask;
            mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, 0xb12cbc38a8207d70, 0xf4061ff25a2163d6, &mode,
                                                  &g_action_blend_time_default, &transition.blend, &mask);
        }
        self->machine.Request(3);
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
        if (touching)
            self->machine.Request(2);
    }
}
