// Unit 1501 (CSamusMovement): sweeps the body along its velocity in one or several sub-steps (more for
// a fast body whose animation projects displacement onto the floor), asking the collider at each step
// and summing what it reports back into the movement. Names and layouts are placeholders.
#include <cmath>

#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game_s2/UnkWeakHandle.h"
#include "types.h"

const base::reflection::CClass* fn_7100d24d58();  // CCharClassProjectDisplacementOnFloorTrack::refl_GetClass

struct UnkVec3_l9e87d0 {
    f32 x, y, z;
};

struct UnkSweepOwner_l9e87d0 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

struct UnkSweepMovement_l9e87d0 {
    u8 pad_0x0[0x30];
    UnkSweepOwner_l9e87d0* owner;
    u8 pad_0x38[0xf9 - 0x38];
    bool field_0xf9;
    u8 pad_0xfa[0x128 - 0xfa];
    u8 contact[0x1d8 - 0x128];
    UnkVec3_l9e87d0 field_0x1d8;
    u8 pad_0x1e4[0x208 - 0x1e4];
    UnkVec3_l9e87d0 field_0x208;
    u8 pad_0x214[0x3a8 - 0x214];
    bool field_0x3a8;
    u8 pad_0x3a9[0x3b0 - 0x3a9];
    u8 collider[0x18];  // 0x3b0
    u32 layer;          // 0x3c8
    u32 layer_a;        // 0x3cc
    u32 layer_b;        // 0x3d0
    u8 pad_0x3d4[4];
    u64 field_0x3d8;
    u64 field_0x3e0;
    u64 field_0x3e8;
    u64 field_0x3f0;
    u8 pad_0x3f8[0x5228 - 0x3f8];
    u64 field_0x5228;
    u64 field_0x5230;
};
static_assert(__builtin_offsetof(UnkSweepMovement_l9e87d0, field_0x5230) == 0x5230, "layout");
static_assert(__builtin_offsetof(UnkSweepMovement_l9e87d0, field_0x3d8) == 0x3d8, "layout");

// The body's frame: its three axes' components (strided by 0x10) and its velocity.
struct UnkSweepBody_l9e87d0 {
    u8 pad_0x0[0x10];
    f32 axis_x;
    u8 pad_0x14[0xc];
    f32 axis_y;
    u8 pad_0x24[0xc];
    f32 axis_z;
    u8 pad_0x34[0x60 - 0x34];
    UnkVec3_l9e87d0 velocity;  // 0x60
    UnkVec3_l9e87d0 push;      // 0x6c
    u8 pad_0x78[0xc4 - 0x78];
    f32 copy_x;
    u8 pad_0xc8[0xc];
    f32 copy_y;
    u8 pad_0xd8[0xc];
    f32 copy_z;
};

// One request to the collider (0x60 bytes).
struct UnkSweepProbe_l9e87d0 {
    f32 step;
    UnkVec3_l9e87d0 start;
    UnkVec3_l9e87d0 field_0x10;
    UnkVec3_l9e87d0 field_0x1c;
    UnkVec3_l9e87d0 field_0x28;
    UnkVec3_l9e87d0 field_0x34;
    UnkVec3_l9e87d0 field_0x40;  // velocity
    UnkVec3_l9e87d0 field_0x4c;  // push
    f32 field_0x58;
    f32 field_0x5c;
};
static_assert(sizeof(UnkSweepProbe_l9e87d0) == 0x60, "probe");

struct UnkSweepProbes_l9e87d0 {
    u32 count;
    UnkSweepProbe_l9e87d0 items[2];
};

struct UnkSweepQuery_l9e87d0 {
    u32 kind = 3;
    bool field_0x4 = true;
    u32 field_0x8 = 1;
    u32 field_0xc = 2;
    u64 words[6] = {};
    UnkShape* shape = nullptr;
    u32 field_0x50 = 0;
    u8 pad_0x54[0x10];
    bool field_0x64 = true;
    u32 layers[2] = {};
    u32 field_0x70 = 0;
    f32 field_0x74 = -1.0f;
    bool field_0x78 = false;
    u64 field_0x80 = 0;
};

