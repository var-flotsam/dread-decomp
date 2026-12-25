// CGun unit: at most once per cooldown (+0x1878, reset to 0.3), plays the sound the owner's AI component
// gives for `kind` at a position, on the gun's entity.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;

// The owner's AI component (a CCharClassAIComponent): slot 0xa8 gives the sound path for a kind.
struct UnkGunAI_l836908 : base::reflection::ReflectedObject {
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual const CFilePathStrId& vf_0xa8(u32 kind);
};

// The object if it is a CCharClassAIComponent, else null.
static inline UnkGunAI_l836908* AsAIComponent(UnkGunAI_l836908* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100408b2c()) ? object : nullptr;
}

struct UnkGunAIHolder_l836908 {
    u8 pad_0x0[0x10];
    UnkGunAI_l836908* ai;  // 0x10
};

struct UnkGunOwner_l836908 {
    u8 pad_0x0[0x240];
    UnkGunAIHolder_l836908* field_0x240;  // 0x240
};

struct UnkPos_l836908 {
    f32 x, y, z;
};

struct UnkGun_l836908 {
    u8 pad_0x0[0x18];
    UnkEntityWithSound* entity;  // 0x18
    u8 pad_0x20[0x1878 - 0x20];
    f32 cooldown;  // 0x1878
};

void fn_7100836908(UnkGun_l836908* self, u32 kind, const UnkPos_l836908* pos, UnkGunOwner_l836908* owner) {
    if (self->cooldown > 0.0f)
        return;
    self->cooldown = 0.3f;
    if (!owner || !owner->field_0x240)
        return;

    UnkGunAI_l836908* ai = AsAIComponent(owner->field_0x240->ai);

    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 0;
    s_desc.path = ai->vf_0xa8(kind);
    s_desc.position[0] = pos->x;
    s_desc.position[1] = pos->y;
    s_desc.position[2] = pos->z;
    s_desc.field_0x6d = true;
    s_desc.field_0x38 = 1.7f;
    s_desc.field_0x44 = 1.05f;
    s_desc.kind.field_0x4 = 0;
    s_desc.field_0x3c = 300.0f;
    s_desc.field_0x40 = 3000.0f;
    if (self->entity)
        fn_7100d7c2f0(self->entity, reinterpret_cast<const u32*>(&s_desc), false, true, true);
}
