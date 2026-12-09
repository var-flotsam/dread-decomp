// UnkTU1376 (CDoorLifeComponent's unit): refuses when the door is already in state 2; otherwise sends the owner's
// animation component the door's open or close id, enters state 2 and registers the door with the registry.
// Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/CAutsharpAIComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2547.h"
#include "types.h"

struct UnkDoorLife_l8d498c;
bool fn_71008d4e14(UnkDoorLife_l8d498c* self);
void fn_7100ddb6f8(UnkDoorRegistry_b61* self, UnkDoorLife_l8d498c* door);

struct UnkSmState_l8d498c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    u32 id;
};

typedef UnkSmState_l8d498c* __attribute__((aligned(4))) UnkSmStatePtr_l8d498c;

struct UnkSmMachine_l8d498c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkSmState_l8d498c* previous, UnkSmState_l8d498c* next);
    virtual void vf_0x28(UnkSmState_l8d498c* current, UnkSmState_l8d498c* next);

    u64 field_0x8;
    UnkSmState_l8d498c* current;
    UnkSmState_l8d498c* previous;
    u32 count;
    UnkSmStatePtr_l8d498c states[16];
    u32 pending;
    bool busy;

    // Asks for state `id`; entered at once unless the machine is busy.
    void Request(u32 id) {
        pending = id;
        if (busy)
            return;
        if (!current || current->id != id) {
            UnkSmState_l8d498c* found = FindStateById(states, count, id);
            if (found) {
                if (current) {
                    current->vf_0x18(id);
                    vf_0x28(current, found);
                }
                previous = current;
                current = found;
                found->vf_0x10(previous ? previous->id : 0x7fffffff);
                vf_0x20(previous, found);
            }
        }
        pending = 0x7fffffff;
    }
};

struct UnkDoorDef_l8d498c {
    u8 pad_0x0[0x128];
    bool use_registry;  // 0x128
};

struct UnkDoorOwner_l8d498c {
    u8 pad_0x0[0x1a8];
    void* field_0x1a8;
    u8 pad_0x1b0[0x220 - 0x1b0];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkDoorLife_l8d498c {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8d498c* owner;  // 0x30
    u8 pad_0x38[0x420 - 0x38];
    UnkSmMachine_l8d498c machine;  // 0x420
    u8 pad_0x4c9[0x9f8 - 0x4c9];
    UnkDoorDef_l8d498c* def;  // 0x9f8
};
static_assert(__builtin_offsetof(UnkDoorLife_l8d498c, machine.pending) == 0x4c4, "layout");

bool fn_71008d498c(UnkDoorLife_l8d498c* self, bool open, bool forced, bool always_send) {
    UnkSmState_l8d498c* current = self->machine.current;
    if (current && current->id == 2)
        return false;
    if (!forced && !fn_71008d4e14(self))
        return false;

    UnkDoorOwner_l8d498c* owner = self->owner;
    UnkAnimationComponent* animation = owner->animation;
    if (animation && (always_send || !owner->field_0x1a8)) {
        const u64 kind = 0xf4061ff25a2163d6;
        switch (open) {
            // Declared before the first case label: no lifetime markers, so each keeps a slot of its own.
            base::reflection::UnkReflTypeIdArg open_mode, open_mask;
            base::reflection::UnkReflTypeIdArg close_mode, close_mask;
        case true: {
            u64 id = GameManagerIdTable().field_0xb10.data->Key();
            open_mode.id = 0;
            open_mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, id, kind, &open_mode, &g_action_blend_time_default, &g_anim_time_ref_start,
                                                  &open_mask);
            break;
        }
        default: {
            u64 id = GameManagerIdTable().field_0xb08.data->Key();
            close_mode.id = 0;
            close_mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, id, kind, &close_mode, &g_action_blend_time_default, &g_anim_time_ref_start,
                                                  &close_mask);
            break;
        }
        }
    }

    self->machine.Request(2);
    if (self->def->use_registry) {
        UnkDoorRegistry_b61* reg = g_unk_71726bee10;
        if (!reg) {
            reg = static_cast<UnkDoorRegistry_b61*>(AllocateObject(4, 0x3f));
            fn_7100ddb6dc(reg);
            g_unk_71726bee10 = reg;
        }
        fn_7100ddb6f8(reg, self);
    }
    return true;
}
