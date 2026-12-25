// CAbilityGhostAura's unit: starts the dash along the recorded trail. When the owner plays an "ignore ghost aura"
// track it only arms the retry delay; otherwise sets the dash's speed and blend, sends the dash action, turns the
// owner, listens to its animation and asks the movement for the matching state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkTU1730.h"
#include "game/UnkXformNode.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassIgnoreGhostAuraTrack.h"
#include "types.h"

using base::math::Vector3;

__attribute__((visibility("hidden"))) extern const UnkMovementVec_71010d08d4 g_unk_7101648da0;  // no velocity

struct UnkGhostAura_b0040;
bool fn_710030b448(UnkGhostAura_b0040* self, s32 state, bool flag);
void fn_7100316014();

struct UnkReqBase_l30c7a8 {
    void* vtable;
    UnkReqBase_l30c7a8() { vtable = g_unk_7101a22cb8 + 2; }
};

struct UnkReqSpeed_l30c7a8 {
    f32 x;
    f32 y;
};

// The parameters of a movement state (the vtable names the state).
struct UnkRequest_l30c7a8 : UnkReqBase_l30c7a8 {
    ActionInsertRequest params;
    u32 mode;
    UnkReqSpeed_l30c7a8 speed;
    u32 field_0x44;

    UnkRequest_l30c7a8(const ActionBlendTime& time, const AnimTimeRef& start, void* state_vtable)
        : params(time, start, base::global::timeline::AllLayers().bits) {
        mode = 3;
        speed = UnkReqSpeed_l30c7a8();
        field_0x44 = 0;
        vtable = state_vtable;
    }
};

struct UnkGhostAuraTunables_l30c7a8 {
    u8 pad_0x0[0x3c];
    f32 field_0x3c;
    u8 pad_0x40[0x58];
    f32 retry_delay;  // 0x98
};

static inline const UnkGhostAuraTunables_l30c7a8& Tunables() {
    return reinterpret_cast<const UnkGhostAuraTunables_l30c7a8&>(g_tunable_ability_ghost_aura);
}

struct UnkDashPose_l30c7a8 {
    u8 pad_0x0[0x10];
    s32 state;  // 0x10
};

struct UnkDashMovement_l30c7a8 {
    u8 pad_0x0[0x3a8];
    bool in_air;  // 0x3a8
    u8 pad_0x3a9[0x2d08 - 0x3a9];
    UnkDashPose_l30c7a8* pose;  // 0x2d08
};

struct UnkDashAim_l30c7a8 {
    u8 pad_0x0[0x4cc];
    f32 field_0x4cc;
    f32 field_0x4d0;
    f32 field_0x4d4;
};

struct UnkDashListened_l30c7a8 {
    u8 pad_0x0[0x1f8];
    u8 listeners[1];  // 0x1f8
};

struct UnkDashActor_l30c7a8;
struct UnkDashActorVtable_l30c7a8 {
    void* pad_0x0[0x1b];
    void (*SetAngle)(UnkDashActor_l30c7a8* self, const Vector3* angle, bool now);  // 0xd8
};

struct UnkDashActor_l30c7a8 {
    UnkDashActorVtable_l30c7a8* vtable;
    u8 pad_0x8[0x30];
    Transform transform;  // 0x38
    u8 pad_0x94[0x208 - 0x94];
    UnkDashMovement_l30c7a8* movement;  // 0x208
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x88];
    UnkDashAim_l30c7a8* aim;  // 0x2b0
    u8 pad_0x2b8[0x40];
    UnkDashListened_l30c7a8* listened;  // 0x2f8
};
static_assert(__builtin_offsetof(UnkDashActor_l30c7a8, listened) == 0x2f8, "layout");

struct UnkDashLink_l30c7a8 {
    u8 pad_0x0[0x30];
    UnkDashActor_l30c7a8* actor;
};

struct UnkDashTrackLink_l30c7a8 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkDash_l30c7a8 {
    u8 pad_0x0[0xc0];
    UnkDashLink_l30c7a8* link;  // 0xc0
    u8 pad_0xc8[0x390 - 0xc8];
    UnkDashTrackLink_l30c7a8 track_link;  // 0x390
    UnkWeakRef track_handle;              // 0x3a8
    UnkLinkList* listener;                // 0x3b0
    u8 pad_0x3b8[0x3fc - 0x3b8];
    Vector3 start;  // 0x3fc
    f32 direction;  // 0x408
    u8 pad_0x40c[0x438 - 0x40c];
    s32 side;  // 0x438
    u8 pad_0x43c[4];
    WeakHandle* field_0x440;
    s32 state;  // 0x448
    s32 field_0x44c;
    u8 pad_0x450[4];
    s32 field_0x454;
    u8 pad_0x458[4];
    f32 field_0x45c;
    f32 field_0x460;
    f32 field_0x464;
    u8 pad_0x468[4];
    f32 field_0x46c;
    f32 field_0x470;
    u8 pad_0x474[8];
    f32 field_0x47c;
    u8 pad_0x480[4];
    f32 retry_timer;  // 0x484
    u8 pad_0x488[0xc];
    bool field_0x494;
    u8 pad_0x495[2];
    bool field_0x497;
    u8 pad_0x498;
    bool field_0x499;
    u8 pad_0x49a[3];
    bool field_0x49d;
};
static_assert(__builtin_offsetof(UnkDash_l30c7a8, field_0x49d) == 0x49d, "layout");

