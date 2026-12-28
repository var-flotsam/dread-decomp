// behaviortree::CInPathPatrolAction's unit: the start step. Runs the base start, takes the owner's AI,
// navigation and animation, sets up its callbacks, picks a wait and listens to the animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/behaviortree/CBehavior.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern "C" int rand();

char* fn_710038d50c(char* p0);
struct UnkHandler_38d520;
struct UnkMessage;
u32 fn_710038d520(UnkHandler_38d520* self, UnkMessage* message);

struct UnkInPathPatrolAI_l38b470 {
    u8 pad_0x0[0x1468a];
    bool field_0x1468a;
};

struct UnkInPathPatrolOwner_l38b470 {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkInPathPatrolAI_l38b470* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    void* navigation;  // 0x298
};

// A listener on an animation: the callback with its context, and the weak handle of what it listens to.
struct UnkInPathPatrolLink_l38b470 {
    u8 pad_0x0[0x8];
    void* context;
    void* callback;
    UnkWeakRef ref;  // 0x18

    // Stops listening to the animation the handle points at, and drops the handle.
    void Detach() {
        if (WeakHandle* h = ref.handle) {
            if (UnkWeakTarget* target = h->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    // Listens to `animation` instead.
    void Attach(UnkWeakTarget* animation) {
        Detach();
        fn_7100316018(animation, &ref);
        fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
    }
};

// What the patrol waits on: the function it calls, with its object, and where it stands.
struct UnkInPathPatrolStep_l38b470 {
    void* object;    // 0x0
    void* callback;  // 0x8
    bool field_0x10;
    u8 pad_0x11[3];
    u32 state;  // 0x14

    void Set(void* new_object, void* new_callback) {
        object = new_object;
        callback = new_callback;
        field_0x10 = false;
        state = 2;
    }
};

struct UnkInPathPatrol_l38b470 {
    u8 pad_0x0[0x18];
    UnkInPathPatrolOwner_l38b470* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkInPathPatrolAI_l38b470* ai;  // 0x30
    void* navigation;               // 0x38
    UnkInPathPatrolStep_l38b470 step;  // 0x40
    u8 pad_0x58[0x10];
    base::global::CStrId anim;       // 0x68
    base::global::CStrId next_anim;  // 0x70
    u8 min_property[0x8];            // 0x78, a string id
    u8 max_property[0x8];            // 0x80, a string id
    u8 pad_0x88[0x12];
    bool has_anim;  // 0x9a
    u8 pad_0x9b;
    f32 wait;   // 0x9c
    f32 timer;  // 0xa0
    bool dirty;  // 0xa4
    bool field_0xa5;
    u8 pad_0xa6[2];
    UnkInPathPatrolLink_l38b470 link;  // 0xa8
};
static_assert(__builtin_offsetof(UnkInPathPatrol_l38b470, link.ref) == 0xc0, "layout");
static_assert(__builtin_offsetof(UnkInPathPatrol_l38b470, wait) == 0x9c, "layout");

static inline bool IsAbout(f32 v, f32 target) {
    return v - 0.001f <= target && v + 0.001f >= target;
}

// Picks the wait at random between the two blackboard values (both positive, or both -1); -1 otherwise.
static inline void PickWait(UnkInPathPatrol_l38b470* self) {
    f32 lo = -2.0f;
    fn_7100394e2c(reinterpret_cast<UnkSelf*>(self), self->min_property, &lo);
    f32 hi = -2.0f;
    fn_7100394e2c(reinterpret_cast<UnkSelf*>(self), self->max_property, &hi);
    f32 min = lo;
    f32 max = hi;
    f32 wait;
    if ((min > 0.0f && max > 0.0f) || (IsAbout(min, -1.0f) && IsAbout(max, -1.0f))) {
        f32 r = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
        wait = min + (max - min) * r;
    } else {
        wait = -1.0f;
    }
    self->wait = wait;
    self->dirty = false;
    self->timer = -1.0f;
}

void fn_710038b470(UnkInPathPatrol_l38b470* self) {
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    self->wait = -1.0f;
    self->timer = -1.0f;
    self->has_anim = self->anim.data != &g_string_pool->empty;
    UnkInPathPatrolOwner_l38b470* owner = self->owner;
    if (!(self->ai = owner->ai))
        return;
    if (!(self->navigation = owner->navigation))
        return;
    UnkStruct_7101176ea8* animation = owner->animation;
    if (!animation)
        return;
    if (self->has_anim) {
        if (!fn_7101176e78(animation, reinterpret_cast<void*>(self->anim.data->Key()), nullptr))
            return;
        if (!fn_7101176e78(animation, reinterpret_cast<void*>(self->next_anim.data->Key()), nullptr))
            return;
    }
    UnkInPathPatrolAI_l38b470* ai = self->ai;
    self->step.Set(self, reinterpret_cast<void*>(fn_710038d50c));
    if (ai->field_0x1468a) {
        self->step.state = 3;
        ai->field_0x1468a = false;
    }
    if (self->has_anim)
        PickWait(self);
    self->link.context = self;
    self->link.callback = reinterpret_cast<void*>(fn_710038d520);
    self->link.Attach(reinterpret_cast<UnkWeakTarget*>(animation));
    self->field_0xa5 = false;
}
