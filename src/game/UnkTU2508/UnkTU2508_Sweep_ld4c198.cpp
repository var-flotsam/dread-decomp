// build-flags: debug-info
// Unit 2508: moves a body through the world for one step: sweeps it along its predicted path, again from
// each hit until its speed or its time is used up, then moves it over what is left and writes where it ended.
// A sweep can be resumed from a saved state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include <algorithm>

#include "base/RefCounted.h"
#include "base/math/Vector3.h"
#include "game/UnkStaticZero_71726b5354.h"
#include "game/UnkTU0.h"
#include "game/UnkTU58.h"
#include "game/UnkUnusedArg_b49.h"
#include "types.h"

using base::math::Vector3;

struct UnkShape;

inline Vector3 operator+(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vector3 operator*(const Vector3& v, f32 s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}

inline Vector3 operator*(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

inline Vector3& operator*=(Vector3& v, f32 s) {
    v.x *= s;
    v.y *= s;
    v.z *= s;
    return v;
}

// A temporary is scaled in place.
inline Vector3 operator*(Vector3&& v, f32 s) {
    v *= s;
    return v;
}

inline void SetZero_ld4c198(Vector3& v) {
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
}

inline f32 LengthSq(const Vector3& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

inline f32 Length(const Vector3& v) {
    return sqrtf(LengthSq(v));
}

inline bool IsZero_ld4c198(f32 value, f32 tolerance) {
    return value - tolerance <= 0.0f && value + tolerance >= 0.0f;
}

inline Vector3& operator+=(Vector3& v, const Vector3& by) {
    v.x += by.x;
    v.y += by.y;
    v.z += by.z;
    return v;
}

inline Vector3 Scaled_ld4c198(Vector3 v, f32 s) {
    v *= s;
    return v;
}

// v over the time it took; the second scales its own copy.
inline Vector3 PerSecond_ld4c198(const Vector3& v, const f32& time) {
    const f32 inverse = 1.0f / time;
    const Vector3 rate(inverse * v.x, inverse * v.y, inverse * v.z);
    return rate;
}

inline Vector3 PerSecondCopy_ld4c198(Vector3 v, f32 time) {
    v *= 1.0f / time;
    return v;
}

struct UnkSweepObject_ld4c198 : base::RefCounted {
    void* target;  // 0x10
};

// A counted reference to the object that was hit.
struct UnkSweepRef_ld4c198 {
    UnkSweepObject_ld4c198* ptr;

    UnkSweepRef_ld4c198() : ptr(nullptr) {}
    ~UnkSweepRef_ld4c198() {
        if (UnkSweepObject_ld4c198* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    void Reset() {
        if (UnkSweepObject_ld4c198* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
            ptr = nullptr;
        }
    }
};

struct UnkSweepHit_ld4c198 {
    UnkSweepRef_ld4c198 object;
    UnkSweepRef_ld4c198 field_0x8;
    s32 id;              // 0x10
    Vector3 point;       // 0x14
    Vector3 field_0x20;
    Vector3 normal;      // 0x2c
    f32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkSweepHit_ld4c198()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0.0f),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkSweepHit_ld4c198) == 0x48, "UnkSweepHit_ld4c198 layout");

// Up to 32 hits, built as they are added; packed like the game's, right after its count.
struct UnkSweepHits_ld4c198 {
    u32 count;
    u8 storage[32 * sizeof(UnkSweepHit_ld4c198)];  // 0x4

    UnkSweepHits_ld4c198() : count(0) {}
    ~UnkSweepHits_ld4c198() {
        for (u64 i = 0; i < count; ++i)
            begin()[i].~UnkSweepHit_ld4c198();
    }
    UnkSweepHit_ld4c198* begin() { return reinterpret_cast<UnkSweepHit_ld4c198*>(storage); }
};

// How far a sweep has got.
struct UnkSweepState_ld4c198 {
    bool valid;
    UnkShape* shape;         // 0x8
    u32 iteration;           // 0x10
    Vector3 velocity;        // 0x14
    Vector3 path_velocity;   // 0x20: the mean one over the step
    Vector3 final_velocity;  // 0x2c
    Vector3 position;        // 0x38
    Vector3 field_0x44;
    f32 time;                // 0x50: what is left of the step
    f32 margin;              // 0x54
    UnkSweepHits_ld4c198 hits;  // 0x58
    u32 flags;               // 0x95c
    UnkSweepHit_ld4c198 last_hit;  // 0x960

    UnkSweepState_ld4c198()
        : valid(false), shape(nullptr), iteration(0), velocity(0.0f, 0.0f, 0.0f), path_velocity(0.0f, 0.0f, 0.0f),
          final_velocity(0.0f, 0.0f, 0.0f), position(0.0f, 0.0f, 0.0f), field_0x44(0.0f, 0.0f, 0.0f), time(0.0f),
          margin(0.0f), flags(0) {}
    UnkSweepState_ld4c198& operator=(const UnkSweepState_ld4c198& other) asm("fn_7100d4cf04");
};
static_assert(__builtin_offsetof(UnkSweepState_ld4c198, hits) == 0x58, "UnkSweepState_ld4c198 layout");
static_assert(__builtin_offsetof(UnkSweepState_ld4c198, flags) == 0x95c, "UnkSweepState_ld4c198 layout");
static_assert(__builtin_offsetof(UnkSweepState_ld4c198, last_hit) == 0x960, "UnkSweepState_ld4c198 layout");

// What moves, and how.
struct UnkSweepBody_ld4c198 {
    f32 time;
    Vector3 position;       // 0x4
    Vector3 field_0x10;
    Vector3 push;           // 0x1c
    Vector3 velocity;       // 0x28
    Vector3 acceleration;   // 0x34
    Vector3 field_0x40;
    Vector3 displacement;   // 0x4c
    f32 field_0x58;
    f32 margin;             // 0x5c
};
static_assert(sizeof(UnkSweepBody_ld4c198) == 0x60, "UnkSweepBody_ld4c198 layout");

// A function and what it is called on.
template <class F>
struct UnkSweepCallback_ld4c198 {
    void* owner;
    F* fn;

    UnkSweepCallback_ld4c198(const UnkSweepCallback_ld4c198& other) : owner(other.owner), fn(other.fn) {}
};

struct UnkSweepPair_ld4c198 {
    u32 first;
    u32 second;
};

struct UnkSweepPairs_ld4c198 {
    u32 count;
    UnkSweepPair_ld4c198 data[2];

    UnkSweepPairs_ld4c198(const UnkSweepPairs_ld4c198& other) {
        __builtin_memcpy(data, other.data, other.count * sizeof(UnkSweepPair_ld4c198));
        count = other.count;
    }
};

struct UnkSweepQuery_ld4c198 {
    u32 max_iterations;
    bool field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    UnkSweepCallback_ld4c198<void()> filter;  // 0x10
    UnkSweepCallback_ld4c198<void()> hit;     // 0x20
    UnkSweepCallback_ld4c198<void(void*, UnkSweepQuery_ld4c198*, const UnkSweepBody_ld4c198*, UnkSweepState_ld4c198*)>
        swept;  // 0x30
    UnkSweepCallback_ld4c198<void(void*, const Vector3*, UnkSweepState_ld4c198*)> moved;  // 0x40
    UnkShape* shape;               // 0x50
    UnkSweepPairs_ld4c198 pairs;   // 0x58
    bool field_0x6c;
    u32 layers[3];                 // 0x70
    Vector3 down;                  // 0x7c
    bool move_rest;                // 0x88
};
static_assert(__builtin_offsetof(UnkSweepQuery_ld4c198, move_rest) == 0x88, "UnkSweepQuery_ld4c198 layout");

struct UnkSweepResult_ld4c198 {
    Vector3 position;
    Vector3 velocity;
    Vector3 field_0x18;
};

// Where a body is going.
struct UnkSweepPrediction_ld4c198 {
    Vector3 step;           // 0x0
    Vector3 field_0xc;
    Vector3 rate;           // 0x18
    f32 speed;              // 0x24
    Vector3 offset;         // 0x28
    f32 distance;           // 0x34
    Vector3 direction;      // 0x38
    Vector3 extension;      // 0x44
    Vector3 extended;       // 0x50
    f32 extended_distance;  // 0x5c
    f32 margin_ratio;       // 0x60

    UnkSweepPrediction_ld4c198() {}

    // The offset's length and direction, and the offset made longer by a margin.
    void Extend(const f32& margin) {
        distance = Length(offset);
        if (distance > FLT_EPSILON)
            direction = (1.0f / distance) * offset;
        else
            SetZero_ld4c198(direction);
        extension = direction * margin;
        extended = offset + extension;
        extended_distance = distance + margin;
        margin_ratio = margin / extended_distance;
    }

    explicit UnkSweepPrediction_ld4c198(const UnkSweepBody_ld4c198& body) {
        step = body.time * body.velocity + body.time * body.time * (body.acceleration * 0.5f);
        field_0xc = PerSecondCopy_ld4c198(body.field_0x40, body.time);
        rate = PerSecond_ld4c198(body.displacement, body.time);
        speed = Length(rate);
        offset = step + body.displacement;
        Extend(body.margin);
    }

    explicit UnkSweepPrediction_ld4c198(const UnkSweepState_ld4c198& state) {
        step = state.time * state.path_velocity;
        field_0xc = Vector3(state.velocity.x, state.velocity.y, state.velocity.z);
        rate = state.velocity;
        speed = Length(rate);
        offset = state.time * state.velocity + step;
        Extend(state.margin);
    }
};
static_assert(sizeof(UnkSweepPrediction_ld4c198) == 0x64, "UnkSweepPrediction_ld4c198 layout");

// The types its two callees and its callers name.
struct UnkMovePrediction_ld4cd3c;
struct UnkMoveState_ld4cd3c;
struct UnkMover_ld4d054;
struct UnkStep_ld4d054;
struct UnkMove_ld4d054;
struct UnkResult_ld4d054;
struct UnkGrabQuery_l13cf3c;
struct UnkGrabProbe_l13cf3c;
struct UnkGrabHit_l13cf3c;

void fn_7100d4cd3c(UnkMovePrediction_ld4cd3c* out, const void*, const UnkMoveState_ld4cd3c* state);
void fn_7100d4d054(void* self, const UnkMover_ld4d054* mover, const UnkStep_ld4d054* step, const UnkMove_ld4d054* move,
                   UnkUnusedArg_b49, UnkResult_ld4d054* result);

// One sweep of the body along its prediction.
static inline void Sweep_ld4c198(void* self, const UnkSweepQuery_ld4c198& query, const UnkSweepBody_ld4c198& body,
                                 const UnkSweepPrediction_ld4c198& prediction, UnkSweepState_ld4c198* state) {
    fn_7100d4d054(self, reinterpret_cast<const UnkMover_ld4d054*>(&query),
                  reinterpret_cast<const UnkStep_ld4d054*>(&body),
                  reinterpret_cast<const UnkMove_ld4d054*>(&prediction), UnkUnusedArg_b49(),
                  reinterpret_cast<UnkResult_ld4d054*>(state));
}

void fn_7100d4c198(void* self, UnkGrabQuery_l13cf3c* query_, const UnkGrabProbe_l13cf3c* body_,
                   UnkGrabHit_l13cf3c* result_, void* saved_) {
    UnkSweepQuery_ld4c198* query = reinterpret_cast<UnkSweepQuery_ld4c198*>(query_);
    const UnkSweepBody_ld4c198* body = reinterpret_cast<const UnkSweepBody_ld4c198*>(body_);
    UnkSweepResult_ld4c198* result = reinterpret_cast<UnkSweepResult_ld4c198*>(result_);
    UnkSweepState_ld4c198* saved = static_cast<UnkSweepState_ld4c198*>(saved_);
    UnkSweepPrediction_ld4c198 start;
    fn_7100d4cd3c(reinterpret_cast<UnkMovePrediction_ld4cd3c*>(&start), query,
                  reinterpret_cast<const UnkMoveState_ld4cd3c*>(body));
    UnkSweepState_ld4c198 state;
    bool resumed;
    if (saved && saved->valid) {
        state = *saved;
        state.shape = query->shape;
        state.iteration = 0;
        state.position = body->position;
        state.field_0x44 = body->field_0x10;
        state.time = body->time;
        state.last_hit.object.Reset();
        state.last_hit.field_0x8.Reset();
        state.last_hit.flags = UnkGetStaticZero_71726b5354().value;
        resumed = true;
    } else {
        state.valid = true;
        state.shape = query->shape;
        state.iteration = 0;
        state.velocity = start.rate;
        state.path_velocity = body->push + body->velocity + body->acceleration * 0.5f * body->time;
        state.final_velocity = body->velocity + body->acceleration * body->time;
        state.position = body->position;
        state.field_0x44 = body->field_0x10;
        state.time = body->time;
        state.margin = body->margin;
        resumed = false;
    }

    bool done = false;
    for (state.iteration = 0; !done && state.iteration < query->max_iterations; ++state.iteration) {
        if (IsZero_ld4c198(state.velocity.x, 0.001f) && IsZero_ld4c198(state.velocity.y, 0.001f) &&
            IsZero_ld4c198(state.path_velocity.x, 0.001f) && IsZero_ld4c198(state.path_velocity.y, 0.001f) &&
            state.path_velocity.z - 0.001f <= 0.0f && state.path_velocity.z + 0.001f >= 0.0f) {
            state.velocity = Vector3(0.0f, 0.0f, 0.0f);
            state.path_velocity = Vector3(0.0f, 0.0f, 0.0f);
            done = true;
        } else if (state.time >= FLT_EPSILON) {
            bool last = state.iteration + 1 >= query->max_iterations;
            UnkSweepQuery_ld4c198 step_query = *query;
            if (!last)
                step_query.field_0x8 = 0;
            UnkSweepBody_ld4c198 step_body = *body;
            bool from_state = resumed;
            if (state.iteration > 0) {
                step_body.time = state.time;
                step_body.position = state.position;
                step_body.field_0x10 = state.field_0x44;
                step_body.displacement = Scaled_ld4c198(state.velocity, state.time);
                step_body.velocity = state.final_velocity;
                step_body.margin = state.margin;
                from_state = true;
            }
            if (!from_state) {
                UnkSweepPrediction_ld4c198 prediction(step_body);
                Sweep_ld4c198(self, step_query, step_body, prediction, &state);
            } else {
                UnkSweepPrediction_ld4c198 prediction(state);
                Sweep_ld4c198(self, step_query, step_body, prediction, &state);
            }
        } else {
            done = true;
        }
    }

    if (query->swept.fn)
        query->swept.fn(query->swept.owner, query, body, &state);

    if (state.time >= FLT_EPSILON) {
        Vector3 move = state.velocity + state.path_velocity;
        if (!(IsZero_ld4c198(move.x, 0.00001f) && IsZero_ld4c198(move.y, 0.00001f) &&
              IsZero_ld4c198(move.z, 0.00001f))) {
            f32 frames = query->max_iterations > 1 ? 1.0f : 1.5f;
            f32 time = std::min(state.time, fn_7100080e30(g_unk_7101d47328) * frames);
            if (query->move_rest) {
                move = move * time;
                const Vector3 old_position = state.position;
                if (state.hits.count >= 2 && !(state.last_hit.object.ptr && state.last_hit.object.ptr->target) &&
                    !(state.flags & 1)) {
                    f32 length_sq = LengthSq(move);
                    if (length_sq > 25.0f)
                        move *= 5.0f / sqrtf(length_sq);
                    state.position += move;
                } else {
                    state.position += move;
                }
                if (query->moved.fn)
                    query->moved.fn(query->moved.owner, &old_position, &state);
            }
        }
    }

    if (saved)
        *saved = state;
    result->position = state.position;
    result->velocity = state.final_velocity;
    result->field_0x18 = Vector3(0.0f, 0.0f, 0.0f);
}