static inline f32 AtMostOne(f32 v) {
    return !(v >= 1.0f) ? v : 1.0f;
}

static inline s32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

// Unhooks `link` from what the ability's handle refers to and drops the handle.
static inline void RemoveTrackLink(UnkDash_l30c7a8* self, UnkDashTrackLink_l30c7a8* link) {
    if (WeakHandle* handle = self->track_handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        ResetRef(&self->track_handle.handle);
    }
}

static inline void Listen(UnkLinkList** slot, UnkDashListened_l30c7a8* listened) {
    if (*slot) {
        fn_71002aeb9c(*slot, slot);
        *slot = nullptr;
    }
    UnkLinkList* list = reinterpret_cast<UnkLinkList*>(listened->listeners);
    *slot = list;
    fn_71002af070(list, slot);
}

void fn_710030c7a8(UnkDash_l30c7a8* self) {
    UnkDashActor_l30c7a8* actor = self->link ? self->link->actor : nullptr;
    if (actor->animation) {
        UnkTrackQuery query = {fn_7100d0b788(), nullptr, -1.0f};
        fn_710117b08c(actor->animation, &query);
        if (query.result) {
            if (static_cast<CCharClassIgnoreGhostAuraTrack*>(query.result)->bCancelAbility &&
                self->retry_timer <= 0.0f && self->state != 1) {
                self->retry_timer = Tunables().retry_delay;
                fn_7100300bd0(self->link, 0);
                self->field_0x44c = 1;
            }
            return;
        }
    }

    ResetRef(&self->field_0x440);
    self->start = actor->transform.GetTranslation();
    self->field_0x499 = false;
    self->field_0x45c = 0.0f;
    f32 length = self->field_0x46c;
    // The blend takes 8 frames before a short dash, down to none before a long one.
    const f32 frame = 1.0f / 60.0f;
    f32 blend_time = 0.0f;
    if (length < 199.0f)
        blend_time = 8.0f * frame;
    else if (length < 399.0f)
        blend_time = 6.0f * frame;
    else if (length < 599.0f)
        blend_time = 4.0f * frame;
    else if (length < 799.0f)
        blend_time = 2.0f * frame;
    self->field_0x45c = AtMostOne(length / 800.0f);
    self->field_0x470 = length;
    self->field_0x460 = 0.0f;
    f32 dash_time = Tunables().field_0x3c;
    if (!fn_710030b448(reinterpret_cast<UnkGhostAura_b0040*>(self), 3, self->field_0x494))
        return;

    self->field_0x497 = true;
    f32 direction = self->direction;
    self->field_0x464 = 0.0f;
    f32 yaw;
    if (direction + 0.001f >= 0.0f && direction - 0.001f <= 0.0f)
        yaw = actor->transform.GetMatrix().m[2];
    else if (self->side == 2)
        yaw = Sign(-direction);
    else
        yaw = Sign(direction);
    const Vector3 angle(0.0f, yaw * 1.57079637f, 0.0f);
    actor->vtable->SetAngle(actor, &angle, true);
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(actor->movement), &g_unk_7101648da0, true);
    if (self->field_0x454 > 0) {
        self->field_0x47c = dash_time - blend_time;
        --self->field_0x454;
    }

    UnkDashTrackLink_l30c7a8* link = &self->track_link;
    link->context = self;
    link->callback = fn_7100316014;
    UnkWeakTarget* track = reinterpret_cast<UnkWeakTarget*>(self->link->actor->animation);
    RemoveTrackLink(self, link);
    if (track) {
        fn_7100316018(track, &self->track_handle);
        fn_710117b3e8(self->track_handle.handle ? self->track_handle.handle->target : nullptr, link);
    }

    UnkDashMovement_l30c7a8* movement = actor->movement;
    if (movement) {
        if (UnkDashPose_l30c7a8* pose = movement->pose) {
            if (!self->field_0x49d && pose->state == 13) {
                UnkRequest_l30c7a8 request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                           g_unk_7101a22ce8 + 0x10);
                fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(actor->movement), &request);
            }
            if (pose->state == 5 || pose->state == 3) {
                if (movement->in_air) {
                    UnkRequest_l30c7a8 request(ActionInsertRequest::DefaultTime(),
                                               ActionInsertRequest::DefaultStart(), &g_unk_7101a22d18[2]);
                    fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(actor->movement), &request);
                } else {
                    UnkRequest_l30c7a8 request(ActionInsertRequest::DefaultTime(),
                                               ActionInsertRequest::DefaultStart(), g_unk_7101a22ce8 + 0x10);
                    fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(actor->movement), &request);
                }
            }
        }
    }
    if (UnkDashAim_l30c7a8* aim = actor->aim) {
        aim->field_0x4cc = -1.0f;
        aim->field_0x4d0 = -1.0f;
        aim->field_0x4d4 = 0.0f;
    }
    if (UnkDashListened_l30c7a8* listened = actor->listened)
        Listen(&self->listener, listened);
    fn_7100309fd8(reinterpret_cast<UnkGhostAura_A2_b70*>(self), self->field_0x499 ? 4 : 3, 1);
}