struct UnkSweepHit_l9e87d0 {
    UnkVec3_l9e87d0 position = {};
    UnkVec3_l9e87d0 field_0xc = {};
    UnkVec3_l9e87d0 field_0x18 = {};
    u32 field_0x24 = 0;
};

static inline void ReleaseRef_l9e87d0(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

#pragma pack(push, 4)
struct UnkSweepRecord_l9e87d0 {
    UnkRefObject* first;
    UnkRefObject* second;
    u8 pad_0x10[0x38];
};

// What the collider fills in: the hit records it collected and the two objects it ended on.
struct UnkSweepResult_l9e87d0 {
    bool field_0x0;
    u64 words[10];
    u32 count;  // 0x58
    UnkSweepRecord_l9e87d0 records[32];
    u8 pad_0x95c[0x95c - 0x5c - 32 * sizeof(UnkSweepRecord_l9e87d0)];
    u32 field_0x95c;
    UnkRefObject* ref_a;  // 0x960
    UnkRefObject* ref_b;  // 0x968
    u32 field_0x970;
    s32 field_0x974;
    u64 tail[6];

    UnkSweepResult_l9e87d0() {
        field_0x0 = false;
        for (u64& w : words)
            w = 0;
        count = 0;
        field_0x95c = 0;
        ref_a = nullptr;
        ref_b = nullptr;
        field_0x970 = 0;
        field_0x974 = -1;
        for (u64& w : tail)
            w = 0;
    }
    ~UnkSweepResult_l9e87d0() {
        ReleaseRef_l9e87d0(ref_b);
        ReleaseRef_l9e87d0(ref_a);
        for (u64 i = 0; i < count; i++) {
            ReleaseRef_l9e87d0(records[i].second);
            ReleaseRef_l9e87d0(records[i].first);
        }
    }
};
#pragma pack(pop)

void fn_71009e9100(UnkSweepResult_l9e87d0* dst, UnkSweepResult_l9e87d0* src);
void fn_7100d4c198(void* collider, UnkSweepQuery_l9e87d0* query, const UnkSweepProbe_l9e87d0* probe,
                   UnkSweepHit_l9e87d0* hit, UnkSweepResult_l9e87d0* result);
UnkVec3_l9e87d0 fn_71010d252c(bool flag, const void* contact);
UnkVec3_l9e87d0 fn_71010d23c4(UnkSweepMovement_l9e87d0* self, const UnkVec3_l9e87d0* side, const UnkVec3_l9e87d0* v);
void fn_7100979514(UnkSweepMovement_l9e87d0* self, void* result);
bool fn_71010d32b8(UnkSweepMovement_l9e87d0* self);
extern f32 g_unk_710164baa0;

void fn_71009e87d0(UnkSweepMovement_l9e87d0* self, UnkSweepBody_l9e87d0* body, f32 dt) {
    u32 layer = fn_71010d32b8(self) ? self->layer_b : self->layer_a;
    s32 steps = 1;
    f32 scale = 1.0f;
    if (self->field_0x3a8 && self->owner->animation &&
        fn_710117b348(self->owner->animation, fn_7100d24d58())) {
        f32 limit = fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)) ? 10.0f : 35.0f;
        f32 v = body->velocity.x * body->velocity.x + body->velocity.y * body->velocity.y;
        f32 speed = std::sqrt(v + body->velocity.z * body->velocity.z);
        if (speed > limit) {
            steps = static_cast<s32>(std::ceil(speed / limit));
            if (steps != 1)
                scale = 1.0f / static_cast<f32>(steps);
        }
    }

    UnkSweepResult_l9e87d0 result;
    f32 start_x = body->axis_x, start_y = body->axis_y, start_z = body->axis_z;
    UnkVec3_l9e87d0 velocity = body->velocity;

    UnkSweepQuery_l9e87d0 query;
    query.shape = fn_7100976588(reinterpret_cast<UnkFlagged*>(self));
    query.layers[0] = layer;
    query.layers[1] = layer;
    query.field_0x70 = self->layer;
    query.words[0] = self->field_0x3d8;
    query.words[1] = self->field_0x3e0;
    query.words[2] = self->field_0x3e8;
    query.words[3] = self->field_0x3f0;
    query.words[4] = self->field_0x5228;
    query.words[5] = self->field_0x5230;

    UnkTrackQuery track;
    track.cls = fn_7100d3370c();
    track.result = nullptr;
    track.value = -1.0f;
    fn_710117b08c(self->owner->animation, &track);
    s32 mode = 0;
    if (track.result) {
        mode = *reinterpret_cast<s32*>(reinterpret_cast<u8*>(track.result) + 0x18);
        if (mode == 0x7fffffff)
            mode = 0;
    }

    for (s32 i = 0; i < steps; i++) {
        body->velocity.x = scale * velocity.x;
        body->velocity.y = scale * velocity.y;
        body->velocity.z = scale * velocity.z;
        UnkSweepProbes_l9e87d0 probes;
        UnkVec3_l9e87d0 side = fn_71010d252c(self->field_0xf9, self->contact);
        body->push = fn_71010d23c4(self, &side, &body->velocity);
        probes.count = 0;
        f32 sum_a[3] = {}, sum_b[3] = {};
        f32 px = start_x, py = start_y, pz = start_z;
        if (mode == 0) {
            probes.count = 1;
            UnkSweepProbe_l9e87d0& p = probes.items[0];
            p.step = scale * dt;
            p.field_0x10 = {};
            p.field_0x1c = self->field_0x1d8;
            p.field_0x28 = self->field_0x1d8;
            p.field_0x34 = self->field_0x208;
            p.field_0x40 = body->velocity;
            p.field_0x4c = body->push;
            p.field_0x58 = -0.3f;
            p.field_0x5c = g_unk_710164baa0;
        } else if (mode == 1) {
            probes.count = 2;
            for (u32 k = 0; k < 2; k++) {
                UnkSweepProbe_l9e87d0& p = probes.items[k];
                p.step = scale * dt;
                p.field_0x10 = {};
                p.field_0x1c = self->field_0x1d8;
                p.field_0x28 = self->field_0x1d8;
                p.field_0x34 = self->field_0x208;
                p.field_0x40 = body->velocity;
                p.field_0x4c = body->push;
                p.field_0x58 = -0.3f;
                p.field_0x5c = g_unk_710164baa0;
            }
        }
        for (u32 k = 0; k < probes.count; k++) {
            UnkSweepProbe_l9e87d0& p = probes.items[k];
            body->velocity = p.field_0x40;
            body->push = p.field_0x4c;
            p.start = {px, py, pz};
            UnkSweepHit_l9e87d0 hit;
            UnkSweepResult_l9e87d0 fresh;
            fn_71009e9100(&result, &fresh);
            fn_7100d4c198(self->collider, &query, &p, &hit, &result);
            sum_a[0] += hit.field_0xc.x;
            sum_a[1] += hit.field_0xc.y;
            sum_a[2] += hit.field_0xc.z;
            sum_b[0] += hit.field_0x18.x;
            sum_b[1] += hit.field_0x18.y;
            sum_b[2] += hit.field_0x18.z;
            px = hit.position.x;
            py = hit.position.y;
            pz = hit.position.z;
        }
        body->axis_x = px;
        body->axis_y = py;
        body->axis_z = pz;
        body->copy_x = px;
        body->copy_y = py;
        body->copy_z = pz;
        self->field_0x1d8 = {sum_a[0], sum_a[1], sum_a[2]};
        self->field_0x208 = {sum_b[0], sum_b[1], sum_b[2]};
    }

    body->axis_x = start_x;
    body->axis_y = start_y;
    body->axis_z = start_z;
    if (!self->field_0x3a8)
        fn_7100979514(self, &result.count);
}
