// CEmmyGrabSamusAttack's unit: the attack's update. Base update, the grab state machine stepped with the time
// scaled by the owner's rate, the owner and the player pulled towards the grab point, and the grab effect kept
// on the model's point while the player's flag holds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkSpitAttack.h"
#include "reflected/CCharClassGrabInterpolateActorPositionsTrack.h"
#include "types.h"
#include "game/UnkTU2523.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkFactorEntity;
struct UnkAnimTiming;
f32 fn_7100b8af0c(f32 frames, const UnkAnimTiming* timing);

extern CStrId g_unk_71726de5b8 __attribute__((visibility("hidden")));
extern const u64 g_unk_7101649d68;

struct UnkGrabFlags_l509960 {
    u8 pad_0x0[0x114];
    bool field_0x114;
};

struct UnkGrabModelData_l509960 {
    u8 pad_0x0[0x50];
    UnkGrabFlags_l509960* field_0x50;
};

struct UnkGrabActor_l509960 {
    void** vtable;
    u8 pad_0x8[0x30];
    Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1a8];
    UnkAnimationComponent* field_0x220;
    UnkGrabModelData_l509960* field_0x228;
    u8 pad_0x230[0x180];
    bool field_0x3b0;

    CVector3D Position() const { return CVector3D{transform.m[3], transform.m[7], transform.m[11]}; }

    // Moves the actor by `delta` and tells it that its transform changed.
    void Move(const CVector3D& delta) {
        CVector3D position = Position() + delta;
        transform.m[3] = position.x;
        transform.m[7] = position.y;
        transform.m[11] = position.z;
        u32 flags = 1;
        typedef void (*Fn)(UnkGrabActor_l509960*, Matrix44*, u32*);
        reinterpret_cast<Fn>(vtable[0x118 / 8])(this, &transform, &flags);
        field_0x3b0 = true;
    }
};
static_assert(__builtin_offsetof(UnkGrabActor_l509960, field_0x3b0) == 0x3b0, "layout");

struct UnkGrabEffect_l509960 {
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
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void SetPosition(const base::math::Vector3& position, bool now);  // 0xd0
    virtual void SetRotation(const base::math::Vector3& angles, bool now);    // 0xd8
    virtual void Release();                                                   // 0xe0
};

typedef base::UnkUpdatedStateMachine<base::UnkUpdatedState, 13, 14> UnkGrabStates_l509960;
static_assert(__builtin_offsetof(UnkGrabStates_l509960, pending) == 0xa4, "layout");

struct UnkGrabAttack_l509960 {
    void** vtable;
    UnkGrabActor_l509960* owner;
    u8 pad_0x10[0x18];
    UnkGrabStates_l509960 states;  // 0x28
    u8 pad_0xd8[0x6b2 - 0xd8];
    bool interpolating;  // 0x6b2
    u8 pad_0x6b3[0x6d8 - 0x6b3];
    CVector3D remaining;  // 0x6d8
    CVector3D velocity;   // 0x6e4
    u8 pad_0x6f0[0x10];
    bool field_0x700;
    bool field_0x701;
    u8 pad_0x702;
    bool field_0x703;
    u8 pad_0x704[0x74c - 0x704];
    CVector3D target;  // 0x74c
    u8 pad_0x758[0x7a8 - 0x758];
    UnkGrabEffect_l509960* effect;  // 0x7a8
};
static_assert(__builtin_offsetof(UnkGrabAttack_l509960, effect) == 0x7a8, "layout");

struct alignas(8) UnkGrabEffectType_l509960 {
    u32 id;
};

struct UnkGrabEffectName_l509960 {
    u8 unk_0x0[0x10];
    char text[0x34];
    u32 use_count;  // 0x44
};

static inline f32 Rate(UnkGrabActor_l509960* actor) {
    return fn_7100d7ce40(reinterpret_cast<UnkFactorEntity*>(actor));
}

static inline void UpdateStates(UnkGrabStates_l509960* states, f32 dt) {
    states->busy = true;
    states->ApplyPending();
    u32 repeats = 0;
    while (states->current) {
        if (!states->UpdateCurrent(dt) || repeats++ > states->kLastRepeat)
            break;
    }
    states->busy = false;
}

// Works out how far the owner is from the grab point and the speed that covers it over the track's length.
static inline void StartInterpolating(UnkGrabAttack_l509960* self) {
    UnkTrackQuery query;
    query.cls = CCharClassGrabInterpolateActorPositionsTrack::refl_GetClass();
    query.result = nullptr;
    query.value = -1.0f;
    fn_710117b08c(self->owner->field_0x220, &query);
    const UnkAnimTiming* timing =
        static_cast<const UnkAnimTiming*>(fn_7101177d2c(self->owner->field_0x220, 0xf4061ff25a2163d6));
    f32 duration = fn_7100b8af0c(query.result->end - query.result->start, timing);
    f32 inverse = 1.0f / (duration * Rate(self->owner));
    self->remaining = self->target - self->owner->Position();
    self->velocity = self->remaining * inverse;
    self->interpolating = true;
}

// Keeps the grab effect on the model's point while the player's flag holds.
static inline void UpdateEffect(UnkGrabAttack_l509960* self) {
    UnkGrabActor_l509960* holder = reinterpret_cast<UnkGrabActor_l509960*>(fn_7100defcd4(g_unk_7101d47310));
    UnkGrabEffect_l509960* effect = self->effect;
    bool shown = holder->field_0x228->field_0x50->field_0x114;
    UnkGrabEffectType_l509960 type;
    if (effect) {
        if (!shown) {
            effect->Release();
            self->effect = nullptr;
            return;
        }
    } else {
        if (!shown)
            return;
        UnkActorDefFactory* factory = g_unk_71726a0220;
        UnkGrabEffectName_l509960* name = reinterpret_cast<UnkGrabEffectName_l509960*>(g_unk_71726de5b8.data);
        ++name->use_count;
        const char* path = name->text;
        type.id = g_unk_7172a0ba48;
        self->effect = reinterpret_cast<UnkGrabEffect_l509960*>(fn_710119438c(
            factory, path, &g_unk_71726de5b8, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
        if (!self->effect)
            return;
    }

    Matrix44 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    if (!fn_71011735e8(reinterpret_cast<UnkEntity*>(self->owner->field_0x228), &g_unk_7101649d68, &m, 0))
        return;
    self->effect->SetPosition(base::math::Vector3(m.m[3], m.m[7], m.m[11]), true);
    self->effect->SetRotation(fn_7100076acc(reinterpret_cast<const Transform*>(&m)), true);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100509960(UnkGrabAttack_l509960* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    UnkGrabStates_l509960* states = &self->states;
    f32 step = dt;
    if (Rate(self->owner) > 0.0f)
        step = dt / Rate(self->owner);
    UpdateStates(states, step);

    UnkGrabActor_l509960* player = reinterpret_cast<UnkGrabActor_l509960*>(fn_7100dec788(g_unk_7101d47310));
    if (self->field_0x700 && !self->field_0x701 &&
        fn_710117b348(self->owner->field_0x220, CCharClassGrabInterpolateActorPositionsTrack::refl_GetClass())) {
        if (!self->interpolating)
            StartInterpolating(self);
        CVector3D delta = self->velocity * dt;
        self->remaining = self->remaining - delta;
        self->owner->Move(delta);
        player->Move(delta);
    } else if (self->interpolating) {
        self->owner->Move(self->remaining);
        player->Move(self->remaining);
        self->interpolating = false;
    }

    if (self->field_0x703)
        UpdateEffect(self);
}
