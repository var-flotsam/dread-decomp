// UnkTU1376 (CDoorLifeComponent's unit): the door's per-frame update. The first frame resets the door's slot
// colours; while its countdown runs it flashes the slot colours, and when it ends it reads a blackboard flag to
// pick the door's next state. Then, once the player leaves the door's range, it hands control back to the player.
// Names and layouts are placeholders.
#include "base/color/CColor4F.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CCharClassLightingComponent.h"
#include "game/CInputComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkSlots.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkStruct_71727313a4.h"
#include "game/UnkStruct_71727313d4.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU253.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU39.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CStrId;

extern u64 g_unk_710164b098 __attribute__((visibility("hidden")));

struct UnkDoorState_l8d7cd4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

// The states are only 4-aligned after the count.
typedef UnkDoorState_l8d7cd4* __attribute__((aligned(4))) UnkDoorStatePtr_l8d7cd4;

struct UnkDoorMachine_l8d7cd4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkDoorState_l8d7cd4* previous, UnkDoorState_l8d7cd4* next);  // after entering
    virtual void vf_0x28(UnkDoorState_l8d7cd4* current, UnkDoorState_l8d7cd4* next);   // after leaving

    u64 field_0x8;
    UnkDoorState_l8d7cd4* current;
    UnkDoorState_l8d7cd4* previous;
    u32 count;
    UnkDoorStatePtr_l8d7cd4 states[16];
    s32 pending;
    bool busy;
};

struct UnkDoorGfx_l8d7cd4 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;
};

struct UnkDoorHolder_l8d7cd4 {
    u8 pad_0x0[0x50];
    UnkDoorGfx_l8d7cd4* gfx;
};

struct UnkDoorOwner_l8d7cd4 {
    u8 pad_0x0[0x228];
    UnkDoorHolder_l8d7cd4* holder;
};

struct UnkDoorDef_l8d7cd4 {
    u8 pad_0x0[0x130];
    base::math::UnkVector4D light;
};

struct UnkDoorValue_l8d7cd4 {
    CStrId id;
    u64 field_0x8;
};

struct UnkDoorPlayer_l8d7cd4 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;
    u8 pad_0x1e0[0x200 - 0x1e0];
    UnkForcedMovementTarget_A5_b68* movement;
};

struct UnkDoorLife_l8d7cd4 {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8d7cd4* owner;  // 0x30
    u8 pad_0x38[0x418 - 0x38];
    bool field_0x418;
    u8 pad_0x419[0x420 - 0x419];
    UnkDoorMachine_l8d7cd4 machine;  // 0x420
    u8 pad_0x4d0[0x624 - 0x4d0];
    f32 timer;  // 0x624
    bool field_0x628;
    u8 pad_0x629[0x670 - 0x629];
    UnkDoorValue_l8d7cd4* values;
    u64* keys;
    u32 count;
    u8 pad_0x684[0x6ad - 0x684];
    bool field_0x6ad;
    bool field_0x6ae;
    u8 pad_0x6af[0x6e8 - 0x6af];
    CColor4F field_0x6e8;
    CColor4F field_0x6f8;
    CColor4F field_0x708;
    u8 pad_0x718[0x9f8 - 0x718];
    UnkDoorDef_l8d7cd4* def;  // 0x9f8
    u8 pad_0xa00[0xa10 - 0xa00];
    u32 field_0xa10;
    u8 pad_0xa14[0xaf8 - 0xa14];
    u8 field_0xaf8[8];
};
static_assert(__builtin_offsetof(UnkDoorLife_l8d7cd4, machine) == 0x420, "layout");
static_assert(__builtin_offsetof(UnkDoorMachine_l8d7cd4, pending) == 0xa4, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d7cd4, field_0xa10) == 0xa10, "layout");

static inline UnkDoorState_l8d7cd4* FindState(UnkDoorMachine_l8d7cd4* self, s32 id) {
    return FindStateById(self->states, self->count, id);
}

