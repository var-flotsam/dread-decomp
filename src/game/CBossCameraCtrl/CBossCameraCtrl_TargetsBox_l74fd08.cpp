// CBossCameraCtrl's unit (1164): the box the boss camera frames: the player's box widened by what is free on its
// sides, grown by the box of every target, which each target's boss AI may then change. Empty without a player
// or targets. Also what finds the free space on both sides.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkBossCameraCtrl_ovb0008;

struct UnkBox3_l74f2f0 {
    base::math::CVector3D min;
    base::math::CVector3D max;
};

void fn_710074fa64(void* self, const CVector3D* pos, const f32* width, f32* out_left, f32* out_right);

// A box as the boss AI gives it.
struct UnkBounds_l74fd08 {
    Vector3 min = Vector3(0.0f, 0.0f, 0.0f);
    Vector3 max = Vector3(0.0f, 0.0f, 0.0f);
};

struct UnkBossAI_l74fd08 {
    void** vtable;

    void GetBounds(UnkBounds_l74fd08* out) {
        reinterpret_cast<void (*)(UnkBossAI_l74fd08*, UnkBounds_l74fd08*)>(vtable[0x268 / 8])(this, out);
    }
    void AdjustBox(UnkBox3_l74f2f0* box) {
        reinterpret_cast<void (*)(UnkBossAI_l74fd08*, UnkBox3_l74f2f0*)>(vtable[0x7d0 / 8])(this, box);
    }
    // The lowest and highest point the camera is to show; false when the AI sets none.
    bool GetLowest(f32* out) {
        return reinterpret_cast<bool (*)(UnkBossAI_l74fd08*, f32*)>(vtable[0x7e0 / 8])(this, out);
    }
    bool GetHighest(f32* out) {
        return reinterpret_cast<bool (*)(UnkBossAI_l74fd08*, f32*)>(vtable[0x7e8 / 8])(this, out);
    }
};

// An actor (the player or a target) as this function reads it.
struct UnkActor_l74fd08 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x188];
    ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x48];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x140];
    Vector3 size;    // 0x388
    f32 y_offset;  // 0x394, of the box's centre

    Vector3 Position() const { return Vector3(x, y, z); }
};
static_assert(__builtin_offsetof(UnkActor_l74fd08, y_offset) == 0x394, "UnkActor_l74fd08 layout");

struct UnkTargetHandle_l74fd08 {
    u8 pad_0x0[0x10];
    UnkActor_l74fd08* target;  // 0x10
};

struct UnkBossCameraView_l74fd08 {
    u8 pad_0x0[0x2a0];
    UnkTargetHandle_l74fd08** targets;  // 0x2a0
    u32 target_count;                   // 0x2a8
};

static inline bool IsA(ReflectedObject* object, const CClass* (*get_class)()) {
    return fn_710009d50c(object->refl_GetDynamicClass(), get_class());
}

static inline UnkBossAI_l74fd08* BossAI(const UnkActor_l74fd08* actor) {
    ReflectedObject* ai = actor->ai;
    return reinterpret_cast<UnkBossAI_l74fd08*>(ai && IsA(ai, fn_71003ab524) ? ai : nullptr);
}

// The player's position, a ball's raised to where the player would stand.
static inline Vector3 PlayerPosition() {
    Vector3 position(0.0f, 0.0f, 0.0f);
    if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310)) {
        if (ReflectedObject* movement = reinterpret_cast<UnkActor_l74fd08*>(player)->movement) {
            bool ball = IsA(movement, fn_710093b204);
            position = *reinterpret_cast<const Vector3*>(fn_7100d7c9f4(player));
            if (ball)
                position.y += 84.65595f;
        } else {
            position = *reinterpret_cast<const Vector3*>(fn_7100d7c9f4(player));
        }
    }
    return position;
}

static inline Vector3 PlayerSize() {
    Vector3 size(0.0f, 0.0f, 0.0f);
    if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310)) {
        const UnkActor_l74fd08* actor = reinterpret_cast<const UnkActor_l74fd08*>(player);
        size = actor->size;
        size.y += actor->y_offset;
    }
    return size;
}

static inline CVector3D Min(const CVector3D& a, const CVector3D& b) {
    return {a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y, a.z < b.z ? a.z : b.z};
}

static inline CVector3D Max(const CVector3D& a, const CVector3D& b) {
    return {a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y, a.z > b.z ? a.z : b.z};
}

static inline void Extend(UnkBox3_l74f2f0* box, const CVector3D& point) {
    box->min = Min(box->min, point);
    box->max = Max(box->max, point);
}

