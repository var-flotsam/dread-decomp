// behaviortree::CQuetzoaFollowPathAction's unit (tools/tu_map.py, unit 970): updates the node. While the owner's
// navigation follows a path it turns the owner towards the path when it looks the other way near the segment's
// start, eases its speed factor meanwhile and hands a new path request to the navigation; off a path it starts
// again (fn_710064755c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkFollowPathRequest.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU2523.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::ReflectedObject;

// The two sides the owner can face.
extern const CVector3D g_unk_710164a3b0 __attribute__((visibility("hidden")));
extern const CVector3D g_unk_710164a3bc __attribute__((visibility("hidden")));

struct UnkPathMode_l647864 {
    u8 pad_0x0[0x10];
    u32 mode;  // 0x10
};

struct UnkPathSource_l647864 {
    u8 pad_0x0[0x10];
    UnkPathMode_l647864* mode;  // 0x10
};

// The segment of the path the navigation is on.
struct UnkPathStep_l647864 {
    u8 pad_0x0[0xc0];
    CVector2D position;  // 0xc0
    u8 pad_0xc8[0xd4 - 0xc8];
    CVector2D from;  // 0xd4
    CVector2D to;    // 0xdc
};

struct UnkPathTarget_l647864 {
    UnkPathSource_l647864* source;  // 0x0
    u8 pad_0x8[0x8];
    UnkPathStep_l647864* path;  // 0x10
};

struct UnkNavigation_l647864 {
    u8 pad_0x0[0xb0];
    UnkPathTarget_l647864* target;  // 0xb0
};

struct UnkMovement_l647864 {
    u8 pad_0x0[0x40];
    CVector3D heading;  // 0x40
};

struct UnkOwner_l647864 {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f0 - 0x78];
    UnkMovement_l647864* movement;  // 0x1f0
    u8 pad_0x1f8[0x240 - 0x1f8];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    UnkNavigation_l647864* navigation;  // 0x298

    Vector3 Position() const { return Vector3(transform.m[3], transform.m[7], transform.m[11]); }
};
static_assert(__builtin_offsetof(UnkOwner_l647864, navigation) == 0x298, "UnkOwner_l647864 layout");

struct UnkQuetzoaFollowPath_l647864 {
    u8 pad_0x0[0x18];
    UnkOwner_l647864* owner;  // 0x18
    u8 pad_0x20[0x2c - 0x20];
    bool turning_to_path;   // 0x2c
    f32 speed_factor;       // 0x30
    bool flee;              // 0x34
    f32 speed_multiplier;   // 0x38
    Vector3 last_velocity;  // 0x3c
};

struct UnkQuetzoaFollowPath_l64755c;

void fn_710064755c(UnkQuetzoaFollowPath_l64755c* self);

// The request as include/game/UnkFollowPathRequest.h has it, but the constructor here clears its members in another
// order.
struct UnkFollowPathRequest_l647864 {
    void* vtable;
    UnkRequestVector field_0x8;
    UnkRequestValue<f32> speed;  // 0x18
    UnkRequestCallback callback;  // 0x20
    bool has_callback;  // 0x30
    u32 kind;  // 0x34
    UnkRequestPath path;  // 0x38
    UnkRequestValue<u32> path_index;  // 0x44
    UnkRequestValue<f32> field_0x4c;
    UnkRequestValue<f32> hare_distance;  // 0x54
    UnkRequestValue<f32> acceleration;  // 0x5c
    UnkRequestValue<f32> field_0x64;
    UnkRequestValue<f32> field_0x6c;
    UnkRequestValue<f32> field_0x74;
    UnkRequestVector direction;  // 0x7c
    f32 field_0x8c;
    bool field_0x90;
    UnkRequestValue<bool> field_0x91;
    UnkRequestValue<bool> field_0x93;
    s32 node;  // 0x98
    bool has_node;  // 0x9c
    UnkRequestValue<bool> field_0x9d;
    bool field_0x9f;  // whether it is set is the first slot's flag
    UnkRequestSlot field_0xa0[2];
    UnkRequestBytes list;  // 0xd0
    u32 field_0xe8;
    bool field_0xec;
    u32 field_0xf0;
    base::IAllocator* allocator;  // 0xf8
    bool field_0x100;
    UnkRequestValue<bool> field_0x101;
    UnkRequestValue<bool> field_0x103;
    UnkRequestValue<bool> field_0x105;

    UnkFollowPathRequest_l647864() {
        speed.has = false;
        callback.Clear();
        has_callback = false;
        kind = 0;
        vtable = g_unk_7101a264d0 + 0x10;
        field_0x8.Clear();
        path.has = false;
        path_index.has = false;
        field_0x4c.has = false;
        hare_distance.has = false;
        acceleration.has = false;
        field_0x64.has = false;
        field_0x6c.has = false;
        field_0x74.has = false;
        field_0x90 = false;
        field_0x91.has = false;
        field_0x93.has = false;
        has_node = false;
        field_0x9d.has = false;
        field_0xa0[0].Clear();
        field_0xa0[1].Clear();
        list.Clear();
        direction.Clear();
        field_0xe8 = 10;
        field_0xec = true;
        field_0xf0 = 15;
        allocator = GetDefaultAllocator();
        field_0x100 = false;
        field_0x101.has = false;
        field_0x103.has = false;
        field_0x105.has = false;
    }

