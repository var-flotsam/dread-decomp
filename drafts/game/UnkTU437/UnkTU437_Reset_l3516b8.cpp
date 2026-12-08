// UnkTU437 unit (CAimComponent): resets the aim state, drops the held reference, releases the grapple
// when it is not latched, and re-picks the aim part from the actor's parts keeping its on/off state.
// Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CFXComponent.h"
#include "game/CGunComponent.h"
#include "game/UnkActor.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU39.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkGrappleSmOwner_ovb0047;

extern u64 g_unk_71016490f0;
void fn_710083ec2c(void* gun);
void fn_710081b808(UnkGrappleSmOwner_ovb0047* self);

struct UnkGrappleState_l3516b8 {
    u8 pad_0x0[0x10];
    s32 state;
};

struct UnkGrappleOwner_l3516b8 {
    u8 pad_0x0[0x490];
    UnkGrappleState_l3516b8* field_0x490;
};

struct UnkGrappleLink_l3516b8 {
    u8 pad_0x0[0x10];
    UnkGrappleOwner_l3516b8* owner;
};

struct UnkGrappleBeamGun_l3516b8 : ReflectedObject {
    u8 pad_0x8[0x1880];
    UnkGrappleLink_l3516b8* field_0x1888;
};

struct UnkAimPart_l3516b8 {
    u8 pad_0x0[0xb];
    u8 id;
};

struct UnkAimPartName_l3516b8 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkCameraState_l3516b8 {
    u8 pad_0x0[0x233c];
    u32 field_0x233c;
};

struct UnkAimComponent_l3516b8 {
    u8 pad_0x0[0x30];
    UnkActor* actor;
    u8 pad_0x38[0x4a8];
    UnkAimPartName_l3516b8* field_0x4e0;
    u8 pad_0x4e8[0x8];
    UnkSwitchObject* part;  // 0x4f0
    u8 pad_0x4f8[0x180];
    bool field_0x678;
    u8 pad_0x679[0x7];
    UnkRefObject* field_0x680;
    void* field_0x688;
    u8 pad_0x690[0x108];
    u8 field_0x798[0x8];
};

void fn_710034ff84(UnkAimComponent_l3516b8* self, u32 mode);

// Switches `part` off; whether it was on.
inline bool TurnOff(UnkSwitchObject* part) {
    if (!part)
        return false;
    bool was_on = part->field_0x121;
    fn_7100145e94(part, false);
    return was_on;
}

void fn_71003516b8(UnkAimComponent_l3516b8* self, s32 mode) {
    fn_710002fa90(self->field_0x798);
    self->field_0x678 = false;
    fn_7100d7c94c(self->actor, &g_unk_71016490f0);
    ResetRef(&self->field_0x680);
    if (mode != 2)
        fn_710034ff84(self, 3);

    if (void* gun = self->actor->field_0x2a8) {
        fn_710083ec2c(gun);
        auto* object = static_cast<ReflectedObject*>(fn_710083cd30(static_cast<UnkComponent_710035131c*>(gun)));
        if (object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100832034())) {
            auto* grapple = static_cast<UnkGrappleBeamGun_l3516b8*>(object);
            if (UnkGrappleLink_l3516b8* link = grapple->field_0x1888) {
                if (UnkGrappleOwner_l3516b8* owner = link->owner) {
                    UnkGrappleState_l3516b8* state = owner->field_0x490;
                    if (!state || (state->state != 1 && state->state != 3))
                        fn_710081b808(reinterpret_cast<UnkGrappleSmOwner_ovb0047*>(owner));
                }
            }
        }
    }

    UnkWorld* world = static_cast<UnkWorld*>(self->actor->field_0x280);
    bool was_on = world ? TurnOff(self->part) : false;
    if (world) {
        auto* part = reinterpret_cast<UnkAimPart_l3516b8*>(fn_7101152b90(world, self->field_0x4e0->hash));
        if (part && !fn_710114e680(reinterpret_cast<UnkObject*>(world), part->id))
            part = nullptr;
        fn_7100145e94(self->part = reinterpret_cast<UnkSwitchObject*>(part), was_on);
    }

    self->field_0x688 = nullptr;
    if (void* camera = self->actor->field_0x208)
        static_cast<UnkCameraState_l3516b8*>(camera)->field_0x233c = 0;
}
