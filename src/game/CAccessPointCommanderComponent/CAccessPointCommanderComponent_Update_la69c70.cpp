// CAccessPointCommanderComponent unit (tools/tu_map.py, unit 1580): the update. Adds the frame time to the
// elapsed timer (+0xa1c), runs the base update, and on the first frame (+0x9e1) puts the player at the owner's
// anchor, sends its movement to the access state and starts the use. When the countdown (+0xa18) runs out it
// resolves the lazily resolved handle (+0x9d8), reopens the sub-area manager around the cutscene's stop, asks
// both state machines for state 1 and releases the dialog. Names and layouts are placeholders.
#include "../../game_s2/UnkSpitSend.h"
#include "../UnkSmRequest_A5_b73.h"
#include "base/UnkRefHandle.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAccessPointCommanderComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCutsceneComponent.h"
#include "game/CGrabComponent.h"
#include "game/CSamusInteractMovementState/CParams.h"
#include "game/CUsableComponent.h"
#include "game/UnkTU2615.h"
#include "reflected/CSamusInteractMovementState/CParams.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix4_b0233.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU341.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkTeleporterActor_b0233;
struct UnkTeleporterObject_b0233;
struct UnkManager;
struct UnkCommanderUsable_la69c70;
struct UnkCommanderUser_la69c70;

struct UnkUsableDialog_A6_b62;
template <u32 MachineOffset, u32 DataOffset>
struct UnkUseStation_A6_b62;
struct UnkUsable_A5_b73;
struct UnkDialogState_ovb0215;
struct UnkCutsceneComponent_b43a2;
void fn_7100a6da5c(UnkUseStation_A6_b62<0x5e8, 0x698>* self, f32 dt);
void fn_7100fb927c(UnkDialogState_ovb0215* self);
extern __attribute__((visibility("hidden"))) u64 g_unk_710164b528;
extern __attribute__((visibility("hidden"))) u64 g_unk_710164b530;

struct UnkCutscene_la69c70 {
    u8 pad_0x0[0x200];
    u8* player;  // 0x200
};
void fn_71007a93cc(UnkCutsceneComponent_b43a2* component, bool reset);

struct UnkSubArea_la69c70 {
    u8 pad_0x0[0xae0];
    bool field_0xae0;
};

static inline UnkSubArea_la69c70* SubAreaManager_la69c70() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return static_cast<UnkSubArea_la69c70*>(manager);
}

static inline void* DialogManager_la69c70() {
    void* manager = g_unk_717274ea80;
    if (!manager) {
        manager = AllocateObject(0xa0, 0x3f);
        fn_7100fb790c(manager);
        g_unk_717274ea80 = manager;
    }
    return manager;
}

struct UnkSmMoveState_la69c70 : UnkSmState_A5_b73 {
    virtual void vf_0x28();
    virtual void vf_0x30(void* params);
};

struct UnkMoveTarget_la69c70 {
    u8 pad_0x0[0x2cf8];
    UnkSmMachine_A5_b73 machine;  // 0x2cf8
};
static_assert(__builtin_offsetof(UnkMoveTarget_la69c70, machine) == 0x2cf8, "layout");

struct UnkAccessDesc_la69c70 {
    u64 a, b;
};
struct __attribute__((packed, aligned(4))) UnkTrackBlend_la69c70 {
    u64 kind;
    f32 value;
};
typedef u64 UnkU64Align4_la69c70 __attribute__((aligned(4)));

struct UnkMoveTransition_la69c70 {
    s64 id;
    UnkAccessDesc_la69c70 desc;
    UnkTrackBlend_la69c70 blend;
    u32 field_0x24;
    u32 mask;

    UnkMoveTransition_la69c70(UnkAccessDesc_la69c70 d, UnkTrackBlend_la69c70 b, u32 m)
        : id(-1), desc(d), blend(b), field_0x24(0), mask(m) {}
    UnkMoveTransition_la69c70()
        : UnkMoveTransition_la69c70(*reinterpret_cast<const UnkAccessDesc_la69c70*>(&g_unk_710164b958),
                                    *reinterpret_cast<const UnkTrackBlend_la69c70*>(&g_unk_7172769740),
                                    UnkAll_SpitSend().value) {}
};

// CSamusMovementState::CParams with the access vtable.
struct UnkAccessParams_la69c70 {
    void** vtable;
    UnkMoveTransition_la69c70 transition;  // 0x8
    u32 field_0x38;
    UnkU64Align4_la69c70 field_0x3c;
    u32 field_0x44;

    UnkAccessParams_la69c70()
        : vtable(reinterpret_cast<void**>(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10)), transition() {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = reinterpret_cast<void**>(reinterpret_cast<char*>(g_unk_7101a874c0) + 0x10);
    }
    u32 State() { return reinterpret_cast<u32 (*)(UnkAccessParams_la69c70*)>(vtable[3])(this); }
};
static_assert(sizeof(UnkAccessParams_la69c70) == 0x48, "layout");

// Hands the movement the transition: the state it names gets the parameters, then is requested.
static inline void SendParams_la69c70(UnkMoveTarget_la69c70* movement, UnkAccessParams_la69c70* params) {
    if (!fn_710009d50c(CSamusInteractMovementState::CParams::refl_GetClass(),
                       CSamusMovementState::CParams::refl_GetClass()))
        return;
    u32 id = params->State();
    UnkSmMachine_A5_b73* machine = &movement->machine;
    if (id <= 14) {
        UnkSmState_A5_b73* found;
        if (FindState_A5_b73(machine, id, found))
            static_cast<UnkSmMoveState_la69c70*>(found)->vf_0x30(params);
    }
    u32* pending = &machine->pending;
    *pending = id;
    if (!machine->busy && *pending <= 14)
        SwitchState_A5_b73<15>(machine, *pending, machine->current);
}

