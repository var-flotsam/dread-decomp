// CCameraBoundaryCtrl unit: the controller's update. While the byte at 0x265 is set it only follows the sub-area
// manager to a new area; otherwise it places the camera from its two points and keeps the placement inside the area.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/CCameraBoundaryCtrl.h"
#include "game/CCameraComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2656.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkCamTarget2_ovb5;
struct UnkDropCameraCtrl_ovb0109;
struct UnkPairTable_A6_b72;
struct UnkSubAreaManagerView_l7643c0;

bool fn_7100eeb244(UnkSubAreaManagerView_l7643c0* self);
bool CSubAreaManager_GetPositiveValuesByKeyPair(UnkPairTable_A6_b72* self, const u64* key0, const u64* key1,
                                                f32* second, f32* first);

struct UnkArea_l7643c0 {
    u8 pad_0x0[0x20];
    CStrId name;  // 0x20
};

static inline UnkArea_l7643c0* AreaOf(const CCameraComponent* object) {
    return object->camera_collision ? reinterpret_cast<UnkArea_l7643c0*>(object->camera_collision->target) : nullptr;
}

struct UnkCameraOwner_l7643c0 {
    u8 pad_0x0[0x10];
    CCameraComponent* object;  // 0x10
};

struct UnkPlacement_l7643c0 {
    Vector3 pos;
    Vector3 dir;
};

