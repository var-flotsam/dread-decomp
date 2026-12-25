// CEmmyGrabSamusAttack's unit: starts the grab effect. Unless the E.M.M.I. character class says otherwise,
// creates the effect on the owner, places it (moved by 17 for the id g_unk_71726de5a0), names it after the
// given id, shows it at full scale and, when +0x790 is set, keeps it at half scale.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEmmyGrabSamusAttack.h"
#include "game/CFXComponent.h"
#include "game/UnkActor.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CClass;

// An effect of the grab: the id that names it.
struct UnkGrabArg_b61 {
    CStrId id;
};
extern UnkGrabArg_b61 g_unk_71726de590 __attribute__((visibility("hidden")));

void fn_710050f04c(UnkGrabFx4_b61* self);

struct UnkEmmyCharClassData_l50afd0 {
    u8 pad_0x0[0x18c];
    s32 field_0x18c;
};

struct UnkReflObject_l50afd0 {
    void** vtable;
    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkReflObject_l50afd0*)>(vtable[0])(this); }
    UnkEmmyCharClassData_l50afd0* vf_0xd8() {
        return reinterpret_cast<UnkEmmyCharClassData_l50afd0* (*)(UnkReflObject_l50afd0*)>(vtable[0xd8 / 8])(this);
    }
};

struct UnkEmmyAI_l50afd0 : UnkReflObject_l50afd0 {
    u8 pad_0x8[8];
    UnkReflObject_l50afd0* char_class;  // 0x10
};

struct UnkEffect_l50afd0 {
    void** vtable;
    void SetScale(const Vector3* scale) {
        reinterpret_cast<void (*)(UnkEffect_l50afd0*, const Vector3*)>(vtable[0x20 / 8])(this, scale);
    }
    void SetActive(bool on) { reinterpret_cast<void (*)(UnkEffect_l50afd0*, bool)>(vtable[0x40 / 8])(this, on); }
};

struct UnkGrabAttack_l50afd0 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x790 - 0x10];
    bool field_0x790;
    u8 pad_0x791[7];
    UnkEffect_l50afd0* field_0x798;
};

// Places `effect` at `offset` from the object and names it.
static inline void PlaceEffect(void* object, UnkEffect_l50afd0* effect, Vector3 offset, Vector3 rotation, const CStrId& name) {
    fn_710115217c(object, effect, 0, 6, &CStrId::Empty(), reinterpret_cast<const CVector3D&>(offset),
                  reinterpret_cast<const CVector3D&>(rotation), const_cast<char*>(name.Text()));
}

void fn_710050afd0(UnkGrabFx4_b61* attack, UnkGrabArg_b61* arg) {
    fn_710050f04c(attack);
    auto* self = reinterpret_cast<UnkGrabAttack_l50afd0*>(attack);
    auto* ai = static_cast<UnkEmmyAI_l50afd0*>(self->owner->field_0x240);
    if (!ai || !fn_710009d50c(ai->vf_0x0(), fn_710053b934()))
        return;
    UnkReflObject_l50afd0* cc = ai->char_class;
    if (!cc || !fn_710009d50c(cc->vf_0x0(), fn_710051e010()))
        return;
    if (cc->vf_0xd8()->field_0x18c != 0)
        return;
    void* object = self->owner->field_0x280;
    auto* effect = reinterpret_cast<UnkEffect_l50afd0*>(
        fn_71011520a8(static_cast<char*>(object), 0, reinterpret_cast<char*>(&g_unk_71726de590), 1));
    if (!effect)
        return;
    Vector3 offset(0.0f, 0.0f, 0.0f);
    if (arg->id == g_unk_71726de5a0.id)
        offset.x = 17.0f;
    PlaceEffect(object, effect, offset, Vector3(0.0f, 0.0f, 0.0f), arg->id);
    Vector3 scale(1.0f, 1.0f, 1.0f);
    effect->SetScale(&scale);
    CFXComponent_AddNamedEffect(static_cast<UnkRinkaControl_ovb0090*>(object),
                                reinterpret_cast<UnkFxObject_ovb0041*>(effect),
                                reinterpret_cast<UnkRinkaEntry_ruc**>(&CStrId::Empty()), nullptr, 0);
    effect->SetActive(true);
    if (self->field_0x790) {
        self->field_0x798 = effect;
        scale = Vector3(0.5f, 0.5f, 0.5f);
        effect->SetScale(&scale);
    }
}
