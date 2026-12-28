// Unit 958: finds a mark that an actor can go to: a free, usable one (on the actor's side of its target, if
// asked) whose point around the player is neither taken nor blocked and lies in the actor's area of interest,
// when it has one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkMark_b256 {
    u32 field_0x8, field_0xc, field_0x10;
    f32 x, y, z;
    WeakHandle* handle;  // 0x20
    u8 flag;                // 0x28

    UnkMark_b256(const f32* v, bool f) : field_0x8(0), field_0xc(0), field_0x10(0), x(v[0]), y(v[1]), z(v[2]), handle(nullptr), flag(f) {}
    UnkMark_b256(const UnkMark_b256& o)
        : field_0x8(o.field_0x8), field_0xc(o.field_0xc), field_0x10(o.field_0x10), x(o.x), y(o.y), z(o.z), handle(nullptr) {
        AssignRef(&handle, o.handle);
        __builtin_memcpy(&flag, &o.flag, 1);
    }
    virtual ~UnkMark_b256() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

struct UnkMarkArray_b256 {
    UnkMark_b256* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
};

struct UnkNearSelf_l63ab04;
struct UnkNearEntity_l63ab04;

struct UnkAreaOfInterest_b67a2 {
    void** vtable;

    bool vf_0x50(const CVector2D* point) {
        return reinterpret_cast<bool (*)(UnkAreaOfInterest_b67a2*, const CVector2D*)>(vtable[0x50 / 8])(this, point);
    }
};

UnkAreaOfInterest_b67a2* fn_7101102f3c(void* ai);

bool fn_710063ab04(UnkNearSelf_l63ab04* self, base::math::Vector3 pos, UnkNearEntity_l63ab04* ignore);
bool fn_710063afd4(UnkNoArg, base::math::Vector3 pos);

struct UnkMarkRegistry_l63bc1c {
    u8 pad_0x0[8];
    UnkMarkArray_b256 marks;  // 0x8
};

static inline CVector3D PositionOf(const UnkActor* actor) {
    f32 x = actor->field_0x44;
    f32 y = actor->field_0x54;
    f32 z = actor->field_0x64;
    return CVector3D{x, y, z};
}

inline CVector3D PositionOf(const UnkMark_b256* mark) {
    return CVector3D{mark->x, mark->y, mark->z};
}

inline CVector3D PointAroundPlayer(const UnkActor* player, const UnkMark_b256* mark) {
    return PositionOf(player) + PositionOf(mark);
}

inline Vector3 ToVector3(const CVector3D& v) {
    return Vector3(v.x, v.y, v.z);
}

// Whether the area holds a position, seen in its plane.
inline bool Contains(UnkAreaOfInterest_b67a2* area, const CVector3D& position) {
    CVector2D point;
    fn_710007b430(&point, &position);
    return area->vf_0x50(&point);
}

static inline f32 Sign(f32 value) {
    return static_cast<f32>((value > 0.0f) - (value < 0.0f));
}

static inline bool IsNear(f32 wanted, f32 value) {
    return wanted - 1e-6f <= value && wanted + 1e-6f >= value;
}

UnkMark_b256* fn_710063bc1c(UnkMarkRegistry_l63bc1c* self, UnkActor* actor, bool same_side) {
    const UnkActor* player = reinterpret_cast<const UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    if (!actor || !player)
        return nullptr;
    UnkAreaOfInterest_b67a2* area = actor->field_0x240 ? fn_7101102f3c(actor->field_0x240) : nullptr;
    if (area && !Contains(area, PositionOf(player)))
        return nullptr;

    for (UnkMark_b256* mark = self->marks.data; mark != self->marks.data + self->marks.count; ++mark) {
        bool side = true;
        if (same_side) {
            f32 wanted = Sign(actor->field_0x44 - fn_7100d7c990(actor)->field_0x44);
            side = IsNear(Sign(mark->x), wanted);
        }
        if (!mark->flag || (mark->handle && mark->handle->target) || !side)
            continue;
        if (fn_710063ab04(reinterpret_cast<UnkNearSelf_l63ab04*>(self), ToVector3(PointAroundPlayer(player, mark)),
                          reinterpret_cast<UnkNearEntity_l63ab04*>(actor)))
            continue;
        if (fn_710063afd4(UnkNoArg(), ToVector3(PointAroundPlayer(player, mark))))
            continue;
        if (!area || Contains(area, PointAroundPlayer(player, mark)))
            return mark;
    }
    return nullptr;
}
