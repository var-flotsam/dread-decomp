// CMapAcquisitionComponent's unit: the map station's start step with its user. Places the user at the
// owner's anchor, keeps a weak handle to it (+0xe8), hands the user's movement the access params, starts the
// use (fn_7100aa0b04) and requests state 6 from the state machine at +0x100. Names and layouts are placeholders.
#include "../../game_s2/UnkSpitSend.h"
#include "../UnkSmRequest_A5_b73.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CGrabComponent.h"
#include "game/CSamusInteractMovementState/CParams.h"
#include "game/CUsableComponent.h"
#include "game/UnkMatrix4_b0233.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CSamusInteractMovementState/CParams.h"
#include "types.h"

extern const u8 g_unk_710164b590[] __attribute__((visibility("hidden")));

struct UnkTeleporterActor_b0233;
struct UnkTeleporterObject_b0233;

struct UnkSmMoveState_la870ec : UnkSmState_A5_b73 {
    virtual void vf_0x28();
    virtual void vf_0x30(void* params);
};

struct UnkMoveTarget_la870ec {
    u8 pad_0x0[0x2cf8];
    UnkSmMachine_A5_b73 machine;  // 0x2cf8
};
static_assert(__builtin_offsetof(UnkMoveTarget_la870ec, machine) == 0x2cf8, "layout");

struct UnkAccessDesc_la870ec {
    u64 a, b;
};
struct __attribute__((packed, aligned(4))) UnkTrackBlend_la870ec {
    u64 kind;
    f32 value;
};
typedef u64 UnkU64Align4_la870ec __attribute__((aligned(4)));

struct UnkMoveTransition_la870ec {
    s64 id;
    UnkAccessDesc_la870ec desc;
    UnkTrackBlend_la870ec blend;
    u32 field_0x24;
    u32 mask;

    UnkMoveTransition_la870ec(UnkAccessDesc_la870ec d, UnkTrackBlend_la870ec b, u32 m)
        : id(-1), desc(d), blend(b), field_0x24(0), mask(m) {}
    UnkMoveTransition_la870ec()
        : UnkMoveTransition_la870ec(*reinterpret_cast<const UnkAccessDesc_la870ec*>(&g_unk_710164b958),
                                    *reinterpret_cast<const UnkTrackBlend_la870ec*>(&g_unk_7172769740),
                                    UnkAll_SpitSend().value) {}
};

struct UnkAccessParams_la870ec {
    void** vtable;
    UnkMoveTransition_la870ec transition;  // 0x8
    u32 field_0x38;
    UnkU64Align4_la870ec field_0x3c;
    u32 field_0x44;

    UnkAccessParams_la870ec()
        : vtable(reinterpret_cast<void**>(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10)), transition() {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = reinterpret_cast<void**>(reinterpret_cast<char*>(g_unk_7101a874c0) + 0x10);
    }
    u32 State() { return reinterpret_cast<u32 (*)(UnkAccessParams_la870ec*)>(vtable[3])(this); }
};
static_assert(sizeof(UnkAccessParams_la870ec) == 0x48, "layout");

static inline void SendParams_la870ec(UnkMoveTarget_la870ec* movement, UnkAccessParams_la870ec* params) {
    if (!fn_710009d50c(CSamusInteractMovementState::CParams::refl_GetClass(),
                       CSamusMovementState::CParams::refl_GetClass()))
        return;
    u32 id = params->State();
    UnkSmMachine_A5_b73* machine = &movement->machine;
    if (id <= 14) {
        UnkSmState_A5_b73* found;
        if (FindState_A5_b73(machine, id, found))
            static_cast<UnkSmMoveState_la870ec*>(found)->vf_0x30(params);
    }
    u32* pending = &machine->pending;
    *pending = id;
    if (!machine->busy && *pending <= 14)
        SwitchState_A5_b73<15>(machine, *pending, machine->current);
}

struct UnkMapOwner_la870ec {
    u8 pad_0x0[0x260];
    void* field_0x260;
};

struct UnkMapUser_la870ec {
    u8 pad_0x0[0x208];
    UnkMoveTarget_la870ec* movement;  // 0x208
    u8 pad_0x210[0x3b0 - 0x210];
    bool field_0x3b0;
    u8 pad_0x3b1[0xf];
    bool field_0x3c0;
};

struct UnkMap_la870ec {
    u8 pad_0x0[0x30];
    UnkMapOwner_la870ec* owner;  // 0x30
    u8 pad_0x38[0xe8 - 0x38];
    WeakHandle* user;  // 0xe8
    u8 pad_0xf0[0x100 - 0xf0];
    UnkSmMachine_A5_b73 machine;  // 0x100
    u8 pad_0x1b0[0x7b9 - 0x1b0];
    bool field_0x7b9;
};
static_assert(__builtin_offsetof(UnkMap_la870ec, machine) == 0x100, "layout");

bool fn_7100a870ec(UnkMap_la870ec* self, UnkMapUser_la870ec* user) {
    if (!user)
        return false;
    UnkMapOwner_la870ec* owner = self->owner;
    if (void* component = owner->field_0x260) {
        UnkMatrix4_b0233 matrix;
        __builtin_memset(&matrix, 0, sizeof(matrix));
        matrix.m[15] = 1.0f;
        matrix.m[10] = 1.0f;
        matrix.m[5] = 1.0f;
        matrix.m[0] = 1.0f;
        fn_710113cb74(component, reinterpret_cast<UnkTeleporterActor_b0233*>(owner), nullptr, &matrix);
        fn_7100233f84(reinterpret_cast<UnkTeleporterObject_b0233*>(user), &matrix, true);
        user->field_0x3c0 = true;
        user->field_0x3b0 = true;
    }
    AssignRef(&self->user, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(user)));
    if (UnkMoveTarget_la870ec* movement = user->movement) {
        UnkAccessParams_la870ec params;
        SendParams_la870ec(movement, &params);
    }
    self->field_0x7b9 = true;
    u64 a = fn_7100aa1f50(reinterpret_cast<UnkShipRecharge_A5_b73*>(self), 6);
    u64 b = fn_7100aa1888(reinterpret_cast<UnkShipRecharge_A5_b73*>(self), 6);
    fn_7100aa0b04(reinterpret_cast<UnkUsableVirt_A6_b62*>(self), a, b, g_unk_710164b590);
    RequestState_A5_b73<15, 8>(&self->machine, 6);
    return true;
}
