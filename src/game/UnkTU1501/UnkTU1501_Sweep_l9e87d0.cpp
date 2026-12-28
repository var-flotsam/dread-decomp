// UnkTU1501 (CSamusMovement's unit): moves the body along its step in one or several parts (more for a fast body
// whose animation projects its displacement on the floor), one or two collider probes for each part, and adds up what
// they report.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/reflection/UnkClassGetters.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::Vector3;

struct UnkContact_ovb0048;
struct UnkMoveComp_l0d23c4;
struct UnkGrabQuery_l13cf3c;
struct UnkGrabProbe_l13cf3c;
struct UnkGrabHit_l13cf3c;
struct UnkMorphBallMovement_9db0;
struct UnkMorphBallHitList_9db0;

extern const f32 g_unk_710164baa0;

void fn_7100d4c198(void* collider, UnkGrabQuery_l13cf3c* query, const UnkGrabProbe_l13cf3c* probe,
                   UnkGrabHit_l13cf3c* hit, void* extra);
base::math::Vector3 fn_71010d252c(bool flag, const UnkContact_ovb0048* contact);
Vector3 fn_71010d23c4(UnkMoveComp_l0d23c4* self, const Vector3* floor, const Vector3* move);
bool fn_71010d32b8(UnkMorphBallMovement_9db0* self);
void fn_7100979514(UnkMorphBallMovement_9db0* self, UnkMorphBallHitList_9db0* hits);

struct UnkSweepCallback_l9e87d0 {
    void* owner;
    void (*fn)();
};

struct UnkSweepOwner_l9e87d0 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkSweepMovement_l9e87d0 {
    u8 pad_0x0[0x30];
    UnkSweepOwner_l9e87d0* owner;  // 0x30
    u8 pad_0x38[0xf9 - 0x38];
    bool on_ground;  // 0xf9
    u8 pad_0xfa[0x128 - 0xfa];
    u8 contact[0x1d8 - 0x128];  // 0x128
    Vector3 velocity;           // 0x1d8
    Vector3 field_0x1e4;        // 0x1e4
    u8 pad_0x1f0[0x208 - 0x1f0];
    Vector3 field_0x208;  // 0x208
    u8 pad_0x214[0x3a8 - 0x214];
    bool field_0x3a8;
    u8 pad_0x3a9[0x3b0 - 0x3a9];
    u8 collider[0x18];  // 0x3b0
    u32 layer;          // 0x3c8
    u32 field_0x3cc;
    u32 field_0x3d0;
    u8 pad_0x3d4[4];
    UnkSweepCallback_l9e87d0 filter;  // 0x3d8
    UnkSweepCallback_l9e87d0 hit;     // 0x3e8
    u8 pad_0x3f8[0x5228 - 0x3f8];
    UnkSweepCallback_l9e87d0 field_0x5228;
};
static_assert(__builtin_offsetof(UnkSweepMovement_l9e87d0, field_0x5228) == 0x5228, "layout");

// The step's transforms: the one it starts from (+0x4) and the one it writes (+0xb8).
struct UnkSweepStep_l9e87d0 {
    u32 field_0x0;
    Transform from;         // 0x4
    Vector3 move;           // 0x60
    Vector3 floor_move;     // 0x6c
    u8 pad_0x78[0xb8 - 0x78];
    Transform to;  // 0xb8
};
static_assert(__builtin_offsetof(UnkSweepStep_l9e87d0, to) == 0xb8, "layout");

// The track that says how many probes a part takes.
struct UnkSweepTweakTrack_l9e87d0 {
    enum Mode : s32 { kWhole = 0, kEachAxis = 1, kInvalid = 0x7fffffff };

    u8 pad_0x0[0x18];
    Mode mode;  // 0x18
};

// What the collider is asked to do.
struct UnkSweepQuery_l9e87d0 {
    UnkSweepQuery_l9e87d0() {
        kind = 3;
        field_0x88 = false;
    }

    void SetLayer(u32 layer) {
        field_0x4 = true;
        layers[2] = layer;
    }

    void SetHit(void* owner, void (*fn)()) {
        hit.owner = owner;
        hit.fn = fn;
    }

    u32 kind;
    bool field_0x4;
    u32 field_0x8 = 1;
    u32 field_0xc;
    UnkSweepCallback_l9e87d0 filter = {};  // 0x10
    UnkSweepCallback_l9e87d0 hit = {};     // 0x20
    UnkSweepCallback_l9e87d0 field_0x30 = {};
    u64 field_0x40 = 0;
    u64 field_0x48 = 0;
    UnkShape* shape = nullptr;  // 0x50
    u32 field_0x58 = 0;
    u8 field_0x5c[0x10];
    bool field_0x6c = true;
    u32 layers[3] = {};                        // 0x70
    Vector3 down = Vector3(0.0f, -1.0f, 0.0f);  // 0x7c
    bool field_0x88;
};
static_assert(__builtin_offsetof(UnkSweepQuery_l9e87d0, field_0x88) == 0x88, "");

