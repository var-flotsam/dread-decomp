// CRinkaUnitComponent's unit (tools/tu_map.py): advances the spawn timer and slides the spawned Rinka out of
// the unit along its up axis; once the spawn time is up, aims it, plays the spawn effect and asks the state
// machine for state 1. Names and layouts are placeholders.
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

void fn_7100660970(UnkRinkaUnit_l660970* self, f32 dt) {
    self->timer += dt;
    UnkRinkaBody_l660970* body;
    if (!self->link || !self->link->ai || !(body = self->link->ai->body)) {
        RequestState_l660970<3, 4>(&self->machine, 1);
        return;
    }
    {
        // The Rinka starts one body length below the unit and ends one above it.
        Transform& xform = self->owner->xform;
        f32 from_x = xform.m[0][3];
        f32 from_y = xform.m[1][3];
        f32 length = body->length;
        f32 from_z = xform.m[2][3];
        const base::math::Matrix44& m0 = xform.GetMatrix();
        f32 start_x = from_x - length * m0.m[1];
        f32 start_y = from_y - length * m0.m[5];
        f32 start_z = from_z - length * m0.m[9];
        Transform& xform1 = self->owner->xform;
        f32 to_x = xform1.m[0][3];
        f32 to_y = xform1.m[1][3];
        f32 to_z = xform1.m[2][3];
        const base::math::Matrix44& m1 = xform1.GetMatrix();
        f32 x = to_x + length * m1.m[1];
        f32 y = to_y + length * m1.m[5];
        f32 z = to_z + length * m1.m[9];
        f32 ratio = self->timer / g_tunable_char_class_rinka_unit_component.fSpawnTime;
        f32 t = !(ratio <= 0.0f) ? (!(ratio >= 1.0f) ? ratio : 1.0f) : 0.0f;
        if (!(t >= 1.0f)) {
            f32 s = 1.0f - t;
            x = x * t + start_x * s;
            y = y * t + start_y * s;
            z = z * t + start_z * s;
        }
        base::math::Vector3 position(x, y, z);
        body->vtable->set_position(body, &position, true);
        if (!(self->timer >= g_tunable_char_class_rinka_unit_component.fSpawnTime))
            return;

        fn_710065e31c(reinterpret_cast<UnkRinkaAimAI_ovb0069*>(self->link ? self->link->ai : nullptr));
        UnkModelManager* manager = ModelManager_l660970();
        base::math::Vector3 fx_position = self->owner->xform.GetTranslation();
        base::math::Vector3 fx_angle = self->owner->xform.GetAngle();
        base::math::Vector3 fx_scale(1.0f, 1.0f, 1.0f);
        UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, g_unk_71726fd120, false, true);
        if (fx) {
            fx->vtable->set_position(fx, &fx_position);
            fx->vtable->set_rotation(fx, &fx_angle);
            fx->vtable->set_scale(fx, &fx_scale);
            fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
            fx->vtable->set_loop(fx, true);
            fx->vtable->set_speed(fx, -1.0f);
            fn_71011a9bb4(manager, fx);
        }
        RequestState_l660970<3, 4>(&self->machine, 1);
    }
}
