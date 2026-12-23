// CUsableComponent unit (tools/tu_map.py, unit 1607): starts the use: puts the player into the interact state,
// plays the use timeline on the owner and listens to it, then starts the use animation for the way the player
// faces. Names and layouts are placeholders.
#include <new>

#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CMovementComponent.h"
#include "game/CSamusInteractMovementState/CParams.h"
#include "game/CPullOffGrapplePointComponent.h"
#include "game/CTimelineComponent.h"
#include "game/CUsableComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;

extern const u64 g_unk_710164b658[];

struct UnkAccessTarget_la70e48;
void fn_710031433c(UnkAccessTarget_la70e48* target, void* params);
void fn_71009e8664(UnkAccessTarget_la70e48* movement);

struct CAbilityComponent;
void fn_7100302180(CAbilityComponent* self);

struct UnkMovement2_ovb0048;


struct UnkUsable_laa0810;
void fn_7100aa0810(UnkUsable_laa0810* self, const CStrId* prefix, CStrId* side, CStrId* animation_id);

// The default request: no action, the default time and start, no insert flags and the all-flags mask.
static inline ActionInsertRequest DefaultRequest_laa030c() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

typedef u64 UnkU64Align4_laa030c __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8) with the access vtable g_unk_7101a874c0.
struct UnkUseParams_laa030c {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_laa030c field_0x3c;
    u32 field_0x44;

    UnkUseParams_laa030c()
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), request(DefaultRequest_laa030c()) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = reinterpret_cast<char*>(g_unk_7101a874c0) + 0x10;
    }
};
static_assert(sizeof(UnkUseParams_laa030c) == 0x48, "layout");

struct UnkPlayerMode_laa030c {
    u8 pad_0x0[0x10];
    u32 id;  // 0x10
};

struct UnkPlayerModes_laa030c {
    u8 pad_0x0[0x50];
    UnkPlayerMode_laa030c* current;  // 0x50
};

struct UnkPlayer_laa030c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    UnkMovement2_ovb0048* motion;  // 0x1f0
    u8 pad_0x1f8[0x208 - 0x1f8];
    UnkAccessTarget_la70e48* movement;  // 0x208
    u8 pad_0x210[0x2b0 - 0x210];
    UnkPlayerModes_laa030c* modes;  // 0x2b0
    u8 pad_0x2b8[0x2e0 - 0x2b8];
    CAbilityComponent* ability;  // 0x2e0
};
static_assert(__builtin_offsetof(UnkPlayer_laa030c, ability) == 0x2e0, "layout");

// Room for a string id that fn_7100aa0810 fills in; it has no destructor, since its string is handed on.
union UnkStrIdSlot_laa030c {
    CStrId id;
    UnkStrIdSlot_laa030c() {}
    ~UnkStrIdSlot_laa030c() {}
};

// The string of a filled slot, released when the use has started.
struct UnkTakenId_laa030c : base::global::StrIdBase {
    explicit UnkTakenId_laa030c(StringPoolEntry* entry) : StrIdBase(BuiltOutOfLine()) { data = entry; }
    ~UnkTakenId_laa030c() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty && --data->ref_count == 0)
                StringPool_Release(pool, data);
        }
    }
};

// Whether the player's model is turned to the right.
static inline bool IsTurnedRight(UnkPlayer_laa030c* player) { return player->xform.GetAngle().y > 0.0f; }

struct UnkUsableOwner_laa030c {
    u8 pad_0x0[0x2e8];
    UnkWeakTarget* timeline;  // 0x2e8
};

struct UnkUsableAnims_laa030c {
    u8 pad_0x0[0x168];
    CStrId animation;  // 0x168
};

struct UnkUsable_laa030c;
struct UnkUsableVtable_laa030c {
    void* pad_0x0[0x1e0 / 8];
    const CStrId* (*vf_0x1e0)(UnkUsable_laa030c* self);  // the use prefix when facing right
    const CStrId* (*vf_0x1e8)(UnkUsable_laa030c* self);  // the use prefix otherwise
    void* pad_0x1f0[(0x3a0 - 0x1f0) / 8];
    void (*vf_0x3a0)(UnkUsable_laa030c* self);
};

// A listener: the object and function it calls, and the counted link to what it listens to.
struct UnkUsableListener_laa030c {
    void** vtable;
    UnkUsable_laa030c* context;            // 0x8
    void (*callback)(UnkUsable_laa030c*);  // 0x10
    UnkRefPtr track;                       // 0x18: the timeline's weak handle

