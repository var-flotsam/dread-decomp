// behaviortree::CXParasiteGoToPointAction's unit (tools/tu_map.py unit 1095): the start: takes the
// tunables the action leaves unset from the X parasite's char class and, when it zigzags, fills its
// path with points alternating to each side of the line to the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdlib.h>

#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkStruct_0x68;

struct UnkXParasiteCharClass_l6e2598 : ReflectedObject {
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
    virtual f32 vf_0xb0(UnkActor* actor);

    u8 pad_0x8[0x50c];
    f32 field_0x514;
    f32 field_0x518;
    f32 field_0x51c;
    f32 field_0x520;
    u8 field_0x524;
    u8 pad_0x525[3];
    f32 field_0x528;
};
static_assert(__builtin_offsetof(UnkXParasiteCharClass_l6e2598, field_0x528) == 0x528, "layout");

struct UnkXParasiteAI_l6e2598 : ReflectedObject {
    u8 pad_0x8[8];
    ReflectedObject* charclass;  // 0x10
};

struct UnkXParasiteGoToPointAction_l6e2598 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0x21];
    bool zigzag;  // 0x41
    u8 pad_0x42[2];
    base::math::Vector3 target;     // 0x44
    base::math::Vector3 direction;  // 0x50
    f32 field_0x5c;
    f32 field_0x60;
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
    u8 field_0x70;
    f32 field_0x74;
    base::global::CRntVector<base::math::Vector3> path;  // 0x78
};
static_assert(__builtin_offsetof(UnkXParasiteGoToPointAction_l6e2598, path) == 0x78, "layout");

// The actor's position.
static inline base::math::Vector3 Position(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline base::math::Vector3 operator*(f32 s, const base::math::Vector3& v) {
    return base::math::Vector3(s * v.x, s * v.y, s * v.z);
}

static inline base::math::Vector3& operator*=(base::math::Vector3& v, f32 s) {
    v.x *= s;
    v.y *= s;
    v.z *= s;
    return v;
}

// Appends a copy of a point, growing the path by its step (CRntVector::PushBackCopy, inlined here).
inline void PushPoint_l6e2598(base::global::CRntVector<base::math::Vector3>& path, const base::math::Vector3& point) {
    u32 count = path.count;
    u32 capacity = path.capacity;
    if (capacity <= count && path.step != 0)
        capacity = path.GrownCapacity(count);
    if ((s32)count >= (s32)capacity)
        for (;;) {
        }
    path.Reserve(capacity);
    new (&path.data[path.count]) base::math::Vector3(point);
    ++path.count;
}

struct UnkGoToPoint_l6e2b9c;
bool fn_71006e2b9c(UnkGoToPoint_l6e2b9c* self);

void fn_71006e2598(UnkXParasiteGoToPointAction_l6e2598* self) {
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    ReflectedObject* object = static_cast<ReflectedObject*>(self->actor->field_0x240);
    if (!object || !fn_710009d50c(object->refl_GetDynamicClass(), fn_71006e5f28()))
        return;
    ReflectedObject* cc = static_cast<UnkXParasiteAI_l6e2598*>(object)->charclass;
    if (!cc)
        return;
    UnkXParasiteCharClass_l6e2598* charclass =
        fn_710009d50c(cc->refl_GetDynamicClass(), fn_71006e48f4()) ? static_cast<UnkXParasiteCharClass_l6e2598*>(cc) : nullptr;
    if (!charclass)
        return;
    const UnkXParasiteCharClass_l6e2598* tunables = static_cast<UnkXParasiteCharClass_l6e2598*>(cc);
    if (!fn_71006e2b9c(reinterpret_cast<UnkGoToPoint_l6e2b9c*>(self)))
        return;

    self->target.z = 0.0f;
    self->field_0x5c = self->field_0x5c < 0.0f ? charclass->vf_0xb0(self->actor) : self->field_0x5c;
    self->field_0x60 = self->field_0x60 < 0.0f ? tunables->field_0x514 : self->field_0x60;
    self->field_0x64 = self->field_0x64 < 0.0f ? tunables->field_0x518 : self->field_0x64;
    self->field_0x68 = self->field_0x68 < 0.0f ? tunables->field_0x520 : self->field_0x68;
    self->field_0x6c = self->field_0x6c < 0.0f ? tunables->field_0x51c : self->field_0x6c;
    self->field_0x70 = tunables->field_0x524;
    self->field_0x74 = self->field_0x74 < 0.0f ? tunables->field_0x528 : self->field_0x74;

    self->direction = self->target - Position(self->actor);
    self->path.Clear();
    if (!self->zigzag)
        return;

    f32 distance = Length(self->direction);
    f32 spacing = distance > 3000.0f ? 1000.0f : 400.0f;
    f32 offset = distance > 3000.0f ? 80.0f : 30.0f;
    self->direction = InvLengthEps(self->direction) * self->direction;

    const f32 along_x = self->direction.x;
    const f32 along_y = self->direction.y;
    s32 steps = (s32)(distance / spacing);
    f32 random = (rand() & 0x7fff) * (1.0 / 32767.0);
    if (steps > 1) {
        // The side of the line the first point goes to is random; each next one goes to the other.
        base::math::Vector3 side;
        side.z = random < 0.5f ? -0.0f : 0.0f;
        side.y = random < 0.5f ? along_x : -along_x;
        side.x = random < 0.5f ? -along_y : along_y;
        for (s32 i = 1; i < steps; ++i) {
            base::math::Vector3 along = Position(self->actor) + self->direction * spacing * (f32)i;
            PushPoint_l6e2598(self->path, side * offset + along);
            side *= -1.0f;
        }
    }
    PushPoint_l6e2598(self->path, self->target);

    if (self->path.count != 0) {
        base::math::Vector3* points = self->path.data;
        self->target = points[0];
        // The later points move down; the array is read again after each copy.
        for (u64 i = 0; i < self->path.count - 1; ++i) {
            points[i] = points[i + 1];
            points = self->path.data;
        }
        self->path.count = self->path.count - 1;
        self->direction = self->target - Position(self->actor);
    }
}
