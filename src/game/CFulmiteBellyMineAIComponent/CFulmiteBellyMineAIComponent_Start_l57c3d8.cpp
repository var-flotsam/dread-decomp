// CFulmiteBellyMineAIComponent's unit (tools/tu_map.py unit 826): the start. It resets the mine's state, picks the
// way it faces from the carrier's matrix, starts its timeline entry and hands the direction to the owner's
// navigation and movement.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/snd/SoundHandle.h"
#include "game/CEnemyMovement.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkTU101.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkMineAI_A3_b70;
bool fn_710057c778(UnkMineAI_A3_b70* self);

extern const u64 g_unk_7101649f68;  // a timeline id, reached through the GOT

template <class T>
struct UnkMineOpt_l57c3d8 {
    T value;
    bool has;

    void Set(const T& v) {
        value = v;
        has = true;
    }
};

// The kind-5 block handed to the owner's navigation (vtable g_unk_7101a25b10).
struct UnkMineQuery_l57c3d8 {
    void** vtable;
    UnkMineOpt_l57c3d8<Vector3> direction;  // 0x8
    UnkMineOpt_l57c3d8<f32> scale;            // 0x18
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u32 kind;  // 0x34
    u8 pad_0x38;
    bool field_0x39;
    u8 pad_0x3a;
    bool field_0x3b;
    u8 pad_0x3c;
    bool field_0x3d;

    UnkMineQuery_l57c3d8() {
        scale.has = false;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = false;
        vtable = g_unk_7101a25b10 + 2;
        field_0x39 = false;
        field_0x3b = false;
        field_0x3d = false;
        kind = 5;
    }
};
static_assert(__builtin_offsetof(UnkMineQuery_l57c3d8, kind) == 0x34, "layout");

// The block sent to the owner's movement (vtable g_unk_7101a24b80, kind 0).
struct UnkMineMoveParams_l57c3d8 {
    void** vtable;
    UnkMineOpt_l57c3d8<u32> field_0x8;
    UnkMineOpt_l57c3d8<f32> field_0x10;
    UnkMineOpt_l57c3d8<Vector3> field_0x18;
    UnkMineOpt_l57c3d8<Vector3> up;  // 0x28
    u32 kind;                          // 0x38

    UnkMineMoveParams_l57c3d8() {
        vtable = g_unk_7101a24b80 + 2;
        field_0x8.has = false;
        field_0x10.has = false;
        kind = 0;
        field_0x18.value = Vector3(0.0f, 0.0f, 0.0f);
        field_0x18.has = false;
        up.value = Vector3(0.0f, 0.0f, 0.0f);
        up.has = false;
    }
};
static_assert(__builtin_offsetof(UnkMineMoveParams_l57c3d8, kind) == 0x38, "layout");

struct UnkMineMovement_l57c3d8 {
    void** vtable;
    u8 pad_0x8[0xf1];
    bool active;  // 0xf9

    void Activate() {
        if (active != true) {
            active = true;
            reinterpret_cast<void (*)(UnkMineMovement_l57c3d8*)>(vtable[0x260 / 8])(this);
        }
    }
};

struct UnkMineOwner_l57c3d8 {
    void** vtable;
    u8 pad_0x8[0x30];
    f32 transform[3][4];  // 0x38
    u8 pad_0x68[0x1b0];
    UnkMineMovement_l57c3d8* movement;  // 0x218
    u8 pad_0x220[0x78];
    void* navigation;  // 0x298
    u8 pad_0x2a0[0x48];
    UnkTimelineComponent* timeline;  // 0x2e8

    CVector3D Position() const { return CVector3D{transform[0][3], transform[1][3], transform[2][3]}; }

    void vf_0xd8(const Vector3& angles, bool flag) {
        reinterpret_cast<void (*)(UnkMineOwner_l57c3d8*, const Vector3&, bool)>(vtable[0xd8 / 8])(this, angles, flag);
    }
};
static_assert(__builtin_offsetof(UnkMineOwner_l57c3d8, timeline) == 0x2e8, "layout");

struct UnkMineCarrier_l57c3d8 {
    u8 pad_0x0[0x38];
    Transform xform;
};

// The mine's tunables.
struct UnkMineDef_l57c3d8 {
    u8 pad_0x0[0x50c];
    f32 fuse;  // 0x50c
    u8 pad_0x510[0x50];
    f32 beep_interval;  // 0x560
};

// A 2D vector copied component by component.
struct UnkMineVec2_l57c3d8 {
    f32 x;
    f32 y;

