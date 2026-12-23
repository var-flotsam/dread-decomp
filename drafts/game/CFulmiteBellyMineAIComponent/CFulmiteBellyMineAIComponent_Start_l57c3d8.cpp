// CFulmiteBellyMineAIComponent's unit: starts the mine: resets its state block, turns the owner, picks the facing
// from the carrier's transform and sends it on. Names and layouts are placeholders.
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/snd/SoundHandle.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkTU101.h"
#include "game/UnkTimelineCalls.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector3D;

struct UnkMineAI_A3_b70;
bool fn_710057c778(UnkMineAI_A3_b70* self);

extern const u64 g_unk_7101649f68;  // a timeline id, reached through the GOT

template <class T>
struct UnkOpt_l57c3d8 {
    T value;
    bool has;

    void Clear() { __builtin_memset(this, 0, sizeof(T) + 1); }
    void Set(const T& v) {
        value = v;
        has = true;
    }
};

// The kind-5 block handed to the owner's target object (vtable g_unk_7101a25b10).
struct UnkMineQuery_l57c3d8 {
    void** vtable;
    UnkOpt_l57c3d8<base::math::Vector3> dir;  // 0x8
    UnkOpt_l57c3d8<f32> scale;      // 0x18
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
        vtable = g_unk_7101a25b10 + 2;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = false;
        kind = 5;
        field_0x39 = false;
        field_0x3b = false;
        field_0x3d = false;
    }
};
static_assert(__builtin_offsetof(UnkMineQuery_l57c3d8, kind) == 0x34, "layout");

// The block sent to the effect sink (vtable g_unk_7101a24b80, kind 0).
struct UnkMineSinkParams_l57c3d8 {
    void** vtable;
    UnkOpt_l57c3d8<u32> field_0x8;
    UnkOpt_l57c3d8<f32> field_0x10;
    UnkOpt_l57c3d8<base::math::Vector3> dir;  // 0x18
    UnkOpt_l57c3d8<base::math::Vector3> up;   // 0x28
    u32 kind;                       // 0x38

    UnkMineSinkParams_l57c3d8() {
        vtable = g_unk_7101a24b80 + 2;
        field_0x8.has = false;
        field_0x10.has = false;
        kind = 0;
        dir.Clear();
        up.Clear();
    }
};
static_assert(__builtin_offsetof(UnkMineSinkParams_l57c3d8, kind) == 0x38, "layout");

struct UnkMineSink_l57c3d8 {
    void** vtable;
    u8 pad_0x8[0xf1];
    bool active;  // 0xf9

    void vf_0x260() { reinterpret_cast<void (*)(UnkMineSink_l57c3d8*)>(vtable[0x260 / 8])(this); }

    void Activate() {
        if (active != true) {
            active = true;
            vf_0x260();
        }
    }
};

struct UnkMineDef_l57c3d8 {
    u8 pad_0x0[0x50c];
    u32 field_0x50c;
    u8 pad_0x510[0x50];
    u32 field_0x560;
};

struct UnkMineTarget_l57c3d8 {
    CVector3D pos;
    bool has;
    bool in_shape;

    void Clear() { __builtin_memset(this, 0, 14); }
};

// A direction on the plane, copied word by word as base::math::Vector3 is.
struct UnkMineDir_l57c3d8 {
    f32 x, y;
    UnkMineDir_l57c3d8(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkMineDir_l57c3d8& operator=(const UnkMineDir_l57c3d8& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
        return *this;
    }
};

struct UnkMineState_l57c3d8 {
    UnkMineSink_l57c3d8* sink;     // 0x146c8
    UnkMineDef_l57c3d8* def;       // 0x146d0
    base::snd::SoundHandle sound;  // 0x146d8
    u32 field_0x146e8;
    u32 field_0x146ec;
    UnkActor* carrier;  // 0x146f0
    bool done;          // 0x146f8
    bool field_0x146f9;
    bool field_0x146fa;
    bool field_0x146fb;
    bool field_0x146fc;
    u8 pad_0x146fd[0xf];
    bool field_0x1470c;
    UnkMineDir_l57c3d8 dir;  // 0x14710
    u32 field_0x14718;
    bool field_0x1471c;
    u8 pad_0x1471d[0xb];
    bool field_0x14728;
    u8 pad_0x14729[0xb];
    u32 field_0x14734;
    CVector3D home;    // 0x14738
    UnkMineTarget_l57c3d8 target;  // 0x14744
    u32 field_0x14754;
};
static_assert(sizeof(UnkMineState_l57c3d8) == 0x90, "layout");

struct UnkMineAI_l57c3d8 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkMineState_l57c3d8 state;  // 0x146c8
};

static inline const base::math::Matrix44& Matrix(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

static inline bool IsNearZero(f32 v, f32 eps) {
    return v + eps >= 0.0f && v - eps <= 0.0f;
}

void fn_710057c3d8(UnkMineAI_l57c3d8* self) {
    UnkMineState_l57c3d8& state = self->state;
    fn_7100369650(reinterpret_cast<char*>(self));
    UnkActor* owner = self->owner;
    state.sink = static_cast<UnkMineSink_l57c3d8*>(owner->field_0x218);
    state.field_0x146e8 = state.def->field_0x50c;
    state.field_0x146ec = 0;
    state.field_0x14754 = state.def->field_0x560;
    state.done = false;
    state.field_0x146f9 = false;
    state.field_0x146fa = false;
    CVector3D home = {owner->field_0x44, owner->field_0x54, owner->field_0x64};
    state.field_0x14734 = 0;
    state.home = home;
    state.field_0x146fb = false;
    state.field_0x146fc = true;
    state.field_0x14718 = 0;
    state.field_0x1470c = false;
    state.field_0x1471c = false;
    state.field_0x14728 = false;
    state.target.Clear();


    // Slot 0xd8 of the actor's vtable sets its rotation.
    {
        CVector3D angles = {0.0f, -1.5707964f, 0.0f};
        reinterpret_cast<void (*)(UnkActor*, const CVector3D*, bool)>(owner->vtable[0xd8 / 8])(owner, &angles, true);
    }
    state.target.in_shape = fn_710057c778(reinterpret_cast<UnkMineAI_A3_b70*>(self));

    // Faces right (+x) or left, by the carrier's orientation.
    const UnkMineDir_l57c3d8 right(1.0f, 0.0f);
    const UnkMineDir_l57c3d8 left(-1.0f, -0.0f);
    if (!IsNearZero(Matrix(state.carrier).m[2], 0.01f))
        state.dir = Matrix(state.carrier).m[2] < 0.0f ? right : left;
    else
        state.dir = Matrix(state.carrier).m[1] < 0.0f ? left : right;

    if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8)) {
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &g_unk_7101649f68, &mask.id, false, -1.0f);
    }

    UnkMineQuery_l57c3d8 query;
    const base::math::Vector3 facing(state.dir.x, state.dir.y, 0.0f);
    query.dir.Set(facing);
    query.scale.Set(1.0f);
    fn_71006f4b0c(self->owner->field_0x298, &query, 1);

    UnkMineSinkParams_l57c3d8 params;
    base::math::Vector3 up;
    if (IsNearZero(Matrix(state.carrier).m[5], 0.001f)) {
        up = base::math::Vector3(-0.0f, -1.0f, -0.0f);
    } else {
        // The original reads the carrier's matrix once more here and does not use it.
        Matrix(state.carrier);
        up = base::math::Vector3(state.dir.x, state.dir.y, 0.0f);
    }
    params.up.Set(up);
    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(state.sink), &params, 1);
    state.sink->Activate();
    state.sound = g_unk_7108b6c460;
}