struct UnkCommanderOwner_la69c70 {
    u8 pad_0x0[0x260];
    void* field_0x260;
};

struct UnkCountedTarget_la69c70 : base::UnkRefCounted {
    void* object;  // 0x10
};

struct UnkCommanderUser_la69c70 {
    u8 pad_0x0[0x208];
    UnkMoveTarget_la69c70* movement;  // 0x208
    u8 pad_0x210[0x2e8 - 0x210];
    UnkTimelineComponent* timeline;  // 0x2e8
    u8 pad_0x2f0[0x3b0 - 0x2f0];
    bool field_0x3b0;
    u8 pad_0x3b1[0xf];
    bool field_0x3c0;
};

struct UnkCommanderVtable_la69c70 {
    void* pad_0x0[0x3c0 / 8];
    void (*vf_0x3c0)(UnkCommanderUsable_la69c70* self);
};

struct UnkCommanderUsable_la69c70 {
    UnkCommanderVtable_la69c70* vtable;
    u8 pad_0x8[0x28];
    UnkCommanderOwner_la69c70* owner;  // 0x30
    u8 pad_0x38[0xb0];
    WeakHandle* user;  // 0xe8
    u8 pad_0xf0[8];
    bool field_0xf8;
    u8 pad_0xf9[7];
    UnkSmMachine_A5_b73 machine;  // 0x100
    u8 pad_0x1b0[0x5e8 - 0x1b0];
    UnkSmMachine_A5_b73 machine2;  // 0x5e8
    u8 pad_0x698[0x9a8 - 0x698];
    u8 source[0x28];  // 0x9a8
    u32 state;        // 0x9d0
    u32 pad_0x9d4;
    base::UnkRefHandle handle;  // 0x9d8
    u8 pad_0x9e0;
    bool first;  // 0x9e1
    u8 pad_0x9e2[0xa18 - 0x9e2];
    f32 countdown;  // 0xa18
    f32 elapsed;    // 0xa1c
};
static_assert(__builtin_offsetof(UnkCommanderUsable_la69c70, elapsed) == 0xa1c, "layout");
static_assert(__builtin_offsetof(UnkCommanderUsable_la69c70, machine2) == 0x5e8, "layout");

static inline bool NearZero_la69c70(f32 v) {
    bool below = v + -0.001f <= 0.0f;
    bool above = v + 0.001f >= 0.0f;
    return above & below;
}

static inline bool OutsideEps_la69c70(f32 v) {
    return !(v + -0.001f <= 0.0f) | !(v + 0.001f >= 0.0f);
}

void fn_7100a69c70(UnkCommanderUsable_la69c70* self, f32 dt) {
    self->elapsed += dt;
    fn_7100a6da5c(reinterpret_cast<UnkUseStation_A6_b62<0x5e8, 0x698>*>(self), dt);
    if (self->first) {
        UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
        UnkCommanderUser_la69c70* user = reinterpret_cast<UnkCommanderUser_la69c70*>(player);
        AssignRef(&self->user, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(player)));
        UnkCommanderOwner_la69c70* owner = self->owner;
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
        if (UnkMoveTarget_la69c70* movement = user->movement) {
            UnkAccessParams_la69c70 params;
            SendParams_la69c70(movement, &params);
        }
        self->field_0xf8 = true;
        fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &g_unk_710164b528, false);
        fn_7100aa1098(reinterpret_cast<UnkUsable_A5_b73*>(self), reinterpret_cast<UnkWeakTarget*>(player));
        self->first = false;
    }
    f32 t = self->countdown;
    bool outside = OutsideEps_la69c70(t);
    if (!((t > 0.00001f) & outside))
        return;
    t -= dt;
    self->countdown = t;
    bool near = NearZero_la69c70(t);
    if (!(t < 0.001f || near))
        return;
    self->countdown = 0.0f;
    if (self->state == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(self->source);
            fn_710031d208(&self->handle, reinterpret_cast<const base::UnkRefHandle*>(&fresh));
        }
        self->state = 2;
    }
    auto* counted = static_cast<UnkCountedTarget_la69c70*>(self->handle.ptr);
    if (!counted || !counted->object)
        return;
    auto* cutscene = static_cast<UnkCutscene_la69c70*>(fn_71004067a4(counted->object));
    if (!cutscene)
        return;
    SubAreaManager_la69c70()->field_0xae0 = false;
    cutscene->player[0x505] = 0;
    fn_71007aa604(cutscene);
    fn_71007a93cc(reinterpret_cast<UnkCutsceneComponent_b43a2*>(cutscene), true);
    fn_7100eed85c(SubAreaManager_la69c70(), g_unk_717274eab0, true, true);
    SubAreaManager_la69c70()->field_0xae0 = true;
    RequestState_A5_b73<15, 5>(&self->machine2, 1);
    RequestState_A5_b73<15, 8>(&self->machine, 1);
    self->vtable->vf_0x3c0(self);
    fn_7100fb927c(reinterpret_cast<UnkDialogState_ovb0215*>(DialogManager_la69c70()));
    UnkCommanderUser_la69c70* player =
        reinterpret_cast<UnkCommanderUser_la69c70*>(fn_7100dec788(g_unk_7101d47310));
    UnkTimelineComponent* timeline = player->timeline;
    u32 mask = UnkAll_SpitSend().value;
    fn_7100a2cb7c(timeline, &g_unk_710164b530, &mask, false, -1.0f);
}
