// Unit 818: fn_7100573734 tells whether the owner actor faces along the component's 2D direction far
// enough, unless its timer runs or its vision-cone track says otherwise.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU376.h"
#include "game/UnkTU39.h"
#include "reflected/CCharClassEmmyVisionConeOffTrack.h"
#include "reflected/CCharClassEmmyVisionConeOnTrack.h"
#include "types.h"

struct UnkAim_b0258y;

// A navigation path: the cells it starts and ends in (0xffff for none).
struct UnkFacingPath_l573734 {
    u8 pad_0x0[2];
    u16 from;  // 0x2
    u8 pad_0x4[0x1e - 0x4];
    u16 to;  // 0x1e
    u8 pad_0x20[0x100 - 0x20];

    UnkFacingPath_l573734() { fn_71002b57bc(Object()); }
    ~UnkFacingPath_l573734() { fn_71002b6094(Object()); }
    UnkFacingPath_l573734& operator=(const UnkFacingPath_l573734& other) {
        fn_71002b5c90(Object(), other.Object());
        return *this;
    }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
    const UnkObject_0x100* Object() const { return reinterpret_cast<const UnkObject_0x100*>(this); }
};
static_assert(sizeof(UnkFacingPath_l573734) == 0x100, "layout");

struct UnkFacingMovement_l573734 {
    u8 pad_0x0[0x1870];
    UnkFacingPath_l573734 path;  // 0x1870
    bool has_path;               // 0x1970
};
static_assert(__builtin_offsetof(UnkFacingMovement_l573734, has_path) == 0x1970, "layout");

struct UnkFacingOwner_l573734 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x2a4f8 - 0x38];
    u8 timer[8];  // 0x2a4f8
};
static_assert(__builtin_offsetof(UnkFacingOwner_l573734, timer) == 0x2a4f8, "layout");

struct UnkFacing_l573734 {
    u8 pad_0x0[0x20];
    UnkFacingOwner_l573734* owner;  // 0x20
    u8 pad_0x28[0x50 - 0x28];
    base::math::CVector2D direction;  // 0x50
};

static inline UnkNavMeshManager* NavMeshManager_l573734() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline bool Walkable(UnkNavMesh* mesh, u16 cell) {
    return cell != 0xffff && fn_71002b005c(fn_710027a33c(mesh, cell));
}

// Whether the actor's movement follows a path from a cell that is not walkable into one that is.
static inline bool EntersWalkable(UnkFacing_l573734* self) {
    UnkNavMesh* mesh = NavMeshManager_l573734()->navmesh;
    UnkActor* actor = self->owner->actor;
    if (!mesh || !actor)
        return false;
    UnkFacingMovement_l573734* movement = static_cast<UnkFacingMovement_l573734*>(actor->field_0x218);
    if (!movement || fn_71010cc3a4(movement) != 4)
        return false;
    UnkFacingPath_l573734 path;
    if (movement->has_path)
        path = movement->path;
    return !Walkable(mesh, path.from) & Walkable(mesh, path.to);
}

bool fn_7100573734(UnkAim_b0258y* aim, bool on_path) {
    UnkFacing_l573734* self = reinterpret_cast<UnkFacing_l573734*>(aim);
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->actor->field_0x220);
    if (fn_710002fb70(self->owner->timer))
        return false;
    if (animation) {
        if (fn_710117b348(animation, CCharClassEmmyVisionConeOnTrack::refl_GetClass()))
            return true;
        if (fn_710117b348(animation, CCharClassEmmyVisionConeOffTrack::refl_GetClass()))
            return false;
    }
    base::math::CVector2D flat;
    {
        const base::math::Matrix44& transform =
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->actor->field_0x38));
        f32 x = transform.m[2];
        f32 y = transform.m[6];
        f32 z = transform.m[10];
        base::math::CVector3D forward = {x, y, z};
        fn_710007b430(&flat, &forward);
    }
    f32 dot = self->direction.x * flat.x + self->direction.y * flat.y;
    if (!on_path || EntersWalkable(self))
        return dot > 0.6f;
    return dot > -0.05f;
}