// The path: the time step, where it starts, the angles and the body's vectors.
struct UnkSweepProbe_l9e87d0 {
    f32 dt;
    Vector3 start = Vector3(0.0f, 0.0f, 0.0f);        // 0x4
    Vector3 angle = Vector3(0.0f, 0.0f, 0.0f);        // 0x10
    Vector3 field_0x1c = Vector3(0.0f, 0.0f, 0.0f);   // 0x1c
    Vector3 velocity = Vector3(0.0f, 0.0f, 0.0f);     // 0x28
    Vector3 field_0x34 = Vector3(0.0f, 0.0f, 0.0f);   // 0x34
    Vector3 move = Vector3(0.0f, 0.0f, 0.0f);         // 0x40
    Vector3 floor_move = Vector3(0.0f, 0.0f, 0.0f);   // 0x4c
    f32 field_0x58 = -0.3f;
    f32 field_0x5c = g_unk_710164baa0;
};
static_assert(sizeof(UnkSweepProbe_l9e87d0) == 0x60, "");

// The part's probes, behind their count.
struct UnkSweepProbes_l9e87d0 {
    u32 count;
    u8 storage[2 * sizeof(UnkSweepProbe_l9e87d0)];  // 0x4

    UnkSweepProbes_l9e87d0() : count(0) {}

    UnkSweepProbe_l9e87d0* begin() { return reinterpret_cast<UnkSweepProbe_l9e87d0*>(storage); }
    UnkSweepProbe_l9e87d0* end() { return begin() + count; }

    UnkSweepProbe_l9e87d0& Add() {
        UnkSweepProbe_l9e87d0* added = new (end()) UnkSweepProbe_l9e87d0();
        ++count;
        return *added;
    }
};

struct UnkSweepResult_l9e87d0 {
    Vector3 position = Vector3(0.0f, 0.0f, 0.0f);
    Vector3 velocity = Vector3(0.0f, 0.0f, 0.0f);
    Vector3 field_0x18 = Vector3(0.0f, 0.0f, 0.0f);
};
static_assert(sizeof(UnkSweepResult_l9e87d0) == 0x24, "");

// A counted reference that a hit holds.
struct UnkSweepRef_l9e87d0 {
    UnkRefObject* ptr;