    void SetCallback(UnkUsable_laa030c* object, void (*function)(UnkUsable_laa030c*)) {
        context = object;
        callback = function;
    }
    // Stops listening to the timeline the link points at, and drops the link.
    void Detach() {
        if (UnkRefObject* handle = track.ptr) {
            if (UnkWeakTarget* target = static_cast<WeakHandle*>(handle)->target)
                fn_7100a2d4d0(target, this);
            ResetRef(&track.ptr);
        }
    }
    // Listens to `timeline` instead.
    void Attach(UnkWeakTarget* timeline) {
        Detach();
        UnkWeakRef* ref = reinterpret_cast<UnkWeakRef*>(&track);
        fn_710082efe8(reinterpret_cast<UnkTimelineComponent*>(timeline), &ref->handle);
        fn_7100a2d4c8(ref->handle ? ref->handle->target : nullptr, this);
    }
};

struct UnkUsable_laa030c {
    UnkUsableVtable_laa030c* vtable;
    u8 pad_0x8[0x28];
    UnkUsableOwner_laa030c* owner;  // 0x30
    u8 pad_0x38[0xc8 - 0x38];
    bool started;  // 0xc8
    u8 pad_0xc9[0x4f8 - 0xc9];
    bool in_use;  // 0x4f8
    u8 pad_0x4f9[0x500 - 0x4f9];
    UnkUsableAnims_laa030c* anims;  // 0x500
    bool facing_right;              // 0x508
    u8 pad_0x509[0x518 - 0x509];
    UnkUsableListener_laa030c listener;  // 0x518
};
static_assert(__builtin_offsetof(UnkUsable_laa030c, listener) == 0x518, "layout");

void fn_7100aa4780(UnkUsable_laa030c* self);

// `id`, or `fallback` when `id` is empty.
static inline const CStrId* OrFallback(const CStrId* id, const CStrId* fallback) {
    return id->data == &g_string_pool->empty ? fallback : id;
}

// CLEANUP(steering): union: the ids fn_7100aa0810 fills in are read once and never released here
void fn_7100aa030c(UnkUsable_laa030c* self) {
    UnkPlayer_laa030c* player = reinterpret_cast<UnkPlayer_laa030c*>(fn_7100dec788(g_unk_7101d47310));
    if (UnkAccessTarget_la70e48* movement = player->movement) {
        fn_71009e8664(movement);
        UnkUseParams_laa030c params;
        fn_710031433c(movement, &params);
    }
    self->in_use = true;
    self->vtable->vf_0x3a0(self);
    if (player->ability)
        fn_7100302180(player->ability);

    if (UnkWeakTarget* timeline = self->owner->timeline) {
        fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), g_unk_710164b658, false);
        self->listener.SetCallback(self, fn_7100aa4780);
        self->listener.Attach(timeline);
    }

    // The use animation goes by the player's facing.
    bool aiming = player->modes && player->modes->current && player->modes->current->id == 2;
    CStrId prefix = CStrId::Empty();
    if (aiming ? IsTurnedRight(player) : fn_71010d2b08(player->motion).x > 0.0f) {
        prefix = *self->vtable->vf_0x1e0(self);
        self->facing_right = true;
    } else {
        prefix = *self->vtable->vf_0x1e8(self);
        self->facing_right = false;
    }

    UnkStrIdSlot_laa030c animation_slot;
    UnkStrIdSlot_laa030c side_slot;
    StringPoolEntry*& animation_entry = animation_slot.id.data;
    StringPoolEntry*& side_entry = side_slot.id.data;
    new (&animation_slot.id) CStrId(CStrId::Empty());
    new (&side_slot.id) CStrId(CStrId::Empty());
    fn_7100aa0810(reinterpret_cast<UnkUsable_laa0810*>(self), &prefix, &side_slot.id, &animation_slot.id);
    UnkTakenId_laa030c animation(animation_entry);
    const CStrId* use = OrFallback(&animation_slot.id, &prefix);
    const CStrId* fallback = OrFallback(&self->anims->animation, &prefix);
    UnkTakenId_laa030c side(side_entry);
    u64 key = side.data->Key();
    fn_7100aa0b04(reinterpret_cast<UnkUsableVirt_A6_b62*>(self), reinterpret_cast<u64>(use),
                  reinterpret_cast<u64>(fallback), reinterpret_cast<const u8*>(&key));
    self->started = true;
}
