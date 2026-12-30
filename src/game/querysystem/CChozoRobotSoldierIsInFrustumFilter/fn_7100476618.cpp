// querysystem::CChozoRobotSoldierIsInFrustumFilter's unit: rejects a position for a Chozo robot soldier
// when the box around it, the actor's target and the other soldiers no longer fits the camera's view.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/tunable/CTunable.h"
#include "game/CCharacterMovement.h"
#include "game/CChozoRobotSoldierAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU365.h"
#include "types.h"

struct UnkFrustumCamera_l476618 {
    u8 pad_0x0[0x6c];
    f32 fov;  // degrees
    u8 pad_0x70[0x4];
    f32 distance;
};

struct UnkSoldierAI_l476618 {
    virtual const base::reflection::CType* vf_0x0();
    u8 pad_0x8[0x28];
    UnkActor* actor;
    u8 pad_0x38[0x146f0];
    u8 field_0x14728[0x8];
};
static_assert(__builtin_offsetof(UnkSoldierAI_l476618, field_0x14728) == 0x14728, "layout");

struct UnkSoldierEntry_l476618 {
    u8 pad_0x0[0x10];
    UnkSoldierAI_l476618* component;
};

struct UnkSoldierList_l476618 {
    UnkSoldierEntry_l476618** data;
    u32 count;

    UnkSoldierEntry_l476618** begin() const { return data; }
    UnkSoldierEntry_l476618** end() const { return data + count; }
};

struct UnkPosition_l476618 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
};

// What this function reads of the lazily created manager: the player's actor.
struct UnkManagerView_l476618 {
    u8 pad_0x0[0x2a0];
    UnkActor* player;
};

struct UnkFrustumFilter_l476618;
struct UnkBossCameraLink_l3ae428;
struct UnkWeakTarget;

UnkBossCameraLink_l3ae428* fn_71003aff78(UnkWeakTarget* target);
UnkPosition_l476618* fn_71004739f8(UnkSoldierAI_l476618* soldier);

static inline UnkManager_71726af468* GetManager_l476618() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return g_unk_71726af468;
}

inline bool HasPlayer_l476618(const UnkManagerView_l476618* manager, const UnkActor* actor) {
    return manager->player == actor;
}

inline bool IsPlayer_l476618(const UnkSoldierAI_l476618* ai) {
    return HasPlayer_l476618(reinterpret_cast<UnkManagerView_l476618*>(GetManager_l476618()), ai->actor);
}

inline f32 Min_l476618(f32 a, f32 b) {
    return a < b ? a : b;
}

inline f32 Max_l476618(f32 a, f32 b) {
    return a > b ? a : b;
}

struct UnkBox_l476618 {
    base::math::CVector2D min, max;

    void Add(f32 x, f32 y) {
        min.x = Min_l476618(min.x, x);
        min.y = Min_l476618(min.y, y);
        max.x = Max_l476618(max.x, x);
        max.y = Max_l476618(max.y, y);
    }
    f32 Width() const { return max.x - min.x; }
    f32 Height() const { return max.y - min.y; }
};

inline base::math::Vector3 Position_l476618(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

inline base::math::Vector3 Sub_l476618(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline base::math::Vector3 Add_l476618(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline base::math::Vector3 Scale_l476618(const base::math::Vector3& v, f32 s) {
    return base::math::Vector3(v.x * s, v.y * s, v.z * s);
}

inline base::math::Vector3 Normalized_l476618(const base::math::Vector3& v) {
    return Scale_l476618(v, 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f));
}

// NON_MATCHING(minor): the width's product is in s3, the original's in s0.
bool fn_7100476618(const UnkFrustumFilter_l476618* self, UnkActor* actor, const UnkActor* at) {
    if (actor) {
        UnkSoldierAI_l476618* ai = static_cast<UnkSoldierAI_l476618*>(actor->field_0x240);
        if (ai && fn_710009d50c(ai->vf_0x0(), fn_710046ea2c())) {
            base::math::Vector3 position = Position_l476618(at);
            if (actor->field_0x1f8)
                position.y += fn_7100977bec(static_cast<UnkFlagged*>(actor->field_0x1f8));

            UnkBreakableTarget* target = *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(ai->field_0x14728));
            if (target && target->field_0x10) {
                const UnkFrustumCamera_l476618* camera = reinterpret_cast<const UnkFrustumCamera_l476618*>(
                    fn_71003aff78(reinterpret_cast<UnkWeakTarget*>(target->field_0x10)));
                const f32 half_tan = tanf(static_cast<f32>(camera->fov * 3.14159265358979323846 / 180.0) * 0.5f);
                const f32 width = (half_tan * camera->distance - 200.0f) * 2.0f;
                const f32 aspect = fn_7100132fa0();

                const UnkActor* focus = fn_7100d7c990(actor);
                UnkBox_l476618 box = {{position.x, position.y}, {position.x, position.y}};
                box.Add(focus->field_0x44, focus->field_0x54);
                const UnkSoldierList_l476618* soldiers = reinterpret_cast<const UnkSoldierList_l476618*>(fn_710046eee4());
                for (UnkSoldierEntry_l476618* entry : *soldiers) {
                    UnkSoldierAI_l476618* other = entry ? entry->component : nullptr;
                    if (other == ai)
                        continue;
                    f32 x, y;
                    if (!IsPlayer_l476618(other)) {
                        UnkPosition_l476618* place = fn_71004739f8(other);
                        if (!place)
                            continue;
                        x = place->x;
                        y = place->y;
                    } else if (IsPlayer_l476618(other)) {
                        // The player counts at a fixed distance out along the direction to it.
                        const base::math::Vector3 player = Position_l476618(other->actor);
                        const base::math::Vector3 dir =
                            Normalized_l476618(Sub_l476618(player, Position_l476618(fn_7100d7c990(actor))));
                        const base::math::Vector3 place =
                            Add_l476618(Position_l476618(fn_7100d7c990(actor)), Scale_l476618(dir, 500.0f));
                        x = place.x;
                        y = place.y;
                    } else {
                        continue;
                    }
                    box.Add(x, y);
                }

                const u8 fits_across = width >= box.Width();
                const u8 fits_up = width / aspect >= box.Height();
                if (fits_across && fits_up)
                    return false;
            }
        }
    }
    return true;
}