static inline void RequestState(UnkDoorMachine_l8d7cd4* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkDoorState_l8d7cd4* current = self->current;
    if (!current || current->id != id) {
        if (UnkDoorState_l8d7cd4* next = FindState(self, id)) {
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

void fn_71008d7cd4(UnkDoorLife_l8d7cd4* self, f32 dt) {
    if (!self->field_0x6ae) {
        self->field_0x6ae = true;
        const CColor4F* defaults = reinterpret_cast<const CColor4F*>(&g_unk_71727313d4);
        UnkDoorHolder_l8d7cd4* holder = self->owner->holder;
        if (holder && holder->gfx && self->field_0xa10 != 0xffffffff) {
            fn_71001c2764(holder->gfx->slots, self->field_0xa10, 0, reinterpret_cast<const base::math::CVector4D*>(&defaults[0]), 1, true);
            fn_71001c2764(holder->gfx->slots, self->field_0xa10, 1, reinterpret_cast<const base::math::CVector4D*>(&defaults[1]), 1, true);
            fn_71001c2764(holder->gfx->slots, self->field_0xa10, 3, reinterpret_cast<const base::math::CVector4D*>(&defaults[2]), 1, true);
        }
        self->field_0x6e8 = defaults[0];
        self->field_0x6f8 = defaults[1];
        self->field_0x708 = defaults[2];
    }
    if (self->timer > 0.0f) {
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            UnkGameManager* manager = g_unk_7101d47310;
            bool enabled = false;
            CStrId section_id = fn_71011a2fbc(manager->field_0x608);
            CBlackboard::CSection* section = fn_71010472e0(&manager->field_0x968, section_id);
            section_id.Reset();
            if (section) {
                u64 index = 0;
                u32 count = self->count;
                if (count) {
                    u64 key = (u64)g_unk_71727310c0.name.data;
                    for (; index != count; ++index) {
                        if (self->keys[index] == key)
                            break;
                    }
                }
                fn_710006d11c(section, &self->values[index].id, &enabled);
            }
            if (enabled && (self->field_0x418 || fn_710002fb70(self->field_0xaf8)))
                RequestState(&self->machine, 1);
            else
                RequestState(&self->machine, 2);
        } else if (self->timer <= 0.37800002f && !self->field_0x628) {
            UnkDoorHolder_l8d7cd4* holder = self->owner->holder;
            if (holder) {
                if (UnkDoorGfx_l8d7cd4* gfx = holder->gfx) {
                    if (self->field_0xa10 != 0xffffffff) {
                        fn_71001c2ec0(gfx->slots, self->field_0xa10, 0, reinterpret_cast<base::math::CVector4D*>(&g_unk_71727313a4.colours[0]), 1, 0.37800002f);
                        fn_71001c2ec0(gfx->slots, self->field_0xa10, 1, reinterpret_cast<base::math::CVector4D*>(&g_unk_71727313a4.colours[1]), 1, 0.37800002f);
                        fn_71001c2ec0(gfx->slots, self->field_0xa10, 3, reinterpret_cast<base::math::CVector4D*>(&g_unk_71727313a4.colours[2]), 1, 0.37800002f);
                    }
                    if (UnkLightingComponent2* light = reinterpret_cast<UnkLightingComponent2*>(fn_71008d5d2c(self->owner))) {
                        base::math::UnkVector4D v = self->def->light;
                        fn_71008e7e98(light, &g_unk_710164b098, &v, 0.0f);
                    }
                    self->field_0x628 = true;
                }
            }
        }
    }
    if (self->field_0x6ad && IsPlayerOutsideDoorBounds(reinterpret_cast<UnkDoorLife*>(self))) {
        self->field_0x6ad = false;
        if (UnkDoorPlayer_l8d7cd4* player = reinterpret_cast<UnkDoorPlayer_l8d7cd4*>(fn_7100dec788(g_unk_7101d47310))) {
            if (player->input) {
                if (UnkForcedMovementTarget_A5_b68* movement = player->movement) {
                    void* position = reinterpret_cast<u8*>(self->owner) + 0x30;
                    fn_7100872460(player->input, false, false, position);
                    fn_71010db850(movement, position);
                }
            }
        }
    }
}