    UnkSweepRef_l9e87d0() : ptr(nullptr) {}
    ~UnkSweepRef_l9e87d0() {
        if (UnkRefObject* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// A collision hit (0x48 bytes): what was hit, its id and the hit's values.
struct UnkSweepHit_l9e87d0 {
    UnkSweepRef_l9e87d0 link;
    UnkSweepRef_l9e87d0 field_0x8;
    s32 id;
    f32 values[12];

    UnkSweepHit_l9e87d0() : id(-1), values() {}
};
static_assert(sizeof(UnkSweepHit_l9e87d0) == 0x48, "UnkSweepHit_l9e87d0 layout");

// The hits found on the way, behind their count.
struct UnkSweepHitList_l9e87d0 {
    u32 count;
    u8 storage[32 * sizeof(UnkSweepHit_l9e87d0)];  // 0x4

    UnkSweepHit_l9e87d0* data() { return reinterpret_cast<UnkSweepHit_l9e87d0*>(storage); }

    UnkSweepHitList_l9e87d0() : count(0) {}
    ~UnkSweepHitList_l9e87d0() {
        for (u64 i = 0; i < count; ++i)
            data()[i].~UnkSweepHit_l9e87d0();
    }
};

// What a probe hit; assigned out of line.
struct UnkSweepHits_l9e87d0 {
    bool field_0x0 = false;
    u8 pad_0x1[7];
    u64 field_0x8[10] = {};
    UnkSweepHitList_l9e87d0 list;  // 0x58
    u32 field_0x95c = 0;
    UnkSweepHit_l9e87d0 last;  // 0x960

    UnkSweepHits_l9e87d0() {}
    UnkSweepHits_l9e87d0& operator=(const UnkSweepHits_l9e87d0& other) asm("fn_71009e9100");
};
static_assert(sizeof(UnkSweepHits_l9e87d0) == 0x9a8, "");

// The step's move along the floor the body stands on.
static inline Vector3 FloorMove(UnkSweepMovement_l9e87d0* self, const Vector3& floor, const Vector3& move) {
    return fn_71010d23c4(reinterpret_cast<UnkMoveComp_l0d23c4*>(self), &floor, &move);
}

void fn_71009e87d0(UnkSweepMovement_l9e87d0* self, UnkSweepStep_l9e87d0* step, f32 dt) {
    UnkMorphBallMovement_9db0* movement = reinterpret_cast<UnkMorphBallMovement_9db0*>(self);
    u32 mask = fn_71010d32b8(movement) ? self->field_0x3d0 : self->field_0x3cc;

    s32 parts = 1;
    f32 scale = 1.0f;
    if (self->field_0x3a8 && self->owner->animation && fn_710117b348(self->owner->animation, fn_7100d24d58())) {
        f32 longest = fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)) ? 10.0f : 35.0f;
        f32 length = Length(step->move);
        if (length > longest) {
            parts = static_cast<s32>(ceilf(length / longest));
            if (parts != 1)
                scale = 1.0f / parts;
        }
    }

    UnkSweepHits_l9e87d0 hits;
    UnkSweepResult_l9e87d0 result;
    Vector3 from = step->from.GetTranslation();
    Vector3 move = step->move;

    UnkSweepQuery_l9e87d0 query;
    query.shape = fn_7100976588(reinterpret_cast<UnkFlagged*>(self));
    query.layers[0] = mask;
    query.layers[1] = mask;
    query.SetLayer(self->layer);
    query.field_0xc = 2;
    query.SetHit(self->hit.owner, self->hit.fn);
    query.field_0x30 = self->field_0x5228;
    query.filter = self->filter;

    UnkTrackQuery found = {fn_7100d3370c(), nullptr, -1.0f};
    fn_710117b08c(self->owner->animation, &found);
    UnkSweepTweakTrack_l9e87d0::Mode mode = UnkSweepTweakTrack_l9e87d0::kWhole;
    if (found.result) {
        mode = reinterpret_cast<const UnkSweepTweakTrack_l9e87d0*>(found.result)->mode;
        if (mode == UnkSweepTweakTrack_l9e87d0::kInvalid)
            mode = UnkSweepTweakTrack_l9e87d0::kWhole;
    }

    for (s32 i = 0; i < parts; ++i) {
        step->move = move * scale;
        step->floor_move =
            FloorMove(self, fn_71010d252c(self->on_ground, reinterpret_cast<const UnkContact_ovb0048*>(self->contact)),
                      step->move);

        UnkSweepProbes_l9e87d0 probes;
        switch (mode) {
        case UnkSweepTweakTrack_l9e87d0::kWhole: {
            UnkSweepProbe_l9e87d0& probe = probes.Add();
            probe.dt = dt * scale;
            probe.angle = Vector3(0.0f, 0.0f, 0.0f);
            probe.field_0x34 = self->field_0x208;
            probe.velocity = self->velocity;
            probe.field_0x1c = self->field_0x1e4;
            probe.move = step->move;
            probe.floor_move = step->floor_move;
            break;
        }
        case UnkSweepTweakTrack_l9e87d0::kEachAxis: {
            UnkSweepProbe_l9e87d0& up = probes.Add();
            up.dt = dt * scale;
            up.angle = Vector3(0.0f, 0.0f, 0.0f);
            up.field_0x34 = Vector3(0.0f, self->field_0x208.y, self->field_0x208.z);
            up.velocity = Vector3(0.0f, self->velocity.y, self->velocity.z);
            up.field_0x1c = Vector3(0.0f, self->field_0x1e4.y, self->field_0x1e4.z);
            up.move = Vector3(0.0f, step->move.y, step->move.z);
            up.floor_move = Vector3(0.0f, step->floor_move.y, step->floor_move.z);

            UnkSweepProbe_l9e87d0& along = probes.Add();
            along.dt = dt * scale;
            along.angle = Vector3(0.0f, 0.0f, 0.0f);
            along.field_0x34 = Vector3(self->field_0x208.x, 0.0f, self->field_0x208.z);
            along.velocity = Vector3(self->velocity.x, 0.0f, self->velocity.z);
            along.field_0x1c = Vector3(self->field_0x1e4.x, 0.0f, self->field_0x1e4.z);
            along.move = Vector3(step->move.x, 0.0f, step->move.z);
            along.floor_move = Vector3(step->floor_move.x, 0.0f, step->floor_move.z);
            break;
        }
        default:
            break;
        }

        Vector3 velocity(0.0f, 0.0f, 0.0f);
        Vector3 position(0.0f, 0.0f, 0.0f);
        Vector3 field_0x208(0.0f, 0.0f, 0.0f);
        Vector3 start = step->from.GetTranslation();
        for (UnkSweepProbe_l9e87d0* probe = probes.begin(); probe != probes.end(); ++probe) {
            step->move = probe->move;
            step->floor_move = probe->floor_move;
            probe->start = start;
            result = UnkSweepResult_l9e87d0();
            hits = UnkSweepHits_l9e87d0();
            fn_7100d4c198(self->collider, reinterpret_cast<UnkGrabQuery_l13cf3c*>(&query),
                          reinterpret_cast<const UnkGrabProbe_l13cf3c*>(probe),
                          reinterpret_cast<UnkGrabHit_l13cf3c*>(&result), &hits);
            position = result.position;
            velocity = velocity + result.velocity;
            field_0x208 = field_0x208 + result.field_0x18;
            start = position;
        }
        step->from.SetTranslation(position);
        step->to.SetTranslation(position);
        self->velocity = velocity;
        self->field_0x208 = field_0x208;
    }

    step->from.SetTranslation(from);
    if (!self->field_0x3a8)
        fn_7100979514(movement, reinterpret_cast<UnkMorphBallHitList_9db0*>(&hits.list));
}
