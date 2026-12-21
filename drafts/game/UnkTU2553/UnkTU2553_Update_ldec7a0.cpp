// Unit 2553 (CGameManager::CTunableGameManager): steps the game manager's pending state change: while the
// sub-area manager is not in mode 2 it runs the state's transition (state 1 or 2), then clears the state and
// notifies the player's actor once. Returns the first handle's object. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CStrId;

bool fn_7100df34c8(UnkGameManager* manager, void* a, void* b, void* c, void* d, bool retry, bool offset);
void fn_7100df3984(UnkGameManager* manager, void* a, void* b, void* c, bool d, u32 e, CStrId id);
void fn_7100df4610(UnkGameManager* manager);

struct UnkSubAreaMgr_ldec7a0 {
    u8 pad_0x0[0x110];
    s32 field_0x110;
};

struct UnkActorListener_ldec7a0 {
    virtual void vf_0x0(); virtual void vf_0x8(); virtual void vf_0x10(); virtual void vf_0x18(); virtual void vf_0x20(); virtual void vf_0x28(); virtual void vf_0x30(); virtual void vf_0x38(); virtual void vf_0x40(); virtual void vf_0x48(); virtual void vf_0x50(); virtual void vf_0x58(); virtual void vf_0x60(); virtual void vf_0x68(); virtual void vf_0x70(); virtual void vf_0x78(); virtual void vf_0x80(); virtual void vf_0x88(); virtual void vf_0x90(); virtual void vf_0x98(); virtual void vf_0xa0(); virtual void vf_0xa8(); virtual void vf_0xb0(); virtual void vf_0xb8(); virtual void vf_0xc0(); virtual void vf_0xc8(); virtual void vf_0xd0(); virtual void vf_0xd8(); virtual void vf_0xe0(); virtual void vf_0xe8(); virtual void vf_0xf0(); virtual void vf_0xf8(); virtual void vf_0x100(); virtual void vf_0x108(); virtual void vf_0x110(); virtual void vf_0x118(); virtual void vf_0x120(); virtual void vf_0x128(); virtual void vf_0x130(); virtual void vf_0x138(); virtual void vf_0x140(); virtual void vf_0x148(); virtual void vf_0x150(); virtual void vf_0x158(); virtual void vf_0x160(); virtual void vf_0x168(); virtual void vf_0x170(); virtual void vf_0x178(); virtual void vf_0x180(); virtual void vf_0x188(); virtual void vf_0x190(); virtual void vf_0x198(); virtual void vf_0x1a0(); virtual void vf_0x1a8();
    virtual void vf_0x1b0(void* arg);
};

struct UnkHandleComponent_ldec7a0 {
    u8 pad_0x0[0x3a8];
    bool field_0x3a8;
};

struct UnkHandleTarget_ldec7a0 {
    u8 pad_0x0[0x1b8];
    UnkActorListener_ldec7a0* field_0x1b8;
    u8 pad_0x1c0[0x200 - 0x1c0];
    UnkHandleComponent_ldec7a0* field_0x200;
};

struct UnkHandle_ldec7a0 {
    u8 pad_0x0[0x10];
    UnkHandleTarget_ldec7a0* target;
};

struct UnkStateFlags_ldec7a0 {
    bool field_0x0;
    bool field_0x1;
    bool field_0x2;
    bool field_0x3;
};

struct UnkStateManager_ldec7a0 {
    u8 pad_0x0[0x29a0];
    UnkHandle_ldec7a0* field_0x29a0;
    u8 pad_0x29a8[0x29b8 - 0x29a8];
    UnkHandle_ldec7a0* field_0x29b8;
};

struct UnkStateBlock_ldec7a0 {
    u8 pad_0x0[0x2328];
    s32 state;  // 0x2328
    u32 field_0x232c;
    CStrId field_0x2330;
    UnkStateFlags_ldec7a0 flags;  // 0x2338
    u8 pad_0x233c[0x2340 - 0x233c];
    u8 field_0x2340[1];
};

struct UnkZero12_ldec7a0 {
    u64 lo;
    u32 hi;
};

static inline UnkHandleTarget_ldec7a0* TargetOf(UnkHandle_ldec7a0* handle) {
    return handle ? handle->target : nullptr;
}

void* fn_7100dec7a0(void* manager) {
    UnkGameManager* gm = static_cast<UnkGameManager*>(manager);
    UnkStateManager_ldec7a0* handles = static_cast<UnkStateManager_ldec7a0*>(manager);
    UnkStateBlock_ldec7a0* self = static_cast<UnkStateBlock_ldec7a0*>(manager);
    UnkSubAreaMgr_ldec7a0* sub = reinterpret_cast<UnkSubAreaMgr_ldec7a0*>(g_unk_7101d47360);
    if (!sub) {
        sub = static_cast<UnkSubAreaMgr_ldec7a0*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(sub);
        g_unk_7101d47360 = reinterpret_cast<UnkManager*>(sub);
    }
    if (sub->field_0x110 != 2) {
        switch (self->state) {
        case 1: {
            UnkZero12_ldec7a0 position = {};
            bool b1 = false;
            bool b2 = false;
            bool b3 = false;
            bool r = fn_7100df34c8(gm, &position, &b1, &b2, &b3, self->flags.field_0x2, false);
            if (UnkHandleTarget_ldec7a0* target = TargetOf(handles->field_0x29b8)) {
                UnkHandleComponent_ldec7a0* component = target->field_0x200;
                if (!(r | (component == nullptr)) && !component->field_0x3a8) {
                    if (self->flags.field_0x0 && self->field_0x2330.data == &g_string_pool->empty)
                        r = fn_7100df34c8(gm, &position, &b1, &b2, &b3, self->flags.field_0x2, true);
                }
            }
            if (!r && !self->flags.field_0x1)
                break;
            if (!self->flags.field_0x0)
                fn_7100df3984(gm, nullptr, nullptr, nullptr, false, self->field_0x232c, self->field_0x2330);
            else
                fn_7100df3984(gm, &position, &b1, &b2, b3, self->field_0x232c, self->field_0x2330);
            break;
        }
        case 2:
            if (TargetOf(handles->field_0x29b8) != TargetOf(handles->field_0x29a0) || self->flags.field_0x1)
                fn_7100df4610(gm);
            break;
        }
        self->state = 0;
        if (self->flags.field_0x3) {
            if (UnkHandleTarget_ldec7a0* target = TargetOf(handles->field_0x29b8)) {
                if (UnkActorListener_ldec7a0* listener = target->field_0x1b8) {
                    listener->vf_0x1b0(self->field_0x2340);
                    self->flags.field_0x3 = false;
                }
            }
        }
    }
    return TargetOf(handles->field_0x29b8);
}
