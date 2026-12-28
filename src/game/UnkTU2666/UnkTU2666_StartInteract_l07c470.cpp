// Unit 2666 Lua binding: puts the player's movement (+0x208) into its interact state (id 12) with default
// interact params: the state takes the params, then the movement's state machine switches to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CSamusInteractMovementState/CParams.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "reflected/CSamusInteractMovementState/CParams.h"
#include "types.h"

struct lua_State;

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline ActionInsertRequest DefaultRequest_l07c470() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_l07c470 __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8) with the interact state's vtable.
struct UnkInteractParams_l07c470 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l07c470 field_0x3c;
    u32 field_0x44;

    UnkInteractParams_l07c470()
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), request(DefaultRequest_l07c470()) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = reinterpret_cast<char*>(g_unk_7101a874c0) + 0x10;
    }
};
static_assert(sizeof(UnkInteractParams_l07c470) == 0x48, "layout");

struct UnkMachine_l07c470;

struct UnkState_l07c470 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void OnEnter(s32 previous);
    virtual void OnExit(s32 next);
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void SetParams(UnkInteractParams_l07c470* params);

    UnkMachine_l07c470* machine;
    u32 id;
};

struct UnkMachine_l07c470 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkState_l07c470* previous, UnkState_l07c470* next);
    virtual void OnExited(UnkState_l07c470* current, UnkState_l07c470* next);

    void* owner;
    UnkState_l07c470* current;
    UnkState_l07c470* previous;
    u32 count;
    u32 states[0x20];  // UnkState_l07c470* entries, 4-byte aligned
    u32 pending;
    bool busy;

    UnkState_l07c470** States() { return reinterpret_cast<UnkState_l07c470**>(states); }

    // Looks up the registered state with `id`.
    bool Find(u32 id, UnkState_l07c470*& out) {
        UnkState_l07c470** p = States();
        UnkState_l07c470** end = p + count;
        while (p != end && (*p)->id != id)
            ++p;
        if (p == end)
            return false;
        out = *p;
        return out != nullptr;
    }

    void SwitchTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkState_l07c470* next;
        if (!Find(id, next))
            return;
        if (current) {
            current->OnExit(id);
            OnExited(current, next);
        }
        previous = current;
        current = next;
        next->OnEnter(previous ? previous->id : 15);
        OnEntered(previous, next);
    }

    void Request(u32 id) {
        pending = id;
        if (busy)
            return;
        SwitchTo(id);
        pending = 15;
    }
};
static_assert(__builtin_offsetof(UnkMachine_l07c470, busy) == 0xa8, "layout");

// The player's movement, seen as the one that runs the state machine.
struct UnkMovement_l07c470 {
    u8 pad_0x0[0x2cf8];
    UnkMachine_l07c470 machine;  // 0x2cf8
};

struct UnkPlayer_l07c470 {
    u8 pad_0x0[0x208];
    UnkAccessTarget_la70e48* movement;
};

// Hands the interact state (id 12) its params and requests it, if the interact params are movement params.
static inline void RequestInteract(UnkMovement_l07c470* movement, UnkInteractParams_l07c470* params) {
    if (!fn_710009d50c(CSamusInteractMovementState::CParams::refl_GetClass(), fn_71009b0304()))
        return;
    UnkState_l07c470* state;
    if (movement->machine.Find(12, state))
        state->SetParams(params);
    movement->machine.Request(12);
}

s32 fn_710107c470(lua_State* L) {
    auto* player = reinterpret_cast<UnkPlayer_l07c470*>(fn_7100dec788(g_unk_7101d47310));
    if (UnkAccessTarget_la70e48* movement = player->movement) {
        UnkInteractParams_l07c470 params;
        RequestInteract(reinterpret_cast<UnkMovement_l07c470*>(movement), &params);
    }
    return 0;
}
