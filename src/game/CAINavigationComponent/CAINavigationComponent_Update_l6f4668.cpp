// CAINavigationComponent's unit: the component's update. While an animation track, the AI or the ice holds the owner,
// navigation is off and the point the track names is followed; when the hold ends, the movement is told how fast that
// point moved. Otherwise the navigator updates and gives the position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAINavigationComponent.h"
#include "game/CComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CFrozenComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "reflected/CCharClassIgnoreAINavigationTrack.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkNavState_l6f4668 {
    u8 pad_0x0[0x70];
    s32 state;
};

struct UnkNavMovement_l6f4668 {
    u8 pad_0x0[0x7c];
    u32 field_0x7c;
};

struct UnkNavOwner_l6f4668 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44: the transform's translation column
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x150];
    UnkNavState_l6f4668* state;  // 0x1b8
    u8 pad_0x1c0[0x30];
    UnkNavMovement_l6f4668* field_0x1f0;
    u8 pad_0x1f8[0x20];
    UnkEffectSink* movement;            // 0x218
    UnkAnimationComponent* animation;   // 0x220
    void* model_updater;                // 0x228

    CVector3D Position() const { return CVector3D{x, y, z}; }

    // Asks the animation, if there is one, for a track.
    void FindTrack(UnkTrackQuery* query) {
        if (animation)
            fn_710117b08c(animation, query);
    }
};
static_assert(__builtin_offsetof(UnkNavOwner_l6f4668, model_updater) == 0x228, "layout");

struct UnkNavTarget_l6f4668 {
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
    virtual void SetVelocity(const CVector3D* velocity);
    u8 pad_0x8[0x30];
    CVector3D position;  // 0x38
};

struct UnkNavigator_l6f4668 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Update(f32 dt);
    u8 pad_0x8[0x8];
    UnkNavTarget_l6f4668* target;  // 0x10
};

template <class T>
struct UnkNavOptionalData_l6f4668 {
    T value;
    bool has;
};

// An optional value; clearing it zeroes the value and the flag.
template <class T>
struct UnkNavOptional_l6f4668 : UnkNavOptionalData_l6f4668<T> {
    UnkNavOptional_l6f4668() : UnkNavOptionalData_l6f4668<T>() {}
    void Clear() { new (this) UnkNavOptional_l6f4668(); }
};

// What the owner's movement is sent when a hold starts: stop (kind 0).
struct UnkNavStop_l6f4668 {
    void** vtable;
    f32 speed;  // 0x8
    bool has_speed;
    f32 field_0x10;
    bool has_field_0x10;
    UnkNavOptional_l6f4668<Vector3> field_0x18;
    UnkNavOptional_l6f4668<Vector3> field_0x28;
    u32 kind;  // 0x38

    UnkNavStop_l6f4668() {
        vtable = g_unk_7101a24b80 + 2;
        has_speed = false;
        has_field_0x10 = false;
        kind = 0;
        field_0x18.Clear();
        field_0x28.Clear();
    }
    void SetSpeed(f32 s) {
        speed = s;
        has_speed = true;
    }
};
static_assert(__builtin_offsetof(UnkNavStop_l6f4668, kind) == 0x38, "layout");

struct UnkAINavigation_l6f4668 {
    u8 pad_0x0[0x30];
    UnkNavOwner_l6f4668* owner;  // 0x30
    u8 pad_0x38[0x8];
    CVector3D position;  // 0x40
    bool enabled;        // 0x4c
    bool was_held;       // 0x4d
    bool held;           // 0x4e
    CStrId point;        // 0x50: the named point the hold follows
    CVector3D start;     // 0x58: where that point was
    f32 elapsed;         // 0x64: since then
    u8 pad_0x68[0x48];
    UnkNavigator_l6f4668** navigator;  // 0xb0
};
static_assert(__builtin_offsetof(UnkAINavigation_l6f4668, navigator) == 0xb0, "layout");

void fn_71006f4668(UnkAINavigation_l6f4668* self, f32 dt) {
    fn_71010c4234(reinterpret_cast<char*>(self));
    if (!self->enabled)
        return;
    if (self->point.data != &g_string_pool->empty)
        self->elapsed += dt;
    self->was_held = self->held;
    self->held = false;

    UnkNavState_l6f4668* state = self->owner->state;
    if (state && state->state == 2) {
        self->held = true;
        self->point = g_empty_str_id;
    }
    if (!self->held && self->owner->animation && self->owner->model_updater) {
        UnkTrackQuery query = {CCharClassIgnoreAINavigationTrack::refl_GetClass(), nullptr, -1.0f};
        self->owner->FindTrack(&query);
        if (query.result) {
            self->held = true;
            const CStrId& point = static_cast<CCharClassIgnoreAINavigationTrack*>(query.result)->sSpeedSampleNode;
            if (point.data != &g_string_pool->empty && point.data != self->point.data) {
                self->point = point;
                void* model = self->owner->model_updater;
                u64 key = self->point.data->Key();
                fn_710117364c(model, &key, reinterpret_cast<UnkGrappleAnswer_b50*>(&self->start));
                self->elapsed = 0.0f;
            }
        }
    }
    if (!self->held) {
        UnkWeakTarget* frozen = fn_71006f4a30(self->owner);
        if (frozen && fn_71007f9f20(frozen))
            self->held = true;
    }

    if (self->was_held && !self->held) {
        // The hold ended: the speed the point moved at since it started.
        CVector3D velocity;
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        if (self->point.data != &g_string_pool->empty) {
            CVector3D now = {0.0f, 0.0f, 0.0f};
            void* model = self->owner->model_updater;
            u64 key = self->point.data->Key();
            fn_710117364c(model, &key, reinterpret_cast<UnkGrappleAnswer_b50*>(&now));
            CVector3D moved = {now.x - self->start.x, now.y - self->start.y, now.z - self->start.z};
            f32 elapsed = self->elapsed;
            velocity.x = moved.x / elapsed;
            velocity.y = moved.y / elapsed;
            velocity.z = moved.z / elapsed;
            self->point = g_empty_str_id;
        }
        if (self->navigator && *self->navigator && (*self->navigator)->target)
            (*self->navigator)->target->SetVelocity(&velocity);
    }

    if (self->held) {
        if (UnkEffectSink* movement = self->owner->movement) {
            UnkNavStop_l6f4668 stop;
            stop.SetSpeed(0.0f);
            fn_71010c7e6c(movement, &stop, 0);
        } else if (UnkNavMovement_l6f4668* other = self->owner->field_0x1f0) {
            other->field_0x7c = 0;
        }
        self->position = self->owner->Position();
    } else if (self->navigator && *self->navigator && (*self->navigator)->target) {
        (*self->navigator)->Update(dt);
        UnkNavTarget_l6f4668* target = (*self->navigator)->target;
        self->position = target ? target->position : self->owner->Position();
    }
}