    ~UnkFollowPathRequest_l647864() {
        vtable = g_unk_7101a264d0 + 0x10;
        if (list.data) {
            list.size = 0;
            allocator->Free(list.data);
            list.capacity = 0;
        }
    }
};
static_assert(sizeof(UnkFollowPathRequest_l647864) == 0x108, "UnkFollowPathRequest_l647864 layout");

// Whether the navigation follows a path now.
static inline bool IsOnPath_l647864(const UnkPathTarget_l647864* target) {
    return target->source && target->source->mode && target->source->mode->mode == 2 && target->path;
}

static inline CVector2D Sub_l647864(const CVector2D& a, const CVector2D& b) {
    return {a.x - b.x, a.y - b.y};
}

static inline f32 Length_l647864(const CVector2D& v) {
    return sqrtf(v.x * v.x + v.y * v.y);
}

static inline f32 Sign_l647864(f32 x) {
    return (f32)((x > 0.0f) - (x < 0.0f));
}

// The share t of the way, held to [0, 1].
static inline f32 Clamp01_l647864(f32 t) {
    return t <= 0.0f ? 0.0f : !(t >= 1.0f) ? t : 1.0f;
}

static inline f32 Lerp_l647864(f32 a, f32 b, f32 t) {
    if (t >= 1.0f)
        return b;
    if (t < 0.0f)
        return a;
    return t * b + (1.0f - t) * a;
}

s32 fn_7100647864(UnkQuetzoaFollowPath_l647864* self) {
    if (ReflectedObject* object = self->owner->ai) {
        const bool is_quetzoa = fn_710009d50c(object->refl_GetDynamicClass(), fn_7100649630());
        UnkNavigation_l647864* navigation = self->owner->navigation;
        if (is_quetzoa && navigation) {
            if (IsOnPath_l647864(navigation->target)) {
                const f32 position_y = navigation->target->path->position.y;
                const f32 position_x = navigation->target->path->position.x;
                UnkMovement_l647864* movement = self->owner->movement;
                CVector2D facing;
                {
                    const Matrix44& transform = fn_710002614c(&self->owner->transform);
                    Vector3 forward(transform.m[2], transform.m[6], transform.m[10]);
                    fn_710007b430(&facing, reinterpret_cast<const CVector3D*>(&forward));
                }
                const CVector2D to = navigation->target->path->to;
                CVector2D along = Sub_l647864(to, {position_x, position_y});
                const f32 length = Length_l647864(along);
                if (length != 0.0f) {
                    const f32 scale = 1.0f / length;
                    along.x *= scale;
                    along.y *= scale;
                }
                CVector2D heading;
                fn_710007b430(&heading, &movement->heading);
                const UnkPathStep_l647864* path = navigation->target->path;
                const f32 share = Clamp01_l647864(Length_l647864(Sub_l647864(path->position, path->from)) / 250.0f);

                UnkFollowPathRequest_l647864 request;
                request.kind = 2;
                if (share < 1.0f && along.x * facing.x + along.y * facing.y < 0.0f) {
                    CVector2D here;
                    {
                        const Vector3 here3 = self->owner->Position();
                        fn_710007b430(&here, reinterpret_cast<const CVector3D*>(&here3));
                    }
                    CVector2D way = Sub_l647864(to, here);
                    const f32 distance = Length_l647864(way);
                    const f32 side = distance == 0.0f ? way.x : way.x * (1.0f / distance);
                    const CVector3D turned = side >= 0.0f ? g_unk_710164a3b0 : g_unk_710164a3bc;
                    request.field_0x8.Set(reinterpret_cast<const Vector3&>(turned));
                    self->turning_to_path = true;
                } else if (Sign_l647864(facing.x) == Sign_l647864(heading.x)) {
                    self->turning_to_path = false;
                }

                f32* speed = &self->speed_factor;
                f32 acceleration = 1.0f;
                if (self->turning_to_path) {
                    const f32 limit = Lerp_l647864(0.2f, 1.0f, share);
                    *speed = *speed < limit ? *speed : limit;
                    acceleration = 10.0f;
                } else {
                    self->speed_factor = 1.0f;
                    if (self->flee)
                        *speed = self->speed_multiplier;
                    else
                        acceleration = 0.5f;
                }

                const Vector3 at = self->owner->Position();
                const Vector3 offset(position_x - at.x, position_y - at.y, 0.0f - at.z);
                if (offset.x * self->last_velocity.x + offset.y * self->last_velocity.y +
                        offset.z * self->last_velocity.z <
                    0.0f) {
                    acceleration = 100.0f;
                    *speed = 0.0f;
                }
                {
                    UnkKraidCreatureVec velocity = fn_7100d7be08(self->owner);
                    self->last_velocity.x = velocity.x;
                    self->last_velocity.y = velocity.y;
                    self->last_velocity.z = velocity.z;
                }
                request.acceleration.value = acceleration;
                request.acceleration.has = true;
                request.speed.Set(*speed);
                fn_71006f4b0c(navigation, &request, 0);
            } else {
                fn_710064755c(reinterpret_cast<UnkQuetzoaFollowPath_l64755c*>(self));
            }
            return 2;
        }
    }
    return 6;
}
