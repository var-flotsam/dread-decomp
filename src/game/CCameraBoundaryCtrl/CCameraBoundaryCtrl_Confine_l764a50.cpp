// CCameraBoundaryCtrl unit: keeps the camera's placement inside its area: follows the sub-area manager to a new
// area, then pushes the box the camera sees at the target's depth out of the area's walls and moves the placement
// with it. Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/tunable/CTunable.h"
#include "game/CCameraBoundaryCtrl.h"
#include "game/UnkCamVec3_b0101.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU311.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkCamComp8_ovb5;
struct UnkCamTarget2_ovb5;
struct UnkCameraBoundary_l7659f8;
struct UnkPairTable_A6_b72;
struct UnkSubAreaManagerView_l7643c0;
namespace base::math {
struct CVector3D;
}  // namespace base::math

void fn_71010e6278(UnkCamComp8_ovb5* self, UnkCamTarget2_ovb5* target, f32 a, f32 b, f32 time);
bool fn_7100eeb244(UnkSubAreaManagerView_l7643c0* self);
bool CSubAreaManager_GetPositiveValuesByKeyPair(UnkPairTable_A6_b72* self, const u64* key0, const u64* key1,
                                                f32* second, f32* first);
// How far the box must move to clear the area's walls, along the given axes.
void fn_71007659f8(UnkCameraBoundary_l7659f8* self, base::math::CVector3D* out, s32 axes);

struct UnkArea_l764a50 {
    u8 pad_0x0[0x20];
    CStrId name;  // 0x20
};

struct UnkCameraObject_l764a50 {
    u8 pad_0x0[0xc38];
    WeakHandle* area;  // 0xc38

    UnkArea_l764a50* Area() const { return area ? reinterpret_cast<UnkArea_l764a50*>(area->target) : nullptr; }
};

struct UnkCameraOwner_l764a50 {
    u8 pad_0x0[0x10];
    UnkCameraObject_l764a50* object;  // 0x10
};

// The controller as its base class has it, with the component it drives.
struct UnkComponent_l764a50 {
    u8 pad_0x0[0x20];
    bool enabled;  // 0x20
};

struct UnkComponentOwner_l764a50 {
    u8 pad_0x0[0x10];
    UnkComponent_l764a50* component;  // 0x10
};

struct UnkCtrlBase_l764a50 {
    u8 pad_0x0[0xb0];
    const UnkComponentOwner_l764a50* owner;  // 0xb0

    bool IsEnabled() const { return owner->component->enabled; }
};

struct UnkPlacement_l764a50 {
    Vector3 pos;
    Vector3 dir;
};

// A push along x and y.
struct UnkPush_l764a50 {
    f32 x;
    f32 y;

    Vector3 ToVector3() const { return Vector3(x, y, 0.0f); }
};

struct UnkAreaManager_l764a50 {
    u8 pad_0x0[0x110];
    s32 state;  // 0x110
};

struct UnkPlayerSize_l764a50 {
    u8 pad_0x0[0x38c];
    f32 height;  // 0x38c
};

inline void Shift_l764a50(Vector3& v, const Vector3& by) {
    v.x += by.x;
    v.y += by.y;
    v.z += by.z;
}

static inline f32 Clamp(f32 v, f32 low, f32 high) {
    return v <= low ? low : (v >= high ? high : v);
}

// `to` from a weight of one on, else the mix of the two.
inline Vector3 Mix_l764a50(const Vector3& from, const Vector3& to, f32 weight) {
    if (weight >= 1.0f)
        return to;
    return from * (1.0f - weight) + to * weight;
}

struct UnkCtrl_l764a50 {
    void** vtable;
    u8 pad_0x8[0x30];
    UnkPlacement_l764a50 saved;  // 0x38
    u8 pad_0x50[0x18];
    UnkPlacement_l764a50 current;  // 0x68
    u8 pad_0x80[0xc];
    f32 fov;  // 0x8c: in degrees, across
    u8 pad_0x90[0x20];
    UnkCameraOwner_l764a50* owner;  // 0xb0
    u8 pad_0xb8[0x1d8 - 0xb8];
    Vector3 corners[4];  // 0x1d8: top right, top left, bottom right, bottom left
    u8 pad_0x208[0x260 - 0x208];
    f32 push_weight;  // 0x260
    u8 pad_0x264[0x10];
    f32 min_y;  // 0x274
    u8 pad_0x278[0xc];
    UnkPush_l764a50 last_push;  // 0x284
    bool field_0x28c;
    bool outside;  // 0x28d
    bool pending;  // 0x28e
    bool field_0x28f;
    u8 pad_0x290[8];
    UnkArea_l764a50* area;  // 0x298