UnkBox3_l74f2f0 fn_710074fd08(UnkBossCameraCtrl_ovb0008* ctrl) {
    const UnkBossCameraView_l74fd08* self = reinterpret_cast<const UnkBossCameraView_l74fd08*>(ctrl);
    if (fn_7100dec788(g_unk_7101d47310) && self->target_count) {
        UnkBox3_l74f2f0 box;
        Vector3 position = PlayerPosition();
        Vector3 size = PlayerSize();
        f32 left;
        f32 right;
        fn_710074fa64(ctrl, reinterpret_cast<const CVector3D*>(&position), &size.x, &left, &right);
        CVector3D max = {position.x + size.x * 0.5f + right, position.y + size.y * 0.5f + 250.0f, position.z};
        CVector3D min = {position.x - size.x * 0.5f - left, position.y - size.y * 0.5f - 200.0f, position.z};
        box.min = min;
        box.max = max;

        for (UnkTargetHandle_l74fd08 *const *it = self->targets, *const *end = it + self->target_count; it != end; ++it) {
            const UnkActor_l74fd08* actor = (*it)->target;
            Vector3 center = actor->Position();
            center.y += actor->y_offset;
            Vector3 extent = actor->size;
            UnkBossAI_l74fd08* boss = BossAI(actor);
            if (boss) {
                UnkBounds_l74fd08 bounds;
                boss->GetBounds(&bounds);
                extent = bounds.max - bounds.min;
                center = (bounds.max + bounds.min) * 0.5f;
            }
            CVector2D high = {center.x + extent.x * 0.5f, center.y + extent.y * 0.5f};
            CVector2D low = {center.x - extent.x * 0.5f, center.y - extent.y * 0.5f};
            if (boss) {
                f32 lowest = 0.0f;
                if (boss->GetLowest(&lowest) && low.y > lowest)
                    low.y = lowest;
                f32 highest = 0.0f;
                if (boss->GetHighest(&highest) && high.y < highest)
                    high.y = highest;
            }
            Extend(&box, CVector3D{high.x, high.y, position.z});
            Extend(&box, CVector3D{low.x, low.y, position.z});
        }

        for (UnkTargetHandle_l74fd08 *const *it = self->targets, *const *end = it + self->target_count; it != end; ++it) {
            if (UnkBossAI_l74fd08* boss = BossAI((*it)->target))
                boss->AdjustBox(&box);
        }
        return box;
    }
    return UnkBox3_l74f2f0{};
}

// The sub-area manager (g_unk_7101d47360) as this function reads it.
struct UnkSubArea_l74fa64 {
    u8 pad_0x0[0x930];
    UnkTree* tree;
};
static_assert(__builtin_offsetof(UnkSubArea_l74fa64, tree) == 0x930, "UnkSubArea_l74fa64 layout");

static inline UnkManager* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

// Casts a segment to each side of a camera of the given width and gives, per side, the distance from that edge to
// the collision hit (250 without one).
void fn_710074fa64(void* self, const CVector3D* pos, const f32* width, f32* out_left, f32* out_right) {
    *out_left = 250.0f;
    *out_right = 250.0f;
    const base::math::Vector3& center = reinterpret_cast<const base::math::Vector3&>(*pos);
    UnkTree* tree = reinterpret_cast<UnkSubArea_l74fa64*>(SubAreaManager())->tree;

    UnkHit_ld5b268 left;
    {
        const base::math::Vector3 dir(-1.0f, 0.0f, 0.0f);
        const base::math::Vector3 from = center + dir * *width * 0.5f;
        const base::math::Vector3 to = center + dir * (*width * 0.5f + *out_left);
        if (fn_7100d5b268(tree, 4, reinterpret_cast<const CVector3D*>(&from), reinterpret_cast<const CVector3D*>(&to), &left, true, true))
            *out_left = __builtin_fabsf(pos->x + *width * -0.5f - left.point.x);
    }

    UnkHit_ld5b268 right;
    {
        const base::math::Vector3 dir(1.0f, 0.0f, 0.0f);
        const base::math::Vector3 from = center + dir * *width * 0.5f;
        const base::math::Vector3 to = center + dir * (*width * 0.5f + *out_right);
        if (fn_7100d5b268(tree, 4, reinterpret_cast<const CVector3D*>(&from), reinterpret_cast<const CVector3D*>(&to), &right, true, true))
            *out_right = __builtin_fabsf(pos->x + *width * 0.5f - right.point.x);
    }
}
