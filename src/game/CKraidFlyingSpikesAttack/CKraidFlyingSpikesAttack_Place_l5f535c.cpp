// CKraidFlyingSpikesAttack's unit. fn_71005f535c: places a freshly spawned spike actor next to Kraid
// (an offset per spike), turns it, sets its platform's height from Kraid's AI and counts the spike.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Vector3;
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
struct UnkSpikesConfig_l5f535c {
    u8 pad_0x0[0xec];
    f32 firstY;   // 0xec
    f32 firstX;   // 0xf0
    f32 secondY;  // 0xf4
    f32 secondX;  // 0xf8
    f32 thirdY;   // 0xfc
    f32 thirdX;   // 0x100
};

struct UnkFlyingSpikesAttack_l5f535c {
    u8 pad_0x0[0x8];
    UnkKraidOwner_l5f535c* owner;  // 0x8
    u8 pad_0x10[0x20];
    UnkSpikesConfig_l5f535c* config;  // 0x30
    s32 spawned;  // 0x38
};

struct UnkSpikeComponent_b0266;
struct UnkSpikeActor_b0266;
struct UnkKraidSpikesAttack_ovb0118;
UnkSpikeComponent_b0266* fn_71005f55a4(UnkSpikeActor_b0266* actor);
void CKraidSpikeMovablePlatformComponent_ResetStateAndRecordOwnerPosition(UnkSpikeComponent_b0266* platform);

void fn_71005f535c(UnkKraidSpikesAttack_ovb0118* attack, ReflectedObject* spike) {
    if (!spike || !fn_710009d50c(spike->refl_GetDynamicClass(), fn_7100d70c20()))
        return;
    UnkFlyingSpikesAttack_l5f535c* self = reinterpret_cast<UnkFlyingSpikesAttack_l5f535c*>(attack);
    UnkSpikeActor_l5f535c* actor = static_cast<UnkSpikeActor_l5f535c*>(spike);

    if (UnkGameManagerSub_0x608* points = g_unk_7101d47310->field_0x608)
        fn_71011a2770(points, actor);

    UnkKraidAI_l5f535c* ai = self->owner->ai;
    if (ai && !fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005fac74()))
        ai = nullptr;
    UnkSpikeComponent_b0266* platform = fn_71005f55a4(reinterpret_cast<UnkSpikeActor_b0266*>(actor));
    if (ai && platform)
        reinterpret_cast<UnkSpikePlatform_l5f535c*>(platform)->height = ai->field_0x14d30 - 30.0f;

    Vector3 pos = self->owner->transform.GetTranslation();
    switch (self->spawned) {
    case 0:
        pos.x = self->config->firstX + pos.x;
        pos.y = self->config->firstY + pos.y;
        break;
    case 1:
        pos.x = self->config->secondX + pos.x;
        pos.y = self->config->secondY + pos.y;
        break;
    case 2:
        pos.x = self->config->thirdX + pos.x;
        pos.y = self->config->thirdY + pos.y;
        break;
    }
    actor->transform.SetTranslation(pos);
    actor->vf_0x118(&actor->transform, 1);
    actor->field_0x3b0 = true;
    actor->transform.SetAngle(Vector3(0.0f, -1.5707964f, 0.0f));
    actor->vf_0x118(&actor->transform, 2);
    actor->field_0x3c0 = true;
    if (platform)
        CKraidSpikeMovablePlatformComponent_ResetStateAndRecordOwnerPosition(platform);
    self->spawned++;
}
