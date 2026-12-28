// UnkTU1376 (CDoorLifeComponent's unit): the door's per-frame update. It resets the shield colours once, runs
// the flash countdown and, once the player leaves the door, hands control back.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CCharClassLightingComponent.h"
#include "game/CInputComponent.h"
#include "game/CScenario.h"
#include "game/UnkDoorStateMachine_l8d0250.h"
#include "game/UnkGameManager.h"
#include "game/UnkSlots.h"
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

struct UnkDoorGfx_l8d7cd4 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;
};

struct UnkDoorHolder_l8d7cd4 {
    u8 pad_0x0[0x50];
    UnkDoorGfx_l8d7cd4* gfx;
};

struct UnkDoorOwner_l8d7cd4 {
    u8 pad_0x0[0x30];
    u8 field_0x30[0x228 - 0x30];
    UnkDoorHolder_l8d7cd4* holder;  // 0x228
};

struct UnkDoorDef_l8d7cd4 {
    u8 pad_0x0[0x130];
    base::math::UnkVector4D light;
};

struct UnkDoorValue_l8d7cd4 {
    CStrId name;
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
    UnkDoorStateMachine_l8d0250 machine;  // 0x420
    u8 pad_0x4d0[0x624 - 0x4d0];
    f32 timer;  // 0x624
    bool field_0x628;
    u8 pad_0x629[0x670 - 0x629];
    UnkDoorValue_l8d7cd4* values;  // 0x670
    u64* keys;
    u32 count;
    u8 pad_0x684[0x6ad - 0x684];
    bool field_0x6ad;
    bool initialized;  // 0x6ae
    u8 pad_0x6af[0x6e8 - 0x6af];
    CColor4F colours[3];  // 0x6e8
    u8 pad_0x718[0x9f8 - 0x718];
    UnkDoorDef_l8d7cd4* def;  // 0x9f8
    u8 pad_0xa00[0xa10 - 0xa00];
    u32 slot;  // 0xa10
    u8 pad_0xa14[0xaf8 - 0xa14];
    u8 timer_0xaf8[8];

    UnkDoorValue_l8d7cd4* Find(const UnkProperty& property) {
        u64 index = 0;
        u32 n = count;
        if (n) {
            u64* k = keys;
            u64 key = (u64)property.name.data;
            for (; index != n; ++index) {
                if (k[index] == key)
                    break;
            }
        }
        return &values[index];
    }
};
static_assert(__builtin_offsetof(UnkDoorLife_l8d7cd4, machine) == 0x420, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d7cd4, colours) == 0x6e8, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d7cd4, slot) == 0xa10, "layout");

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

static inline void SetSlotColour(UnkDoorGfx_l8d7cd4* gfx, u32 slot, u32 kind, const CColor4F& colour) {
    fn_71001c2764(gfx->slots, slot, kind, reinterpret_cast<const base::math::CVector4D*>(&colour), 1, true);
}

static inline void FadeSlotColour(UnkDoorGfx_l8d7cd4* gfx, u32 slot, u32 kind, CColor4F& colour) {
    fn_71001c2ec0(gfx->slots, slot, kind, reinterpret_cast<base::math::CVector4D*>(&colour), 0.37800002f, 1);
}

void fn_71008d7cd4(UnkDoorLife_l8d7cd4* self, f32 dt) {
    if (!self->initialized) {
        self->initialized = true;
        const CColor4F* defaults = reinterpret_cast<const CColor4F*>(&g_unk_71727313d4);
        UnkDoorHolder_l8d7cd4* holder = self->owner->holder;
        UnkDoorGfx_l8d7cd4* gfx;
        if (holder && (gfx = holder->gfx) && self->slot != 0xffffffff) {
            SetSlotColour(gfx, self->slot, 0, defaults[0]);
            SetSlotColour(gfx, self->slot, 1, defaults[1]);
            SetSlotColour(gfx, self->slot, 3, defaults[2]);
        }
        self->colours[0] = defaults[0];
        self->colours[1] = defaults[1];
        self->colours[2] = defaults[2];
    }
    if (self->timer > 0.0f) {
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            UnkGameManager* manager = g_unk_7101d47310;
            bool enabled = false;
            CBlackboard* blackboard = &manager->field_0x968;
            CBlackboard::CSection* section = fn_71010472e0(blackboard, fn_71011a2fbc(manager->field_0x608));
            if (section)
                fn_710006d11c(section, &self->Find(g_unk_71727310c0)->name, &enabled);
            if (enabled && (self->field_0x418 || fn_710002fb70(self->timer_0xaf8)))
                RequestState(&self->machine, 1);
            else
                RequestState(&self->machine, 2);
        } else if (self->timer <= 0.37800002f && !self->field_0x628) {
            UnkDoorHolder_l8d7cd4* holder = self->owner->holder;
            if (holder) {
                if (UnkDoorGfx_l8d7cd4* gfx = holder->gfx) {
                    if (self->slot != 0xffffffff) {
                        FadeSlotColour(gfx, self->slot, 0, g_unk_71727313a4.colours[0]);
                        FadeSlotColour(gfx, self->slot, 1, g_unk_71727313a4.colours[1]);
                        FadeSlotColour(gfx, self->slot, 3, g_unk_71727313a4.colours[2]);
                    }
                    if (UnkLightingComponent2* light = reinterpret_cast<UnkLightingComponent2*>(fn_71008d5d2c(self->owner))) {
                        base::math::UnkVector4D colour = self->def->light;
                        fn_71008e7e98(light, &g_unk_710164b098, &colour, 0.0f);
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
                    fn_7100872460(player->input, false, false, self->owner->field_0x30);
                    fn_71010db850(movement, self->owner->field_0x30);
                }
            }
        }
    }
}
