// CDoorCentralUnitLifeComponent's start: links the +0xc10 handle to the owner's part, opens the shield state
// machine request, sends the animation request and requests state 2 when the registries say so, then
// walks the central unit list. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CDroppableLifeComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCentralUnitList.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkModeFlags.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU2547.h"
#include "game/UnkTU794.h"
#include "game/UnkTU811.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkTutoHandle;
void fn_7100565d38(UnkTutoHandle* handle, UnkTutoHandle** slot);
void fn_71008d0250(void* self);
void fn_71008ca0b8(void* self, bool closed);
bool fn_7100dae840(UnkEmmyRegistry_b55* registry);
bool fn_7100ddb8cc(UnkDoorRegistry_b61* registry);
void* AllocateObject(u64 size, u32 flags);

struct UnkSmState_l8c9b8c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

typedef UnkSmState_l8c9b8c* __attribute__((aligned(4))) UnkSmStatePtr_l8c9b8c;

struct UnkSmMachine_l8c9b8c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkSmState_l8c9b8c* previous, UnkSmState_l8c9b8c* next);
    virtual void vf_0x28(UnkSmState_l8c9b8c* current, UnkSmState_l8c9b8c* next);
    u64 field_0x8;
    UnkSmState_l8c9b8c* current;
    UnkSmState_l8c9b8c* previous;
    u32 count;
    UnkSmStatePtr_l8c9b8c states[16];
    s32 pending;
    bool busy;
};

static inline void RequestState(UnkSmMachine_l8c9b8c* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkSmState_l8c9b8c* current = self->current;
    if (!current || current->id != id) {
        if (UnkSmState_l8c9b8c* next = FindStateById(self->states, self->count, id)) {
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

struct UnkDoorOwner_l8c9b8c {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
    u8 pad_0x228[0x2a0 - 0x228];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkUnitType_l8c9b8c {
    u8 pad_0x0[0x30];
    u64 id;
};

struct UnkUnitEntity_l8c9b8c {
    u8 pad_0x0[0x10];
    UnkEntity_b0165* entity;
};

struct UnkUnitObject_l8c9b8c {
    u8 pad_0x0[0x70];
    s32 mode;
};

struct UnkUnit_l8c9b8c {
    u8 pad_0x0[0x10];
    UnkUnitEntity_l8c9b8c* field_0x10;
    UnkUnitType_l8c9b8c* type;  // 0x18
    u8 pad_0x20[0x438 - 0x20];
    u8 link[1];
};

struct UnkDoorLife_l8c9b8c {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8c9b8c* owner;
    u8 pad_0x38[0x420 - 0x38];
    UnkSmMachine_l8c9b8c machine;
    u8 pad_0x4d0[0xc08 - 0x4d0];
    s32 field_0xc08;
    u8 pad_0xc0c[4];
    UnkTutoHandle* handle;
    u8 pad_0xc18[0xc48 - 0xc18];
    bool field_0xc48;
    bool field_0xc49;
};

extern base::global::CStrId g_unk_7172730f68;
extern const u64 g_unk_710164b080 __attribute__((visibility("hidden")));
extern const u64 g_unk_710164b088 __attribute__((visibility("hidden")));

void fn_71008c9b8c(UnkDoorLife_l8c9b8c* self) {
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
    fn_71008d0250(self);
    if (UnkDoorLifePart_b56* part = fn_71005012bc(reinterpret_cast<UnkDoorLifeOwner_b56*>(self->owner))) {
        if (self->handle) {
            fn_7100565ef0(self->handle, &self->handle);
            self->handle = nullptr;
        }
        self->handle = reinterpret_cast<UnkTutoHandle*>(reinterpret_cast<char*>(part) + 0x68);
        fn_7100565d38(self->handle, &self->handle);
    }
    if (self->field_0xc48 && !g_unk_71726bc570->field_0xb8) {
        self->field_0xc49 = true;
        RequestState(&self->machine, 1);
    }
    fn_71008ca0b8(self, true);
    if (fn_7100dae840(g_unk_71726af0a8)) {
        if (!g_unk_71726bee10) {
            UnkDoorRegistry_b61* created = static_cast<UnkDoorRegistry_b61*>(AllocateObject(4, 0x3f));
            fn_7100ddb6dc(created);
            g_unk_71726bee10 = created;
        }
        if (fn_7100ddb8cc(g_unk_71726bee10)) {
            if (void* animation = self->owner->animation) {
                u64 hash = GameManagerIdTable().field_0xb10.data->Key();
                mode.id = 0;
                mask.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                                      &g_anim_time_ref_start, &mask);
            }
            RequestState(&self->machine, 2);
            if (self->owner->collision) {
                if (auto* entry = fn_71008640a4(self->owner->collision, &g_unk_7172730f68))
                    fn_7100d35a98(reinterpret_cast<UnkEntry*>(entry), false);
            }
        }
    }
    UnkCentralUnitList* list = fn_7100772c98();
    for (u32 i = 0; i < list->count; ++i) {
        UnkUnitEntity_l8c9b8c* wrapper = reinterpret_cast<UnkUnitEntity_l8c9b8c*>(list->data[i]);
        UnkUnit_l8c9b8c* unit = wrapper ? reinterpret_cast<UnkUnit_l8c9b8c*>(wrapper->entity) : nullptr;
        CStrId id("PRP_CV_CentralUnitProto", true);
        if (unit && unit->type->id != reinterpret_cast<u64>(id.data)) {
            UnkZiplineLinkTarget_b49** slot = fn_71003b0c4c(reinterpret_cast<UnkZiplineLink_b49*>(&unit->link));
            if (UnkUnitEntity_l8c9b8c* target = reinterpret_cast<UnkUnitEntity_l8c9b8c*>(*slot)) {
                if (UnkEntity_b0165* entity = target->entity) {
                    if (UnkUnitObject_l8c9b8c* object = static_cast<UnkUnitObject_l8c9b8c*>(fn_71007bb940(entity)))
                        fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner),
                                      object->mode == 2 ? &g_unk_710164b080 : &g_unk_710164b088, false);
                }
            }
        }
    }
    if (self->field_0xc08 == 1)
        fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &g_unk_710164b080, false);
}