    template <typename R, typename... Args>
    R Call(u32 offset, Args... args) {
        return reinterpret_cast<R (*)(UnkCtrl_l764a50*, Args...)>(vtable[offset / 8])(this, args...);
    }

    UnkCameraObject_l764a50* Object() const { return owner ? owner->object : nullptr; }

    UnkArea_l764a50* Area() const {
        UnkCameraObject_l764a50* object = Object();
        return object ? object->Area() : nullptr;
    }

    // Whether a point is outside the area, and past which of its four limits (the first is the bottom).
    bool IsOutside(const Vector3& point, bool* limits) { return Call<bool>(0x1b0, &point, limits); }

    // Whether the placement may stay where it was a while longer: not while a change is due (0x28f asks for one) or an effect plays.
    bool CanHold() const {
        return !field_0x28f && !pending && !fn_7101053a98(&g_unk_7101d47310->field_0x1040) &&
               !fn_7101053a7c(&g_unk_7101d47310->field_0x1040);
    }

    void Hold() {
        pending = true;
        current.pos.x = saved.pos.x;
        current.pos.y = saved.pos.y;
    }

    void MoveCorners(Vector3 by) {
        Shift_l764a50(corners[0], by);
        Shift_l764a50(corners[1], by);
        Shift_l764a50(corners[2], by);
        Shift_l764a50(corners[3], by);
    }
};
static_assert(__builtin_offsetof(UnkCtrl_l764a50, corners) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkCtrl_l764a50, push_weight) == 0x260, "layout");
static_assert(__builtin_offsetof(UnkCtrl_l764a50, area) == 0x298, "layout");

