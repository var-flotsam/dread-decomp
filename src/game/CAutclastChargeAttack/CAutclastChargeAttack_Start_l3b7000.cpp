// CAutclastChargeAttack unit: starts the charge. Picks its reach and facing from its direction, shortens the reach
// to where the navigation mesh stops it, and plays the charge effect sized by the reach.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCharClassAutclastAIComponent.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkModelManager.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU285.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkSelf_3b74a8;
void fn_71003b74a8(UnkSelf_3b74a8* self, UnkWeakTarget* other);

// The charge effects: one row per side, four sizes by reach.
extern const u64 g_unk_71726bce70[2][4] __attribute__((visibility("hidden")));

// The tuning values the charge reads (CTunableCharClassAutclastAIComponent).
struct UnkAutclastTunable_l3b7000 {
    u8 pad_0x0[0x2c];
    u32 field_0x2c;
    f32 reach_forward;   // 0x30
    f32 reach_sideways;  // 0x34
    f32 reach_down;      // 0x38
    f32 min_reach;       // 0x3c
    u8 pad_0x40[0x8];
    u32 field_0x48;

    const f32& Reach(const base::math::CVector2D& direction) const {
        if (fabsf(direction.x) > 0.9f)
            return reach_sideways;
        if (direction.y < -0.9f)
            return reach_down;
        return reach_forward;
    }
};

struct UnkChargeActor_l3b7000 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;  // 0x38
};

struct UnkChargeAttack_l3b7000 {
    u32 field_0x0;
    f32 reach;  // 0x4
    u32 field_0x8;
    base::math::CVector2D origin;     // 0xc
    base::math::CVector2D direction;  // 0x14
    f32 angle;                        // 0x1c
    WeakHandle* owner;                // 0x20
};

struct UnkSweepPoint_l3b7000 {
    f32 x;
    f32 y;
    UnkSweepPoint_l3b7000(f32 x_, f32 y_) : x(x_), y(y_) {}
};

struct UnkSweep_l3b7000 {
    UnkSweepPoint_l3b7000 start;
    UnkSweepPoint_l3b7000 end;
    UnkSweepPoint_l3b7000 delta;
    UnkSweep_l3b7000(const UnkSweepPoint_l3b7000& s, const UnkSweepPoint_l3b7000& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

// fn_7100ebfa7c's result: no cell (0xffff), no side (0xff), points cleared.
struct UnkSweepResult_l3b7000 {
    u16 cell;
    u8 side;
    UnkSweepPoint_l3b7000 points[5];
    f32 distance;
    UnkSweepResult_l3b7000()
        : cell(0xffff), side(0xff),
          points{{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}}, distance(0.0f) {}
};

static inline UnkNavMeshManager* NavMeshManager_l3b7000() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline UnkModelManager* ModelManager_l3b7000() {
    UnkModelManager* manager = g_unk_71726b0cd8;
    if (!manager) {
        manager = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(manager);
        g_unk_71726b0cd8 = manager;
    }
    return manager;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71003b7000(UnkChargeAttack_l3b7000* self, const base::math::CVector2D* direction,
                   const base::math::CVector2D* origin, bool left, UnkWeakTarget* owner) {
    self->origin.x = origin->x;
    self->origin.y = origin->y;
    self->direction.x = direction->x;
    self->direction.y = direction->y;
    fn_71003b74a8(reinterpret_cast<UnkSelf_3b74a8*>(self), owner);

    const UnkAutclastTunable_l3b7000& tunable =
        reinterpret_cast<const UnkAutclastTunable_l3b7000&>(g_tunable_char_class_autclast_ai_component);
    self->field_0x0 = tunable.field_0x48;
    self->field_0x8 = tunable.field_0x2c;
    const f32 min_reach = tunable.min_reach;
    const f32 reach = tunable.Reach(*direction);
    self->reach = reach;

    self->angle = 0.0f;
    if (direction->x < -0.5f)
        self->angle = 3.14159274f;
    else if (direction->y > 0.5f)
        self->angle = 1.57079637f;
    else if (direction->y < -0.5f)
        self->angle = 4.71238899f;

    const f32 reach_x = reach * direction->x;
    const f32 reach_y = reach * direction->y;
    UnkSweepPoint_l3b7000 start(origin->x, origin->y);
    UnkSweepPoint_l3b7000 end(reach_x + start.x, reach_y + start.y);
    UnkSweep_l3b7000 sweep(start, end);
    UnkSweepResult_l3b7000 result;
    if (fn_7100ebfa7c(NavMeshManager_l3b7000(), reinterpret_cast<const UnkSweep2D*>(&sweep),
                      reinterpret_cast<Result*>(&result), 50.0f, 0, -1.0f)) {
        base::math::CVector2D hit;
        fn_710007b430(&hit, reinterpret_cast<const base::math::CVector3D*>(&result.points[0]));
        const f32 dx = hit.x - origin->x;
        const f32 dy = hit.y - origin->y;
        const f32 distance = sqrtf(dx * dx + dy * dy);
        self->reach = distance > min_reach ? distance : min_reach;
    }

    UnkWeakTarget* target = self->owner ? self->owner->target : nullptr;
    const base::math::Matrix44& m = fn_710002614c(&reinterpret_cast<UnkChargeActor_l3b7000*>(target)->xform);
    const f32 forward_x = m.m[2] * 20.0f;
    const f32 forward_y = m.m[6] * 20.0f;
    const f32 forward_z = m.m[10] * 20.0f;
    const base::math::CVector3D forward = {forward_x, forward_y, forward_z};
    base::math::CVector2D forward_2d;
    fn_710007b430(&forward_2d, &forward);

    const f32 size = self->reach;
    const u64* huge = left ? &g_unk_71726bce70[0][3] : &g_unk_71726bce70[1][3];
    const u64* large = left ? &g_unk_71726bce70[0][2] : &g_unk_71726bce70[1][2];
    const u64* medium = left ? &g_unk_71726bce70[0][1] : &g_unk_71726bce70[1][1];
    const u64* small = left ? &g_unk_71726bce70[0][0] : &g_unk_71726bce70[1][0];
    const u64* path = size < 450.0f ? large : huge;
    path = size < 350.0f ? medium : path;
    path = size < 250.0f ? small : path;
    const base::math::CVector2D at = *origin;

    UnkModelManager* manager = ModelManager_l3b7000();
    const base::math::Vector3 position(at.x, at.y, 0.0f);
    const base::math::Vector3 rotation(0.0f, 0.0f, self->angle + -1.57079637f);
    const base::math::Vector3 scale(1.0f, 1.0f, 1.0f);
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, false, true);
    if (fx) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, &rotation);
        fx->vtable->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, true);
        fx->vtable->set_speed(fx, -1.0f);
        fn_71011a9bb4(manager, fx);
    }
    fn_71002093c8(&fx->field_0x28, false);
}
