// CVulkranAIComponent unit: spawns a magma ball from its actor definition ahead of the owner, turned along
// `angle`, and hands its movement component speed, direction and owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU341.h"
#include "game/UnkTU344.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

// Whether magma balls may be spawned.
extern bool g_unk_7101cb1dc8;

struct alignas(8) UnkActorDefType_l6ddafc {
    u32 id;
};

struct UnkVulkranParams_l6ddafc {
    u8 pad_0x0[0x6c8];
    f32 spawn_distance;  // 0x6c8
    u8 pad_0x6cc[0x14];
    u32 mode;  // 0x6e0
};

// The id of the magma ball's actor definition.
char* fn_71006daba0(char* params);

struct UnkVulkranOwner_l6ddafc {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38: the position is its translation

    base::math::Vector3 Position() const { return base::math::Vector3(transform.m[3], transform.m[7], transform.m[11]); }
};

struct UnkVulkranAI_l6ddafc {
    u8 pad_0x0[0x30];
    UnkVulkranOwner_l6ddafc* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkVulkranParams_l6ddafc* params;  // 0x146c8
};
static_assert(__builtin_offsetof(UnkVulkranAI_l6ddafc, params) == 0x146c8, "layout");

void fn_71006dddac(UnkVulkranAI_l6ddafc* self);

struct UnkMagmaBallMovement_l6ddafc : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x28];
    base::math::Vector3 dir;  // 0x40
    u8 pad_0x4c[0x30];
    f32 speed;  // 0x7c
    u8 pad_0x80[0x88];
    f32 field_0x108;
    u8 pad_0x10c[0x464];
    bool field_0x570;

    void SetOwner(UnkVulkranOwner_l6ddafc* owner) {
        reinterpret_cast<void (*)(UnkMagmaBallMovement_l6ddafc*, UnkVulkranOwner_l6ddafc*)>(
            (*reinterpret_cast<void***>(this))[0x290 / 8])(this, owner);
    }
    void vf_0x2c0() {
        reinterpret_cast<void (*)(UnkMagmaBallMovement_l6ddafc*)>((*reinterpret_cast<void***>(this))[0x2c0 / 8])(
            this);
    }
};
static_assert(__builtin_offsetof(UnkMagmaBallMovement_l6ddafc, field_0x570) == 0x570, "layout");

struct UnkMagmaBallActor_l6ddafc : ReflectedObject {
    u8 pad_0x8[0x1e8];
    ReflectedObject* movement;  // 0x1f0

    // vtable slot 0xd0: places the actor at `pos`.
    void SetPosition(const base::math::Vector3* pos, bool flag) {
        reinterpret_cast<void (*)(UnkMagmaBallActor_l6ddafc*, const base::math::Vector3*, bool)>(
            (*reinterpret_cast<void***>(this))[0xd0 / 8])(this, pos, flag);
    }
    // vtable slot 0xd8: turns the actor to `angles`.
    void SetAngles(const base::math::Vector3* angles, bool flag) {
        reinterpret_cast<void (*)(UnkMagmaBallActor_l6ddafc*, const base::math::Vector3*, bool)>(
            (*reinterpret_cast<void***>(this))[0xd8 / 8])(this, angles, flag);
    }
};
static_assert(__builtin_offsetof(UnkMagmaBallActor_l6ddafc, movement) == 0x1f0, "layout");

// The id's string, which the factory takes as the definition's path, counting the read.
inline const char* PathOf(CStrId* id) {
    ++id->data->reads;
    return reinterpret_cast<const char*>(&id->data->String());
}

inline CStrId* DefId(UnkVulkranParams_l6ddafc* params) {
    return reinterpret_cast<CStrId*>(fn_71006daba0(reinterpret_cast<char*>(params)));
}

// Whether `obj` is of the class `Getter` describes, or derives from it.
template <const CClass* (*Getter)()>
inline bool IsKindOf(const ReflectedObject* obj) {
    return fn_710009d50c(obj->refl_GetDynamicClass(), Getter());
}

bool fn_71006ddafc(UnkVulkranAI_l6ddafc* self, f32 speed, f32 angle, f32 field_0x108,
                   UnkMagmaBallMovement_l6ddafc** out_ball) {
    if (g_unk_7101cb1dc8) {
        UnkActorDefFactory* factory = g_unk_71726a0220;
        const char* path = PathOf(DefId(self->params));
        CStrId* id = DefId(self->params);
        UnkActorDefType_l6ddafc type;
        type.id = g_unk_7172a0ba48;
        auto* actor = reinterpret_cast<UnkMagmaBallActor_l6ddafc*>(
            fn_710119438c(factory, path, id, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
        if (actor && IsKindOf<fn_7100d70c20>(actor)) {
            ReflectedObject* movement = actor->movement;
            if (movement && IsKindOf<fn_71006df3d4>(movement))
                *out_ball = static_cast<UnkMagmaBallMovement_l6ddafc*>(movement);
            else
                *out_ball = nullptr;
            ReflectedObject* char_class = *out_ball ? (*out_ball)->char_class : nullptr;
            if (char_class && IsKindOf<fn_71006defd8>(char_class) && *out_ball) {
                if (self->params->mode == 1)
                    fn_71006dddac(self);
                UnkVulkranOwner_l6ddafc* owner = self->owner;
                base::math::Vector3 pos = owner->Position();
                f32 distance = self->params->spawn_distance;
                const base::math::Matrix44& m = fn_710002614c(&owner->transform);
                const base::math::Vector3 forward(m.m[1], m.m[5], m.m[9]);
                base::math::Vector3 ahead(distance * forward.x, distance * forward.y, distance * forward.z);
                pos.x = ahead.x + pos.x;
                pos.y = ahead.y + pos.y;
                pos.z = ahead.z + pos.z;
                actor->SetPosition(&pos, true);

                base::math::Vector3 dir(cosf(angle), sinf(angle), 0.0f);
                base::math::Vector3 angles =
                    reinterpret_cast<base::math::Vector3 (*)(const base::math::Vector3&)>(&fn_710007a7f0)(dir);
                actor->SetAngles(&angles, true);

                (*out_ball)->field_0x570 = false;
                (*out_ball)->speed = speed;
                (*out_ball)->field_0x108 = field_0x108;
                (*out_ball)->dir = dir;
                (*out_ball)->SetOwner(self->owner);
                (*out_ball)->vf_0x2c0();
                return true;
            }
            fn_7100232c68(actor);
        }
        *out_ball = nullptr;
    }
    return false;
}