    UnkMineVec2_l57c3d8(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkMineVec2_l57c3d8(const UnkMineVec2_l57c3d8& o) : x(o.x), y(o.y) {}
    UnkMineVec2_l57c3d8& operator=(const UnkMineVec2_l57c3d8& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
    UnkMineVec2_l57c3d8 operator-() const { return UnkMineVec2_l57c3d8(-x, -y); }
};

// What the mine has done so far, cleared together at the start.
struct UnkMineFlags_l57c3d8 {
    bool field_0x0;
    bool field_0x1;
    bool field_0x2;
    bool field_0x3;
    bool field_0x4;
    bool field_0x5;
    bool field_0x6;
    bool field_0x7;
    bool field_0x8;
    bool field_0x9;
    bool field_0xa;
    bool field_0xb;
    bool warned;  // 0xc
};

struct UnkMineAI_l57c3d8 {
    u8 pad_0x0[0x30];
    UnkMineOwner_l57c3d8* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkMineMovement_l57c3d8* movement;  // 0x146c8
    UnkMineDef_l57c3d8* def;            // 0x146d0
    base::snd::SoundHandle sound;       // 0x146d8
    f32 fuse;                           // 0x146e8
    f32 elapsed;                        // 0x146ec
    UnkMineCarrier_l57c3d8* carrier;    // 0x146f0
    bool done;                          // 0x146f8
    bool field_0x146f9;
    bool armed;      // 0x146fa
    bool pending_b;  // 0x146fb
    bool pending_c;  // 0x146fc
    u8 pad_0x146fd[0xf];
    bool pending_move;  // 0x1470c
    u8 pad_0x1470d[3];
    UnkMineVec2_l57c3d8 direction;  // 0x14710
    f32 field_0x14718;
    bool field_0x1471c;
    u8 pad_0x1471d[0xb];
    bool field_0x14728;
    u8 pad_0x14729[0xb];
    f32 still_time;           // 0x14734
    CVector3D home;           // 0x14738
    UnkMineFlags_l57c3d8 flags;  // 0x14744
    bool in_shape;               // 0x14751
    f32 beep_time;               // 0x14754
};
static_assert(sizeof(UnkMineAI_l57c3d8) == 0x14758, "layout");

static inline bool IsNearZero(f32 value, f32 tolerance) {
    return value - tolerance <= 0.0f && value + tolerance >= 0.0f;
}

void fn_710057c3d8(UnkMineAI_l57c3d8* self) {
    fn_7100369650(reinterpret_cast<char*>(self));
    UnkMineOwner_l57c3d8* owner = self->owner;
    self->movement = owner->movement;
    self->fuse = self->def->fuse;
    self->elapsed = 0.0f;
    self->beep_time = self->def->beep_interval;
    self->field_0x146f9 = false;
    self->armed = false;
    self->done = false;
    const CVector3D position = owner->Position();
    self->still_time = 0.0f;
    self->home = position;
    self->pending_b = false;
    self->pending_c = true;
    self->field_0x14718 = 0.0f;
    self->pending_move = false;
    self->field_0x1471c = false;
    self->field_0x14728 = false;
    self->flags = {};
    owner->vf_0xd8(Vector3(0.0f, -1.5707964f, 0.0f), true);
    self->in_shape = fn_710057c778(reinterpret_cast<UnkMineAI_A3_b70*>(self));

    // Face the way the carrier does; when it faces neither way, go by its up axis.
    const UnkMineVec2_l57c3d8 right(1.0f, 0.0f);
    if (IsNearZero(self->carrier->xform.GetMatrix().m[2], 0.01f)) {
        if (self->carrier->xform.GetMatrix().m[1] < 0.0f)
            self->direction = -right;
        else
            self->direction = right;
    } else {
        self->direction = self->carrier->xform.GetMatrix().m[2] < 0.0f ? right : -right;
    }

    if (UnkTimelineComponent* timeline = self->owner->timeline) {
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &g_unk_7101649f68, &mask.id, false, -1.0f);
    }

    UnkMineQuery_l57c3d8 query;
    query.direction.Set(Vector3(self->direction.x, self->direction.y, 0.0f));
    query.scale.Set(1.0f);
    fn_71006f4b0c(self->owner->navigation, &query, 1);

    UnkMineMoveParams_l57c3d8 params;
    Vector3 up;
    if (IsNearZero(self->carrier->xform.GetMatrix().m[5], 0.001f)) {
        up = Vector3(-0.0f, -1.0f, -0.0f);
    } else {
        // The original reads the carrier's matrix once more here and does not use it.
        self->carrier->xform.GetMatrix();
        up = Vector3(self->direction.x, self->direction.y, 0.0f);
    }
    params.up.Set(up);
    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(self->movement), &params, 1);
    self->movement->Activate();
    self->sound = g_unk_7108b6c460;
}