static inline UnkManager* SubAreaManager() {
    if (!g_unk_7101d47360) {
        void* manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return g_unk_7101d47360;
}

// The name of the area the camera is in, or the empty one.
inline const CStrId& AreaName_l764a50(const UnkCtrl_l764a50* self) {
    UnkArea_l764a50* area = self->Area();
    return area ? area->name : CStrId::Empty();
}

static inline f32 ToRadians(f32 degrees) {
    return degrees * 3.141592653589793 / 180.0;
}

static inline f32 ToDegrees(f32 radians) {
    return radians * 180.0f / 3.141592653589793;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100764a50(UnkAnimatedCameraCtrl_b0101* ctrl, UnkCamVec3_b0101* from, UnkCamVec3_b0101* to, bool reset) {
    UnkCtrl_l764a50* self = reinterpret_cast<UnkCtrl_l764a50*>(ctrl);
    const UnkCtrlBase_l764a50* base = reinterpret_cast<const UnkCtrlBase_l764a50*>(ctrl);
    UnkCamTarget2_ovb5* target = reinterpret_cast<UnkCamTarget2_ovb5*>(ctrl);

    bool limits[4];
    CStrId name(AreaName_l764a50(self));
    const f32 x = self->Call<f32>(0x150);
    const f32 y = self->Call<f32>(0x158);
    const f32 z = self->Call<f32>(0x160);
    self->outside = self->IsOutside(Vector3(from->x - x, from->y - y, from->z - z), limits);
    const bool ready = fn_7100eeb244(reinterpret_cast<UnkSubAreaManagerView_l7643c0*>(SubAreaManager()));
    if (self->owner && self->owner->object) {
        if (self->area != self->owner->object->Area() &&
            reinterpret_cast<UnkAreaManager_l764a50*>(SubAreaManager())->state != 2)
            self->area = self->owner->object->Area();
    }
    self->field_0x28c = ready;
    if (self->field_0x28f) {
        self->pending = true;
        self->field_0x28f = false;
    }

    bool change = true;
    if (self->outside) {
        if (self->CanHold()) {
            self->Hold();
            return;
        }
    } else {
        change = self->pending;
    }
    if (change) {
        self->pending = false;
        if (self->Call<bool>(0x198)) {
            fn_71010e6278(reinterpret_cast<UnkCamComp8_ovb5*>(self->Object()), target, 10.0f, -1.0f, 0.01f);
        } else {
            CStrId next(AreaName_l764a50(self));
            f32 time = 8.0f;
            f32 blend = 0.3f;
            CSubAreaManager_GetPositiveValuesByKeyPair(reinterpret_cast<UnkPairTable_A6_b72*>(SubAreaManager()),
                                                       reinterpret_cast<const u64*>(&name),
                                                       reinterpret_cast<const u64*>(&next), &time, &blend);
            fn_71010e6278(reinterpret_cast<UnkCamComp8_ovb5*>(self->Object()), target, 0.0f, -1.0f, 0.01f);
            fn_71010e6278(reinterpret_cast<UnkCamComp8_ovb5*>(self->Object()), target, time, 4.0f, blend);
        }
    }

    if (!self->owner->object->Area())
        return;
    if (limits[0] && self->min_y < from->y) {
        from->y = self->min_y;
        self->current.pos.y = self->min_y;
    }
    if (!base->IsEnabled()) {
        self->current.dir = self->saved.dir;
        self->current.pos = self->saved.pos;
        return;
    }

    const Vector3 dir = self->current.dir;
    Vector3 pos = self->current.pos;
    Vector3 push(0.0f, 0.0f, 0.0f);

    // The half extents of what the camera sees at the target's depth, less a margin.
    const f32 halfFov = ToRadians(self->fov) * 0.5f;
    const f32 targetZ = from->z;
    const f32 depth = pos.z - targetZ;
    const f32 halfWidth = tanf(halfFov) * depth - 40.0f;
    const f32 aspect = fn_7100132fa0();
    const f32 halfHeight = tanf(ToRadians(fn_7100217ee0(ToDegrees(halfFov), aspect))) * depth - 24.0f;
    const Vector3 center(pos.x, pos.y, targetZ);
    const Vector3 right = Vector3(1.0f, 0.0f, 0.0f) * halfWidth;
    const Vector3 up = Vector3(0.0f, 1.0f, 0.0f) * halfHeight;
    self->corners[0] = center + right + up;
    self->corners[1] = center - right + up;
    self->corners[2] = center + right - up;
    self->corners[3] = center - right - up;
    fn_71007659f8(reinterpret_cast<UnkCameraBoundary_l7659f8*>(self),
                  reinterpret_cast<base::math::CVector3D*>(&push), 3);
    if (self->Call<bool>(0x1a0)) {
        // Fades from the new push to the last one, whose weight grows each time.
        push = Mix_l764a50(push, self->last_push.ToVector3(), self->push_weight);
        self->push_weight = Clamp(self->push_weight * 1.5f, 0.0f, 0.5f);
    } else {
        self->push_weight = 0.01f;
    }
    fn_710007b444(&self->last_push, reinterpret_cast<const UnkVec3*>(&push));
    Shift_l764a50(pos, push);
    self->MoveCorners(push);

    // Scrolls towards the player when a wall pushed the box up or down.
    const f32 maxScroll = self->Call<f32>(0x190);
    f32 scroll = self->Call<f32>(0x180);
    if (push.y != 0.0f) {
        const f32 playerY = reinterpret_cast<const Vector3*>(fn_7100d7c9f4(fn_7100dec788(g_unk_7101d47310)))->y;
        const f32 top = self->corners[0].y;
        if (push.y > 0.0f && playerY < (top + self->corners[2].y) * 0.5f) {
            const f32 bottom = self->corners[2].y;
            const f32 halfPlayer = reinterpret_cast<UnkPlayerSize_l764a50*>(fn_7100dec788(g_unk_7101d47310))->height * 0.5f;
            const f32 distance = Clamp(fabsf(playerY - 35.0f - halfPlayer - bottom), 0.00001f, maxScroll);
            scroll = Clamp(scroll, 0.00001f, distance);
            self->Call<void>(0x188, distance, scroll);
        } else if (push.y < 0.0f) {
            const f32 halfPlayer = reinterpret_cast<UnkPlayerSize_l764a50*>(fn_7100dec788(g_unk_7101d47310))->height * 0.5f;
            const f32 distance = Clamp(fabsf(playerY + 20.0f + halfPlayer - top), 0.00001f, maxScroll);
            scroll = Clamp(scroll, -distance, 0.00001f);
            self->Call<void>(0x188, distance, scroll);
        }
    } else {
        self->Call<void>(0x188, maxScroll, scroll);
    }
    pos.y += scroll;
    self->corners[0].y += scroll;
    self->corners[2].y += scroll;
    self->corners[1].y += scroll;
    self->corners[3].y += scroll;

    // Widens the box a little and clears the walls once more, up and down only.
    self->corners[0].x -= 1.0f;
    self->corners[0].y -= 1.0f;
    self->corners[1].x += 1.0f;
    self->corners[2].y += 1.0f;
    fn_71007659f8(reinterpret_cast<UnkCameraBoundary_l7659f8*>(self),
                  reinterpret_cast<base::math::CVector3D*>(&push), 1);
    push.x = 0.0f;
    self->last_push.y += push.y;
    Shift_l764a50(pos, push);
    self->MoveCorners(push);
    self->current.pos = pos;
    self->current.dir = dir;
}
