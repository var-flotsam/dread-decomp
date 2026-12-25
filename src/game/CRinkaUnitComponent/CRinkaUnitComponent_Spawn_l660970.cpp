// CRinkaUnitComponent's unit (tools/tu_map.py): advances the spawn timer and slides the spawned Rinka out of
// the unit along its up axis; once the spawn time is up, aims it, plays the spawn effect and asks the state
// machine for state 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CAutclastChargeAttack.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkModelManager.h"
#include "game/UnkSmMachine_b61.h"
#include "game/UnkSmState_b61.h"
#include "base/UnkCountedArray.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2739.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassRinkaUnitComponent/CTunableCharClassRinkaUnitComponent.h"
#include "types.h"

struct UnkRinkaAimAI_ovb0069;
void fn_710065e31c(UnkRinkaAimAI_ovb0069* self);

extern CCharClassRinkaUnitComponent::CTunableCharClassRinkaUnitComponent g_tunable_char_class_rinka_unit_component;
__attribute__((visibility("hidden"))) extern const u8 g_unk_71726fd120[];  // the spawn effect's path id

struct UnkRinkaBody_l660970;
struct UnkRinkaBodyVtable_l660970 {
    void* unk_0x0[26];
    void (*set_position)(UnkRinkaBody_l660970* self, const base::math::Vector3* v, bool a);  // 0xd0
};

struct UnkRinkaBody_l660970 {
    UnkRinkaBodyVtable_l660970* vtable;
    u8 pad_0x8[0x37c - 0x8];
    f32 length;  // 0x37c

    void SetPosition(const base::math::Vector3& v) { vtable->set_position(this, &v, true); }
};

struct UnkRinkaAI_l660970 {
    u8 pad_0x0[0x30];
    UnkRinkaBody_l660970* body;  // 0x30
};

struct UnkRinkaLink_l660970 {
    u8 pad_0x0[0x10];
    UnkRinkaAI_l660970* ai;  // 0x10
};

struct UnkRinkaActor_l660970 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkRinkaUnit_l660970 {
    u8 pad_0x0[0x30];
    UnkRinkaActor_l660970* owner;  // 0x30
    u8 pad_0x38[0x1a8 - 0x38];
    UnkSmMachine_b61 machine;  // 0x1a8
    f32 timer;                 // 0x258
    UnkRinkaLink_l660970* link;  // 0x260
};
static_assert(__builtin_offsetof(UnkRinkaUnit_l660970, timer) == 0x258, "layout");
static_assert(__builtin_offsetof(UnkRinkaUnit_l660970, link) == 0x260, "layout");

inline f32 Clamp01_l660970(f32 v) {
    return !(v <= 0.0f) ? (!(v >= 1.0f) ? v : 1.0f) : 0.0f;
}

inline base::math::Vector3 Scaled_l660970(f32 s, const base::math::Vector3& v) {
    return base::math::Vector3(s * v.x, s * v.y, s * v.z);
}

inline base::math::Vector3 Scaled_l660970(const base::math::Vector3& v, f32 s) {
    return base::math::Vector3(v.x * s, v.y * s, v.z * s);
}

inline base::math::Vector3 Sum_l660970(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline base::math::Vector3 Difference_l660970(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline base::math::Vector3 Lerp_l660970(const base::math::Vector3& from, const base::math::Vector3& to, f32 t) {
    if (t >= 1.0f)
        return to;
    base::math::Vector3 rest = Scaled_l660970(from, 1.0f - t);
    return Sum_l660970(Scaled_l660970(to, t), rest);
}

// The up axis (the matrix's second column).
inline base::math::Vector3 UpAxis_l660970(Transform& xform) {
    const base::math::Matrix44& matrix = xform.GetMatrix();
    return base::math::Vector3(matrix.m[1], matrix.m[5], matrix.m[9]);
}

static inline bool FindState_l660970(UnkSmMachine_b61* self, u32 id, UnkSmState_b61*& out) {
    out = base::FindState(self->states, id);
    return out != nullptr;
}

template <u32 None>
static inline void SwitchState_l660970(UnkSmMachine_b61* self, u32 id, UnkSmState_b61* current) {
    if (!current || current->id != id) {
        UnkSmState_b61* found;
        UnkSmState_b61* next;
        u32 enter;
        if (FindState_l660970(self, id, found)) {
            next = found;
            enter = true;
        } else {
            if (id != 0)
                goto done;
            enter = false;
            next = nullptr;
        }
        if (current) {
            current->vf_0x18(id);
            self->vf_0x28(self->current, next);
        }
        self->previous = self->current;
        self->current = found;
        if (enter) {
            typedef void (*EnteredFn)(UnkSmState_b61*, s32);
            s32 previous_id = self->previous ? self->previous->id : None;
            EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
            entered(next, previous_id);
            self->vf_0x20(self->previous, next);
        }
    }
done:
    self->pending = None;
}

template <u32 Last, u32 None>
static inline void RequestState_l660970(UnkSmMachine_b61* self, u32 id) {
    u32* pending = &self->pending;
    *pending = id;
    if (id > Last)
        return;
    if (self->busy)
        return;
    SwitchState_l660970<None>(self, id, self->current);
}

static inline UnkModelManager* ModelManager_l660970() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

static inline void PlayEffect_l660970(UnkModelManager* manager, const void* effect, base::math::Vector3 position,
                                      base::math::Vector3 rotation, base::math::Vector3 scale) {
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, effect, false, true);
    if (!fx)
        return;
    fx->vtable->set_position(fx, &position);
    fx->vtable->set_rotation(fx, &rotation);
    fx->vtable->set_scale(fx, &scale);
    fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
    fx->vtable->set_loop(fx, true);
    fx->vtable->set_speed(fx, -1.0f);
    fn_71011a9bb4(manager, fx);
}

// CLEANUP(steering): goto: the state switch leaves its search early when the state is not there
void fn_7100660970(UnkRinkaUnit_l660970* self, f32 dt) {
    self->timer += dt;
    UnkRinkaBody_l660970* body;
    if (!self->link || !self->link->ai || !(body = self->link->ai->body)) {
        RequestState_l660970<3, 4>(&self->machine, 1);
        return;
    }
    {
        // The Rinka starts one body length below the unit and ends one above it.
        f32 length = body->length;
        base::math::Vector3 from = Difference_l660970(self->owner->xform.GetTranslation(), Scaled_l660970(length, UpAxis_l660970(self->owner->xform)));
        base::math::Vector3 to = Sum_l660970(self->owner->xform.GetTranslation(), Scaled_l660970(length, UpAxis_l660970(self->owner->xform)));
        body->SetPosition(Lerp_l660970(from, to, Clamp01_l660970(self->timer / g_tunable_char_class_rinka_unit_component.fSpawnTime)));
        if (!(self->timer >= g_tunable_char_class_rinka_unit_component.fSpawnTime))
            return;

        fn_710065e31c(reinterpret_cast<UnkRinkaAimAI_ovb0069*>(self->link ? self->link->ai : nullptr));
        UnkModelManager* manager = ModelManager_l660970();
        Transform& xform = self->owner->xform;
        PlayEffect_l660970(manager, g_unk_71726fd120, xform.GetTranslation(), xform.GetAngle(), base::math::Vector3(1.0f, 1.0f, 1.0f));
        RequestState_l660970<3, 4>(&self->machine, 1);
    }
}
