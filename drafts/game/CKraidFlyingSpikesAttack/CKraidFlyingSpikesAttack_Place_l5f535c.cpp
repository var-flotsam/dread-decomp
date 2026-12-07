// CKraidFlyingSpikesAttack's unit. fn_71005f535c: places a freshly spawned spike actor next to Kraid
// (an offset per spike), turns it, sets its platform's height from Kraid's AI and counts the spike.
// Names and layouts are placeholders.
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkSpikeActor_l5f535c : ReflectedObject {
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
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118(Transform* transform, const u32& what);  // transform changed

    u8 pad_0x8[0x30];
    Transform transform;  // 0x38
    u8 pad_0x94[0x31c];
    bool field_0x3b0;
    u8 pad_0x3b1[0xf];
    bool field_0x3c0;
};
static_assert(__builtin_offsetof(UnkSpikeActor_l5f535c, field_0x3b0) == 0x3b0, "");
static_assert(__builtin_offsetof(UnkSpikeActor_l5f535c, field_0x3c0) == 0x3c0, "");

struct UnkKraidAI_l5f535c : ReflectedObject {
    u8 pad_0x8[0x14d28];
    f32 field_0x14d30;
};

struct UnkKraidOwner_l5f535c {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x1ac];
    UnkKraidAI_l5f535c* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkKraidOwner_l5f535c, ai) == 0x240, "");

struct UnkSpikePlatform_l5f535c {
    u8 pad_0x0[0x25c];
    f32 height;  // 0x25c
};

// Where each of the three spikes goes, relative to Kraid.
struct UnkSpikeOffset_l5f535c {
    f32 y;
    f32 x;
};

struct UnkSpikesConfig_l5f535c {
    u8 pad_0x0[0xec];
    UnkSpikeOffset_l5f535c offsets[3];  // 0xec
};

struct UnkFlyingSpikesAttack_l5f535c {
    u8 pad_0x0[0x8];
    UnkKraidOwner_l5f535c* owner;  // 0x8
    u8 pad_0x10[0x20];
    UnkSpikesConfig_l5f535c* config;  // 0x30
    s32 spawned;  // 0x38
};

UnkSpikePlatform_l5f535c* fn_71005f55a4(UnkSpikeActor_l5f535c* actor);
void CKraidSpikeMovablePlatformComponent_ResetStateAndRecordOwnerPosition(UnkSpikePlatform_l5f535c* platform);

// NON_MATCHING: 93.2%; the original keeps the x sum in each case and shares the y sum, this keeps y
// in each case and shares x (statement order x then y sinks one instruction too many).
void fn_71005f535c(UnkFlyingSpikesAttack_l5f535c* self, UnkSpikeActor_l5f535c* actor) {
    if (!actor || !fn_710009d50c(actor->refl_GetDynamicClass(), fn_7100d70c20()))
        return;

    if (UnkGameManagerSub_0x608* points = g_unk_7101d47310->field_0x608)
        fn_71011a2770(points, actor);

    UnkKraidAI_l5f535c* ai = self->owner->ai;
    if (ai && !fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005fac74()))
        ai = nullptr;
    UnkSpikePlatform_l5f535c* platform = fn_71005f55a4(actor);
    if (ai && platform)
        platform->height = ai->field_0x14d30 - 30.0f;

    base::math::Vector3 pos = self->owner->transform.GetTranslation();
    switch (self->spawned) {
    case 0:
        pos.y = self->config->offsets[0].y + pos.y;
        pos.x = self->config->offsets[0].x + pos.x;
        break;
    case 1:
        pos.y = self->config->offsets[1].y + pos.y;
        pos.x = self->config->offsets[1].x + pos.x;
        break;
    case 2:
        pos.y = self->config->offsets[2].y + pos.y;
        pos.x = self->config->offsets[2].x + pos.x;
        break;
    }
    actor->transform.SetTranslation(pos);
    actor->vf_0x118(&actor->transform, 1);
    actor->field_0x3b0 = true;
    actor->transform.SetAngle(base::math::Vector3(0.0f, -1.5707964f, 0.0f));
    actor->vf_0x118(&actor->transform, 2);
    actor->field_0x3c0 = true;
    if (platform)
        CKraidSpikeMovablePlatformComponent_ResetStateAndRecordOwnerPosition(platform);
    self->spawned++;
}
