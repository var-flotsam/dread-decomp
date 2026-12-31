// CDredhedDiveAttack's unit: starts the dive. Resets the attack's state, then, when the target has its
// object at +0x210 and its flag at +0xf9 is clear, plays the owner's animation one way and enables the
// collider; otherwise the other way with the collider's flag 0x100000.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkAttack.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkShakernautId.h"
#include "types.h"
#include "../../game_s7/PropertyBagS7.h"

using base::global::CStrId;

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726da328;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726da330;

struct UnkDredhedDiveCollider {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60(u32 flags);
};

struct UnkDredhedDiveTargetState {
    u8 pad_0x0[0xf9];
    u8 field_0xf9;
};

struct UnkDredhedDiveTarget {
    u8 pad_0x0[0x1f0];
    UnkDredhedDiveTargetState* field_0x1f0;
    u8 pad_0x1f8[0x18];
    void* field_0x210;
};

struct UnkDredhedDiveAttackStart {
    void** vtable;
    UnkActor* owner;
    u8 pad_0x10[0x24];
    bool field_0x34;
    u8 pad_0x35[3];
    f32 field_0x38;
    u32 field_0x3c;
    u8 field_0x40;
    u8 pad_0x41[3];
    f32 field_0x44;
    u32 field_0x48;
    u8 pad_0x4c[4];
    u8 field_0x50;
    u8 pad_0x51[3];
    u32 field_0x54;
    u8 field_0x58;
};

void fn_71004e4a38(UnkDredhedDiveAttackStart* self, u32 value);

// The animation's flags as the two calls below take them: passed by value, by a copy constructor of their own.
struct UnkAnimationFlags_l4e490c : UnkShakernautId_b53 {
    explicit UnkAnimationFlags_l4e490c(u32 flags) { value = flags; }
    UnkAnimationFlags_l4e490c(const UnkAnimationFlags_l4e490c& other) { value = other.value; }
};

static inline void SetFlags(UnkShakernautCtrl_b53* animation, UnkAnimationFlags_l4e490c flags) {
    fn_7101178564(animation, &flags, true, false);
}

static inline void ClearFlags(UnkShakernautCtrl_b53* animation, UnkAnimationFlags_l4e490c flags) {
    fn_71011785a8(animation, &flags, true, false);
}

void fn_71004e490c(UnkDredhedDiveAttackStart* self) {
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    self->field_0x38 = -1.0f;
    self->field_0x3c = 0;
    self->field_0x48 = 0;
    self->field_0x40 = 0;
    self->field_0x50 = 0;
    self->field_0x58 = 0;
    UnkDredhedDiveTarget* target = reinterpret_cast<UnkDredhedDiveTarget*>(fn_7100d7c990(self->owner));
    void* object = target->field_0x210;
    u8 blocked = target->field_0x1f0->field_0xf9;
    bool enabled = !blocked && object;
    self->field_0x54 = 0;
    self->field_0x34 = enabled;
    self->field_0x44 = enabled ? 0.0f : 1.0f;
    UnkShakernautCtrl_b53* animation = static_cast<UnkShakernautCtrl_b53*>(self->owner->field_0x220);
    UnkCollisionContainer* collision = self->owner->field_0x2a0;
    if (object && !blocked) {
        SetFlags(animation, UnkAnimationFlags_l4e490c(0x200));
        reinterpret_cast<UnkDredhedDiveCollider*>(fn_7100864194(collision, &g_unk_71726da328))->vf_0x60(0);
    } else {
        ClearFlags(animation, UnkAnimationFlags_l4e490c(0x200));
        reinterpret_cast<UnkDredhedDiveCollider*>(fn_7100864194(collision, &g_unk_71726da328))->vf_0x60(0x100000);
    }
    fn_710033187c(
        reinterpret_cast<PropertyBag*>(static_cast<UnkAnimationComponent*>(self->owner->field_0x220)->field_0x80),
        g_unk_71726da330, self->field_0x44);
    fn_71004e4a38(self, 0);
}
