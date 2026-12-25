// In unit 437 (CAimComponent): whether an aim target is accepted: its collider is none of the excluded ones, and
// the collider's owner plays none of the listed animation classes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAimComponent.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkFilterOwner_l358d68 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkFilterComponent_l358d68 : ReflectedObject {
    u8 pad_0x8[0x28];
    UnkFilterOwner_l358d68* owner;  // 0x30
};

struct UnkFilterCollider_l358d68 {
    u8 pad_0x0[0x10];
    UnkFilterComponent_l358d68* component;  // 0x10
};

// What the target's first slot points to.
struct UnkFilterHit_l358d68 {
    u8 pad_0x0[0x10];
    UnkFilterCollider_l358d68* collider;  // 0x10
};

struct UnkAimFilter_ovb0198l {
    u8 pad_0x0[0x10];
    base::UnkCountedArray<UnkFilterComponent_l358d68*, 1>* excluded;  // 0x10
    base::UnkCountedArray<const CClass*, 1>* classes;                 // 0x18
};

static inline UnkFilterHit_l358d68* HitOf(const UnkAimTarget* target) {
    return static_cast<UnkFilterHit_l358d68*>(target->slot.ptr);
}

bool fn_7100358d68(UnkAimFilter_ovb0198l* self, UnkAimTarget* target) {
    bool accepted = true;
    for (UnkFilterComponent_l358d68* item : *self->excluded) {
        accepted = accepted && (!item || !HitOf(target) || !HitOf(target)->collider ||
                                item != HitOf(target)->collider->component);
    }
    if (!accepted)
        return false;
    for (const CClass* cls : *self->classes) {
        bool playing = false;
        if (HitOf(target) && HitOf(target)->collider) {
            UnkFilterComponent_l358d68* component = HitOf(target)->collider->component;
            if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44())) {
                UnkFilterOwner_l358d68* owner = component->owner;
                if (owner && owner->animation)
                    playing = fn_710117b348(owner->animation, cls);
            }
        }
        accepted = accepted && !playing;
    }
    return accepted;
}
