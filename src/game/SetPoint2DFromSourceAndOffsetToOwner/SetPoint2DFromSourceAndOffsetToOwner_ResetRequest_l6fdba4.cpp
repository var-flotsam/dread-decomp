// Unit 1118: runs and forgets the pending callback, then resets the kept follow-path request by assigning
// a fresh one over it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/UnkTU1118.h"
#include "game/UnkTU83.h"
#include "game/behaviortree/CFlyingFollowPathAction.h"
#include "types.h"

template <class T>
struct UnkCopiedVector;
struct UnkThreeWords;

// The object's vtable, which an assignment leaves alone.
struct UnkRequestHead_l6fdba4 {
    void* vtable;

    UnkRequestHead_l6fdba4() {}
    UnkRequestHead_l6fdba4& operator=(const UnkRequestHead_l6fdba4&) { return *this; }
};

// Two words, cleared on construction (a callback: context and function).
struct UnkTwoWords_l6fdba4 {
    u64 first = 0;
    u64 second = 0;
};

// The values every kind of request has, each with its "set" flag after it.
struct UnkRequestBase_l6fdba4 : UnkRequestHead_l6fdba4 {
    base::math::Vector3 field_0x8;
    bool has_0x8;  // 0x14
    f32 speed;     // 0x18
    bool has_speed;
    UnkTwoWords_l6fdba4 callback;  // 0x20
    bool has_callback;             // 0x30
    u32 kind;                      // 0x34

    // The deriving kind's vtable goes in after the values, as its own constructor would put it.
    explicit UnkRequestBase_l6fdba4(char* kind_vtable)
        : field_0x8(0.0f, 0.0f, 0.0f), has_0x8(false), has_speed(false), has_callback(false) {
        vtable = kind_vtable;
    }
};

// The request's points: its assignment is out of line.
struct UnkRequestPoints_l6fdba4 : base::global::CRntVector<base::math::Vector3> {
    UnkRequestPoints_l6fdba4() : CRntVector(15) {}
    UnkRequestPoints_l6fdba4& operator=(const UnkRequestPoints_l6fdba4& other) {
        fn_71000cbcf0(reinterpret_cast<UnkCopiedVector<UnkThreeWords>*>(this),
                      reinterpret_cast<const UnkCopiedVector<UnkThreeWords>*>(&other));
        return *this;
    }
};

// A request to follow a path (kind 2; vtable g_unk_7101a264d0).
struct UnkPathRequest_l6fdba4 : UnkRequestBase_l6fdba4 {
    u64 path;  // 0x38
    bool has_path;
    u32 path_index;  // 0x44
    bool has_path_index;
    f32 field_0x4c;
    bool has_0x4c;
    f32 min_distance;  // 0x54
    bool has_min_distance;
    f32 max_distance;  // 0x5c
    bool has_max_distance;
    f32 field_0x64;
    bool has_0x64;
    f32 field_0x6c;
    bool has_0x6c;
    f32 field_0x74;
    bool has_0x74;
    base::math::Vector3 direction;  // 0x7c
    bool has_direction;             // 0x88
    f32 field_0x8c;
    bool has_0x8c;  // 0x90
    bool field_0x91;
    bool has_0x91;
    bool field_0x93;
    bool has_0x93;
    s32 node;  // 0x98
    bool has_node;
    bool field_0x9d;
    bool has_0x9d;
    bool field_0x9f;
    bool has_0x9f;  // 0xa0
    UnkTwoWords_l6fdba4 field_0xa8;
    bool has_0xa8;  // 0xb8
    UnkTwoWords_l6fdba4 field_0xc0;
    bool has_0xc0;                      // 0xd0
    UnkRequestPoints_l6fdba4 points;    // 0xd8
    bool has_points;                    // 0x100
    bool field_0x101;
    bool has_0x101;
    bool field_0x103;
    bool has_0x103;
    bool field_0x105;
    bool has_0x105;

    UnkPathRequest_l6fdba4()
        : UnkRequestBase_l6fdba4(g_unk_7101a264d0 + 0x10), has_path(false), has_path_index(false), has_0x4c(false), has_min_distance(false), has_max_distance(false),
          has_0x64(false), has_0x6c(false), has_0x74(false), direction(0.0f, 0.0f, 0.0f), has_direction(false),
          has_0x8c(false), has_0x91(false), has_0x93(false), has_node(false), has_0x9d(false), has_0x9f(false),
          has_0xa8(false), has_0xc0(false), has_points(false), has_0x101(false), has_0x103(false),
          has_0x105(false) {
        kind = 2;
    }
    UnkPathRequest_l6fdba4& operator=(const UnkPathRequest_l6fdba4&) = default;
    ~UnkPathRequest_l6fdba4() {
        vtable = g_unk_7101a264d0 + 0x10;
        points.Free();
    }
};
static_assert(__builtin_offsetof(UnkPathRequest_l6fdba4, direction) == 0x7c, "layout");
static_assert(__builtin_offsetof(UnkPathRequest_l6fdba4, points) == 0xd8, "layout");
static_assert(sizeof(UnkPathRequest_l6fdba4) == 0x108, "layout");

// A pending call: run once with an argument, then forgotten.
struct UnkPendingCall_l6fdba4 {
    void* context;
    void (*function)(void* context, void* arg);

    void Run(void* arg) {
        if (function) {
            function(context, arg);
            context = nullptr;
            function = nullptr;
        }
    }
};

struct UnkTU1118Resettable {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x20];
    UnkPendingCall_l6fdba4 pending;  // 0x58
    u8 pad_0x68[0x98];
    UnkPathRequest_l6fdba4 request;  // 0x100
};

void fn_71006fdba4(UnkTU1118Resettable* self) {
    self->pending.Run(self->owner);
    self->request = UnkPathRequest_l6fdba4();
}
