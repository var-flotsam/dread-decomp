// UnkTU1102 (CXParasiteAIComponent unit): places a waiting parasite just outside the camera's view, once its target is
// in view (or the player is in the spawn point's activation area): beside the edge the target is nearest to, or at the
// far side of the view. The place counts only when it is off screen.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "game/CCameraComponent.h"
#include "game/CSpawnPointComponent.h"
#include "game/UnkActor.h"
#include "game/UnkCameraViewBox.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU315.h"
#include "game/UnkWeakRef398.h"
#include "game/UnkXParasiteAI.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

extern "C" int rand();

struct UnkCamViewBox_l0e54f4;
void fn_71006e8a18(UnkXParasiteAI* self);

// The shape of the area that activates a spawn point.
struct UnkActivationArea_l6e8e8c {
    void** vtable;

    bool Contains(const CVector2D& point) {
        return reinterpret_cast<bool (*)(UnkActivationArea_l6e8e8c*, const CVector2D*)>(vtable[0x50 / 8])(this, &point);
    }
};
UnkActivationArea_l6e8e8c* fn_7101127b74(CSpawnPointComponent* spawn_point);

// The bounds of a view (UnkCameraViewBox), empty at first.
struct UnkViewBounds_l6e8e8c {
    CVector2D min = {FLT_MAX, FLT_MAX};
    CVector2D max = {-FLT_MAX, -FLT_MAX};

    UnkViewBounds_l6e8e8c& operator=(const UnkViewBounds_l6e8e8c& other) {
        min.x = other.min.x;
        min.y = other.min.y;
        max.x = other.max.x;
        max.y = other.max.y;
        return *this;
    }

    CVector2D Center() const { return (min + max) * 0.5f; }
    bool Contains(const CVector2D& p) const {
        return p.x >= min.x && p.x <= max.x && p.y >= min.y && p.y <= max.y;
    }
};

static inline Vector3 Position(const UnkActor* actor) {
    return reinterpret_cast<const Transform*>(actor->field_0x38)->GetTranslation();
}

// What a weak handle points at, null when there is no handle.
template <class T>
static inline T* Target(void* handle) {
    return handle ? reinterpret_cast<T*>(static_cast<WeakHandle*>(handle)->target) : nullptr;
}

static inline f32 Random01() {
    return static_cast<f32>((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 Clamp01(f32 t) {
    return !(t <= 0.0f) ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f;
}

static inline f32 Lerp(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return from * (1.0f - t) + to * t;
}

void fn_71006e8e8c(UnkXParasiteAI* self) {
    UnkActor* prey = Target<UnkActor>(self->field_0x147a0);
    if (!prey)
        return;
    CVector2D point;
    {
        Vector3 position = Position(prey);
        fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&position));
    }
    UnkActor* player = fn_7100d7c990(self->owner);
    CCameraComponent* camera = fn_7100defcec(g_unk_7101d47310);
    auto* spawn_point =
        Target<CSpawnPointComponent>(reinterpret_cast<UnkWeakRef398*>(self->owner)->field_0x398);
    if (!player || !camera || !spawn_point)
        return;

    UnkViewBounds_l6e8e8c view;
    UnkViewBounds_l6e8e8c bounds;
    fn_71010e53dc(camera, reinterpret_cast<UnkCameraViewBox*>(&view));
    fn_71010e54f4(camera, reinterpret_cast<UnkCamViewBox_l0e54f4*>(&bounds));
    bool in_view = view.Contains(point);
    if (UnkActivationArea_l6e8e8c* area = fn_7101127b74(spawn_point)) {
        CVector2D player_point;
        Vector3 position = Position(player);
        fn_710007b430(&player_point, reinterpret_cast<const CVector3D*>(&position));
        if (!area->Contains(player_point) || fn_7101053a7c(g_unk_7101d47310->field_0x1040))
            return;
    } else if (!in_view) {
        return;
    }

    Vector3 place(point.x, point.y, 0.0f);
    const Vector3 start = place;
    if (LengthSq(view.Center() - bounds.Center()) < 90000.0f)
        bounds = view;
    bounds.min.x -= 100.0f;
    bounds.min.y -= 100.0f;
    bounds.max.x += 100.0f;
    bounds.max.y += 100.0f;
    const CVector2D center = {start.x, start.y};

    if (self->field_0x147b8 || spawn_point->eXCellSpawnPositionMode == 1) {
        // Beside the nearest edge.
        f32 x = fabsf(center.x - bounds.min.x) < fabsf(center.x - bounds.max.x) ? bounds.min.x : bounds.max.x;
        f32 y = fabsf(center.y - bounds.min.y) < fabsf(center.y - bounds.max.y) ? bounds.min.y : bounds.max.y;
        f32 dx = fabsf(center.x - x);
        f32 dy = fabsf(center.y - y);
        f32 offset = Random01() * 400.0f - 200.0f;
        if (dx < dy)
            place = Vector3(x, center.y + offset, 0.0f);
        else
            place = Vector3(center.x + offset, y, 0.0f);
    } else {
        // At the far corner, moved up to 0.3 of the way along one of its two edges.
        f32 x = fabsf(center.x - bounds.min.x) > fabsf(center.x - bounds.max.x) ? bounds.min.x : bounds.max.x;
        f32 y = fabsf(center.y - bounds.min.y) > fabsf(center.y - bounds.max.y) ? bounds.min.y : bounds.max.y;
        f32 random = Random01();
        if (!(random <= 0.5f)) {
            f32 t = Lerp(0.0f, 0.3f, Clamp01((random - 0.5f) * 2.0f));
            y = y < point.y ? Lerp(bounds.min.y, bounds.max.y, t) : Lerp(bounds.max.y, bounds.min.y, t);
        } else {
            f32 t = Lerp(0.0f, 0.3f, Clamp01(random * 2.0f));
            x = x < point.x ? Lerp(bounds.min.x, bounds.max.x, t) : Lerp(bounds.max.x, bounds.min.x, t);
        }
        place = Vector3(x, y, 0.0f);
    }

    if (IsPositionOnScreen(g_unk_7101d47300, &place, 0, 0))
        return;
    fn_71006e8a18(self);
    self->owner->vf_0xd0(&place, true);
}
