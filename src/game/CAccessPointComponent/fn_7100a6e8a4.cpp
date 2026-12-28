// CAccessPointComponent's unit (tools/tu_map.py unit 1581): the access point's start step with its user.
// Places the user at the owner's anchor (as the teleporter does), keeps a weak handle to it (+0xe8), asks
// the user's movement for the access-point movement state, starts the use (fn_7100aa0b04) and requests
// state 6 from the state machine at +0x100 ("none" 8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "../UnkSmRequest_A5_b73.h"
#include "game/CAbilityGhostAura.h"
#include "game/CGrabComponent.h"
#include "game/CUsableComponent.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkMatrix4_b0233.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "game/UnkUsableKeys.h"
#include "game/CSamusInteractMovementState/CParams.h"
#include "types.h"

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline ActionInsertRequest DefaultRequest_l9968ec() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_ovb0004 __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), given the vtable of the state it asks for.
struct UnkLeaveParams_l9968ec {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_ovb0004 field_0x3c;
    u32 field_0x44;

    explicit UnkLeaveParams_l9968ec(void* state_vtable)
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), request(DefaultRequest_l9968ec()) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = state_vtable;
    }
};
static_assert(sizeof(UnkLeaveParams_l9968ec) == 0x48, "layout");

struct UnkTeleporterActor_b0233;
struct UnkTeleporterObject_b0233;

struct UnkApMovement_la6e8a4;
// The access point's movement state (its vtable).

struct UnkApUser_la6e8a4 {
    u8 pad_0x0[0x208];
    UnkApMovement_la6e8a4* movement;  // 0x208
    u8 pad_0x210[0x3b0 - 0x210];
    bool field_0x3b0;
    u8 pad_0x3b1[0xf];
    bool field_0x3c0;
};

struct UnkApOwner_la6e8a4 {
    u8 pad_0x0[0x260];
    void* field_0x260;
};

struct UnkAp_la6e8a4 {
    u8 pad_0x0[0x30];
    UnkApOwner_la6e8a4* owner;  // 0x30
    u8 pad_0x38[0xe8 - 0x38];
    WeakHandle* user;  // 0xe8
    u8 pad_0xf0[0x100 - 0xf0];
    UnkSmMachine_A5_b73 machine;  // 0x100
};
static_assert(__builtin_offsetof(UnkAp_la6e8a4, machine) == 0x100, "layout");

bool fn_7100a6e8a4(UnkAp_la6e8a4* self, UnkApUser_la6e8a4* user, const char* const*) {
    if (!user)
        return false;
    UnkApOwner_la6e8a4* owner = self->owner;
    if (void* component = owner->field_0x260) {
        UnkMatrix4_b0233 matrix;
        matrix = {};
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
    if (UnkApMovement_la6e8a4* movement = user->movement) {
        UnkLeaveParams_l9968ec params(reinterpret_cast<char*>(&g_unk_7101a874c0[2]));  // the vtable, past its two header words
        fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(movement), &params);
    }
    u64 a = fn_7100aa1f50(reinterpret_cast<UnkShipRecharge_A5_b73*>(self), 6);
    u64 b = fn_7100aa1888(reinterpret_cast<UnkShipRecharge_A5_b73*>(self), 6);
    fn_7100aa0b04(reinterpret_cast<UnkUsableVirt_A6_b62*>(self), a, b, g_unk_710164b540);
    RequestState_A5_b73<15, 8>(&self->machine, 6);
    return true;
}
