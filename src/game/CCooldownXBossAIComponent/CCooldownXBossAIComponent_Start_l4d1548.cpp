// CCooldownXBossAIComponent's unit (tools/tu_map.py unit 754): the start step. After the boss start it copies
// the target's four values, switches the two linked entities off, recreates the colliders, listens to the
// owner's animation, draws the first timer and starts the camera.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkCooldownXTunable.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU341.h"
#include "game/UnkTU39.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineCalls.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

extern "C" int rand();

struct UnkCooldownXMsgAI_ovb0088;
struct UnkTentacleCollider_ovb0132;
struct UnkTentacleOwner_ovb0132;
struct UnkCollisionObject;

struct UnkCoreXSource_A2_b73 {
    virtual void vf_0x0();
    u8 pad_0x8[0x38];
    f32 field_0x40;
    f32 field_0x44;
    f32 field_0x48;
    f32 field_0x4c;
    u8 pad_0x50[0x10];
    bool field_0x60;
};

struct UnkCoreXQuery_A2_b73 {
    u8 pad_0x0[0x8];
    WeakHandle** field_0x8;
    u32 field_0x10;
};

void fn_71004d1b38(UnkCooldownXMsgAI_ovb0088* self, bool flag);
UnkCollisionObject* fn_7100709c8c(UnkTentacleCollider_ovb0132* self, UnkTentacleOwner_ovb0132* owner,
                                  const CStrId* group, u32 flags);
u32 fn_71004d57d0(char* p0, char* p1);

extern char g_unk_7101649b58[];     // the model flag the start sets
extern const u64 g_unk_7101649b60;  // the timeline the camera starts
extern const u64 g_unk_7101649b68;  // the timeline the owner starts
__attribute__((visibility("hidden"))) extern u64 g_unk_71726d8708;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726d8748;  // the camera's name

// The tunable fields the start reads.
struct UnkCooldownXStartTunable_l4d1548 {
    u8 pad_0x0[0x24];
    s32 start_state;  // 0x24
};

// A collider the boss recreates, named by its group.
struct UnkCooldownXCollider_l4d1548 {
    u8 pad_0x0[0x8];
    CStrId group;  // 0x8
};

struct UnkCooldownXColliders_l4d1548 {
    UnkCooldownXCollider_l4d1548** data;
    u32 count;

    UnkCooldownXCollider_l4d1548** begin() { return data; }
    UnkCooldownXCollider_l4d1548** end() { return data + count; }
};

// The boss's data: its colliders and the bounds of the first timer.
struct UnkCooldownXData_l4d1548 {
    u8 pad_0x0[0xc40];
    UnkCooldownXColliders_l4d1548 colliders;  // 0xc40
    u8 pad_0xc50[0x18];
    f32 timer_min;  // 0xc68
    f32 timer_max;  // 0xc6c
};

struct UnkCooldownXCounted_l4d1548 : base::RefCounted {
    UnkEntityState* target;  // 0x10
};

// A link resolved from its source on first use (state 1 becomes 2).
struct UnkCooldownXLazyLink_l4d1548 {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30
    u32 pad_0x34;
    base::CountedRef handle;  // 0x38

    UnkCooldownXCounted_l4d1548* Resolve() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return static_cast<UnkCooldownXCounted_l4d1548*>(handle.ptr);
    }
    UnkEntityState* Target() {
        UnkCooldownXCounted_l4d1548* counted = Resolve();
        return counted ? counted->target : nullptr;
    }
};

// What is registered with the animation (the callback with its context, and the animation's weak handle), and
// the step the start resets.
struct UnkCooldownXListen_l4d1548 {
    void* context;
    u32 (*callback)(char*, char*);
    UnkWeakRef ref;  // 0x10
    u8 pad_0x18[0x8c];
    s32 step;  // 0xa4

    // Stops listening to the animation the handle points at, and drops the handle.
    void Detach(void* link) {
        if (WeakHandle* handle = ref.handle) {
            if (UnkWeakTarget* target = handle->target)
                fn_710117b3f0(target, link);
            ResetRef(&ref.handle);
        }
    }
    // Listens to `animation` instead.
    void Attach(void* link, UnkWeakTarget* animation) {
        Detach(link);
        if (animation) {
            fn_7100316018(animation, &ref);
            fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, link);
        }
    }
};

struct UnkCooldownXOwner_l4d1548 {
    u8 pad_0x0[0x220];
    UnkWeakTarget* animation;  // 0x220
    UnkFlagTarget* model;      // 0x228
    u8 pad_0x230[0xb8];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkCooldownXStartAI_l4d1548 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkCooldownXOwner_l4d1548* owner;  // 0x30
    u8 pad_0x38[0x14968];
    UnkCooldownXData_l4d1548* data;  // 0x149a0
    u8 pad_0x149a8[0xc98];
    f32 target_values[4];  // 0x15640
    u8 pad_0x15650[0x34];
    f32 timer;  // 0x15684
    u8 pad_0x15688[0x8];
    UnkCooldownXLazyLink_l4d1548 first;  // 0x15690
    u8 pad_0x156d0[0x40];
    UnkCooldownXLazyLink_l4d1548 second;  // 0x15710
    u8 pad_0x15750[0x4];
    bool field_0x15754;
    u8 pad_0x15755[0x1b];
    u8 link[0x8];                       // 0x15770: what the animation keeps
    UnkCooldownXListen_l4d1548 listen;  // 0x15778
    u8 pad_0x15820[0x15];
    bool field_0x15835;
    bool field_0x15836;