struct UnkPush_l7643c0 {
    f32 x;
    f32 y;
    UnkPush_l7643c0& operator=(const UnkPush_l7643c0& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

struct UnkAreaManager_l7643c0 {
    u8 pad_0x0[0x110];
    s32 state;  // 0x110
};

struct UnkCtrl_l7643c0 {
    void** vtable;
    u8 pad_0x8[0x30];
    UnkPlacement_l7643c0 saved;  // 0x38
    u8 pad_0x50[0x18];
    UnkPlacement_l7643c0 current;  // 0x68
    u8 pad_0x80[0x30];
    UnkCameraOwner_l7643c0* owner;  // 0xb0
    u8 pad_0xb8[0x238 - 0xb8];
    Vector3 field_0x238;
    u8 pad_0x244[0x21];
    bool field_0x265;
    u8 pad_0x266[2];
    f32 field_0x268;
    f32 field_0x26c;
    Vector3 last_pos;  // 0x270
    UnkPush_l7643c0 field_0x27c;
    UnkPush_l7643c0 last_push;  // 0x284
    bool field_0x28c;
    bool outside;  // 0x28d
    bool pending;  // 0x28e
    bool field_0x28f;
    bool field_0x290;
    bool field_0x291;
    u8 pad_0x292[6];
    UnkArea_l7643c0* area;  // 0x298

    template <typename R, typename... Args>
    R Call(u32 offset, Args... args) {
        return reinterpret_cast<R (*)(UnkCtrl_l7643c0*, Args...)>(vtable[offset / 8])(this, args...);
    }

    CCameraComponent* Object() const { return owner ? owner->object : nullptr; }

    UnkArea_l7643c0* Area() const {
        CCameraComponent* object = Object();
        return object ? AreaOf(object) : nullptr;
    }

    // Whether a point is outside the area, and past which of its four limits.
    bool IsOutside(const Vector3& point, bool* limits) { return Call<bool>(0x1b0, &point, limits); }

    // Whether the placement may stay where it was a while longer: not while a change is due (0x28f asks for one) or
    // an effect plays.
    bool CanHold() const {
        return !field_0x28f && !pending && !fn_7101053a98(&g_unk_7101d47310->field_0x1040) &&
               !fn_7101053a7c(&g_unk_7101d47310->field_0x1040);
    }

    void Hold() {
        pending = true;
        current.pos.x = saved.pos.x;
        current.pos.y = saved.pos.y;
    }
};
static_assert(__builtin_offsetof(UnkCtrl_l7643c0, owner) == 0xb0, "layout");
static_assert(__builtin_offsetof(UnkCtrl_l7643c0, field_0x265) == 0x265, "layout");
static_assert(__builtin_offsetof(UnkCtrl_l7643c0, last_pos) == 0x270, "layout");
static_assert(__builtin_offsetof(UnkCtrl_l7643c0, area) == 0x298, "layout");

static inline UnkManager* SubAreaManager() {
    if (!g_unk_7101d47360) {
        void* manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return g_unk_7101d47360;
}

// The name of the area the camera is in, or the empty one.
inline const CStrId& AreaName_l7643c0(const UnkCtrl_l7643c0* self) {
    UnkArea_l7643c0* area = self->Area();
    return area ? area->name : CStrId::Empty();
}

// fn_7100764a50 as this caller has it: it does not read its third argument, and nothing is loaded for it here.
typedef void (*UnkConfineFn_l7643c0)(UnkCtrl_l7643c0* self, Vector3* from, UnkNoArg, bool reset);

void fn_71007643c0(UnkDropCameraCtrl_ovb0109* ctrl, bool reset) {
    UnkCtrl_l7643c0* self = reinterpret_cast<UnkCtrl_l7643c0*>(ctrl);
    UnkCamTarget2_ovb5* target = reinterpret_cast<UnkCamTarget2_ovb5*>(ctrl);

    if (self->field_0x265) {
        bool limits[4];
        CStrId name(AreaName_l7643c0(self));
        self->outside = self->IsOutside(self->field_0x238, limits);
        const bool ready = fn_7100eeb244(reinterpret_cast<UnkSubAreaManagerView_l7643c0*>(SubAreaManager()));
        if (self->owner && self->owner->object) {
            if (self->area != AreaOf(self->owner->object) &&
                reinterpret_cast<UnkAreaManager_l7643c0*>(SubAreaManager())->state != 2) {
                if (self->area && self->field_0x28c == ready)
                    self->outside = true;
                self->area = AreaOf(self->owner->object);
            }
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
                fn_71010e6278(self->Object(), target, 10.0f, -1.0f, 0.01f);
            } else {
                CStrId next(self->Area() ? self->Area()->name : CStrId::Empty());
                f32 time = 8.0f;
                f32 blend = 0.3f;
                CSubAreaManager_GetPositiveValuesByKeyPair(reinterpret_cast<UnkPairTable_A6_b72*>(SubAreaManager()),
                                                           reinterpret_cast<const u64*>(&name),
                                                           reinterpret_cast<const u64*>(&next), &time, &blend);
                fn_71010e6278(self->Object(), target, 0.0f, -1.0f, 0.01f);
                fn_71010e6278(self->Object(), target, time, 4.0f, blend);
            }
        }
        return;
    }

    Vector3 from =
        Vector3(self->Call<f32>(0x150), self->Call<f32>(0x158), self->Call<f32>(0x160)) + self->field_0x238;
    const Vector3 to =
        Vector3(self->Call<f32>(0x168), self->Call<f32>(0x170), self->Call<f32>(0x178)) + self->field_0x238;
    const Vector3 offset = from - to;
    const f32 scale = InvLengthEps(offset);
    self->current.pos = to;
    self->current.dir = offset * scale;
    self->current.pos.x += self->field_0x268;
    self->current.pos.y += self->field_0x26c;
    if (reset) {
        if (self->owner->object->bWantsEnabled)
            self->saved = self->current;
        bool limits[4];
        self->IsOutside(self->field_0x238, limits);
    }
    if (self->Call<bool>(0x1a8))
        reinterpret_cast<UnkConfineFn_l7643c0>(fn_7100764a50)(self, &from, UnkNoArg(), false);
    if (reset)
        self->saved = self->current;

    // Keeps the last position along an axis where it hardly moved but the push did.
    const f32 movedX = fabsf(self->last_pos.x - self->current.pos.x);
    const f32 movedY = fabsf(self->last_pos.y - self->current.pos.y);
    const f32 pushX = fabsf(self->field_0x27c.x - self->last_push.x);
    const f32 pushY = fabsf(self->field_0x27c.y - self->last_push.y);
    if (movedX <= 2.0f && pushX > 2.0f) {
        self->current.pos.x = self->last_pos.x;
        self->field_0x290 = true;
    } else {
        self->field_0x290 = false;
    }
    if (movedY <= 4.0f && pushY > 2.0f) {
        self->field_0x291 = true;
        self->current.pos.y = self->last_pos.y;
    } else {
        self->field_0x291 = false;
    }
    self->last_pos = self->current.pos;
    self->field_0x27c = self->last_push;
}
