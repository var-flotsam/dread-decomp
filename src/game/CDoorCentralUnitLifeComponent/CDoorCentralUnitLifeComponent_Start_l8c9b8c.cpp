// CDoorCentralUnitLifeComponent's unit: the start. Links the handle at +0xc10 to the part, requests state 1 or
// passes the closed flag on, sends the open request and enters state 2 when the registry says so, then plays a
// key for every other central unit. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CDroppableLifeComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCentralUnitList.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkDoorStateMachine_l8d0250.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkModeFlags.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2547.h"
#include "game/UnkTU794.h"
#include "game/UnkTU811.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"


using base::global::CStrId;

struct UnkDoorLife_l8d0250;
struct UnkDoorLife_b56;
struct UnkUnit2547;
struct UnkDoorHitKind_l8ca3f8;

void fn_7100565d38(UnkTutoHandle* handle, UnkTutoHandle** slot);
void fn_71008d0250(UnkDoorLife_l8d0250* self);
void fn_71008ca0b8(UnkDoorLife_b56* self, bool closed);
struct UnkAIManagerList_A5_b69;
bool fn_7100dae840(UnkAIManagerList_A5_b69* self);
bool fn_7100ddb8cc(UnkUnit2547* self);

__attribute__((visibility("hidden"))) extern UnkDoorHitKind_l8ca3f8* g_unk_7172730f68;
extern const u64 g_unk_710164b080 __attribute__((visibility("hidden")));
extern const u64 g_unk_710164b088 __attribute__((visibility("hidden")));

struct UnkDoorOwner_l8c9b8c {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
    u8 pad_0x228[0x2a0 - 0x228];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkDoorIdHolder_l8c9b8c {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkUnitType_l8c9b8c {
    u8 pad_0x0[0x30];
    CStrId id;
};

struct UnkUnit_l8c9b8c {
    u8 pad_0x0[0x18];
    UnkUnitType_l8c9b8c* type;  // 0x18
    u8 pad_0x20[0x438 - 0x20];
    u8 link[1];  // 0x438
};

struct UnkUnitEntry_l8c9b8c {
    u8 pad_0x0[0x10];
    UnkUnit_l8c9b8c* unit;
};

struct UnkUnitTarget_l8c9b8c {
    u8 pad_0x0[0x10];
    UnkEntity_b0165* entity;
};

struct UnkUnitObject_l8c9b8c {
    u8 pad_0x0[0x70];
    s32 mode;
};

struct UnkDoorLife_l8c9b8c {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8c9b8c* owner;  // 0x30
    u8 pad_0x38[0x420 - 0x38];
    UnkDoorStateMachine_l8d0250 machine;  // 0x420
    u8 pad_0x4d0[0xc08 - 0x4d0];
    s32 field_0xc08;
    u8 pad_0xc0c[4];
    UnkTutoHandle* handle;  // 0xc10
    u8 pad_0xc18[0xc48 - 0xc18];
    bool field_0xc48;
    bool field_0xc49;
};

static inline void RequestState(UnkDoorStateMachine_l8d0250* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkDoorState_l8d0250* current = self->current;
    if (!current || current->id != id) {
        if (UnkDoorState_l8d0250* next = base::FindState(self->states, id)) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->vf_0x10(self->previous ? self->previous->id : 0x7fffffff);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = 0x7fffffff;
}

// The part fn_71005012bc finds, with what the handle points at.
struct UnkDoorPart_l8c9b8c {
    u8 pad_0x0[0x68];
    u8 field_0x68[1];
};

static inline void Link(UnkTutoHandle** slot, UnkDoorLifePart_b56* part) {
    if (*slot) {
        fn_7100565ef0(*slot, slot);
        *slot = nullptr;
    }
    *slot = reinterpret_cast<UnkTutoHandle*>(reinterpret_cast<UnkDoorPart_l8c9b8c*>(part)->field_0x68);
    fn_7100565d38(*slot, slot);
}

static inline UnkUnit2547* Registry() {
    UnkDoorRegistry_b61* registry = g_unk_71726bee10;
    if (!registry) {
        registry = static_cast<UnkDoorRegistry_b61*>(AllocateObject(4, 0x3f));
        fn_7100ddb6dc(registry);
        g_unk_71726bee10 = registry;
    }
    return reinterpret_cast<UnkUnit2547*>(registry);
}

void fn_71008c9b8c(UnkDoorLife_l8c9b8c* self) {
    fn_71008d0250(reinterpret_cast<UnkDoorLife_l8d0250*>(self));
    if (UnkDoorLifePart_b56* part = fn_71005012bc(reinterpret_cast<UnkDoorLifeOwner_b56*>(self->owner)))
        Link(&self->handle, part);

    if (self->field_0xc48 && !g_unk_71726bc570->field_0xb8) {
        self->field_0xc49 = true;
        RequestState(&self->machine, 1);
    } else {
        fn_71008ca0b8(reinterpret_cast<UnkDoorLife_b56*>(self), true);
    }

    if (fn_7100dae840(reinterpret_cast<UnkAIManagerList_A5_b69*>(g_unk_71726af0a8))) {
        if (fn_7100ddb8cc(Registry())) {
            if (void* animation = self->owner->animation)
                UnkSendAction(animation, reinterpret_cast<UnkDoorIdHolder_l8c9b8c*>(GameManagerIdTable().field_0xb10.data)->hash,
                              0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
            RequestState(&self->machine, 2);
            if (UnkCollisionContainer* collision = self->owner->collision) {
                if (auto* entry = fn_71008640a4(collision, reinterpret_cast<const CStrId*>(&g_unk_7172730f68)))
                    fn_7100d35a98(reinterpret_cast<UnkEntry*>(entry), false);
            }
        }
    }

    UnkCentralUnitList* list = fn_7100772c98();
    UnkUnitEntry_l8c9b8c** it = reinterpret_cast<UnkUnitEntry_l8c9b8c**>(list->data);
    for (UnkUnitEntry_l8c9b8c** end = it + list->count; it != end; ++it) {
        UnkUnit_l8c9b8c* unit = *it ? (*it)->unit : nullptr;
        CStrId id("PRP_CV_CentralUnitProto", true);
        if (unit && unit->type->id.data != id.data) {
            if (UnkUnitTarget_l8c9b8c* target = reinterpret_cast<UnkUnitTarget_l8c9b8c*>(
                    *fn_71003b0c4c(reinterpret_cast<UnkZiplineLink_b49*>(&unit->link)))) {
                if (UnkEntity_b0165* entity = target->entity) {
                    if (UnkUnitObject_l8c9b8c* object = static_cast<UnkUnitObject_l8c9b8c*>(fn_71007bb940(entity))) {
                        if (object->mode == 2)
                            fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &g_unk_710164b080, false);
                        else
                            fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &g_unk_710164b088, false);
                    }
                }
            }
        }
    }

    if (self->field_0xc08 == 1)
        fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &g_unk_710164b080, false);
}