    void SetState(s32 next, bool flag) {
        reinterpret_cast<void (*)(UnkCooldownXStartAI_l4d1548*, s32, bool)>(vtable[0x208 / 8])(this, next, flag);
    }
};
static_assert(__builtin_offsetof(UnkCooldownXStartAI_l4d1548, second) == 0x15710, "layout");
static_assert(__builtin_offsetof(UnkCooldownXStartAI_l4d1548, listen) == 0x15778, "layout");
static_assert(__builtin_offsetof(UnkCooldownXStartAI_l4d1548, field_0x15836) == 0x15836, "layout");

static inline f32 Random01_l4d1548() { return static_cast<f32>((rand() & 0x7fff) * (1.0 / 32767.0)); }

static inline f32 Lerp_l4d1548(f32 min, f32 max, f32 t) { return min + (max - min) * t; }

// Starts a timeline on `timeline` with every flag.
static inline void PlayTimeline(UnkTimelineComponent* timeline, const u64* id) {
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &mask.id, false, -1.0f);
}

static inline UnkCooldownXOwner_l4d1548* FindEntity(UnkGameManager* manager, const CStrId& id, u32 value) {
    u64 key = id.data->Key();
    alignas(8) u32 flags = value;
    return reinterpret_cast<UnkCooldownXOwner_l4d1548*>(fn_7100debbc8(manager, &key, &flags));
}

// CLEANUP(steering): offset-cast: the ability's fade at +0x5a8, passed at its offset
void fn_71004d1548(UnkCooldownXStartAI_l4d1548* self) {
    fn_71003acb5c(reinterpret_cast<UnkCoreXAI_A2_b73*>(self));
    self->field_0x15754 = false;
    self->field_0x15835 = false;
    self->field_0x15836 = false;
    if (UnkCoreXQuery_A2_b73* query = fn_710110c438(reinterpret_cast<UnkCoreXAI_A2_b73*>(self))) {
        if (query->field_0x10 == 1) {
            if (WeakHandle* handle = *query->field_0x8) {
                if (auto* source = reinterpret_cast<UnkCoreXSource_A2_b73*>(handle->target)) {
                    if (source->field_0x60)
                        (*reinterpret_cast<void (***)(UnkCoreXSource_A2_b73*)>(source))[0x98 / 8](source);
                    self->target_values[0] = source->field_0x40;
                    self->target_values[1] = source->field_0x44;
                    self->target_values[2] = source->field_0x48;
                    self->target_values[3] = source->field_0x4c;
                }
            }
        }
    }
    if (self->first.Target())
        fn_7100232864(self->first.Target(), false);
    if (self->second.Target())
        fn_7100232864(self->second.Target(), false);
    for (UnkCooldownXCollider_l4d1548* collider : self->data->colliders) {
        if (collider)
            fn_7100709c8c(reinterpret_cast<UnkTentacleCollider_ovb0132*>(collider),
                          reinterpret_cast<UnkTentacleOwner_ovb0132*>(self->owner), &collider->group, 0x180);
    }
    UnkCooldownXListen_l4d1548& listen = self->listen;
    if (self->owner->model)
        fn_7101172780(self->owner->model, g_unk_7101649b58);
    if (self->owner->animation) {
        fn_710117662c(reinterpret_cast<UnkActorTarget*>(self->owner->animation), 4, 1, false, false, -1.0f);
        void* link = self->link;
        listen.context = self;
        listen.callback = fn_71004d57d0;
        listen.Attach(link, self->owner->animation);
    }
    fn_71004d1b38(reinterpret_cast<UnkCooldownXMsgAI_ovb0088*>(self), false);
    self->timer = Lerp_l4d1548(self->data->timer_min, self->data->timer_max, Random01_l4d1548());
    UnkAbility* ability = fn_7100df5928(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
    fn_7100030fc0(reinterpret_cast<u8*>(ability) + 0x5a8, &g_unk_71726d8708, 2.3f);
    auto* tunable = reinterpret_cast<UnkCooldownXStartTunable_l4d1548*>(&g_tunable_char_class_cooldown_x_boss_ai_component);
    if (tunable->start_state)
        self->SetState(tunable->start_state, true);
    UnkCooldownXOwner_l4d1548* camera = FindEntity(g_unk_7101d47310, g_unk_71726d8748, g_unk_71727bebb8);
    if (camera && camera->animation) {
        UnkSendAction(camera->animation, 0x3d73722bcf353a54ull, 0xf4061ff25a2163d6ull, 0,
                      base::global::timeline::AllLayers().bits);
    }
    // The camera's timeline is read even when there is no camera, as in the original.
    if (UnkTimelineComponent* timeline = camera->timeline)
        PlayTimeline(timeline, &g_unk_7101649b60);
    listen.step = 0;
    if (UnkTimelineComponent* timeline = self->owner->timeline)
        PlayTimeline(timeline, &g_unk_7101649b68);
}
