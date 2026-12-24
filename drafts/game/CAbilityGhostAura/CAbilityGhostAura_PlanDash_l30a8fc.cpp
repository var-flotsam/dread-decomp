// CAbilityGhostAura's unit: plans the dash and starts it. Picks the side, records the trail the dash follows, lets go
// of the grapple beam, moves the trail's end onto an edge to hang from or a magnet surface when the movement finds
// one there, and starts the dash; under water without the gravity suit it only arms the retry delay.
// Names and layouts are placeholders.
#include <math.h>
#include <new>

#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbility.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CGrappleBeamComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CPlayerInfo.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/CSpecialEnergyComponent.h"
#include "game/UnkAirRequest_B71a6.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CGrappleBeamGun.h"
#include "types.h"

using base::math::CVector2D;
using base::math::Vector3;

struct UnkAirState_l989278;
struct UnkDash_l30c7a8;
struct UnkGhostAuraEntry_b0040;
struct UnkGhostAura_l30ba88;
struct UnkGhostAura_l30c1c0;
struct UnkGloveState_l9a9784;
struct UnkGrappleComponent;

// One recorded position, with the distance walked when it was recorded.
struct UnkGhostAuraTrailPoint_l308a90 {
    base::math::Vector3 pos;
    f32 walked;
    bool field_0x10;
    bool field_0x11;

    UnkGhostAuraTrailPoint_l308a90(const base::math::Vector3& pos, f32 walked, bool flag)
        : pos(pos), walked(walked), field_0x10(flag), field_0x11(false) {}
};

using UnkGhostAuraTrail_l308a90 = base::global::CRntVector<UnkGhostAuraTrailPoint_l308a90>;

f32 fn_7100f0e4cc(char* p0);
void fn_7100314c88(base::global::CRntVector<UnkGhostAuraEntry_b0040>* self, u32 n);
void fn_710030c1c0(UnkGhostAura_l30c1c0* self, s32* side, base::math::Vector3* out);
void fn_710030c340(UnkSelf_710030c0c0* self, u32 a1, void* a2, f32 f, void* a3, UnkGhostAuraTrail_l308a90* trail);
void fn_710030c7a8(UnkDash_l30c7a8* self);
bool fn_710081b434(UnkGrappleComponent* self);
bool fn_710098abc0(UnkAirState_l989278* self, const UnkAirWords_B71a6* words, UnkAirRequest_B71a6* req, bool a,
                   bool b);
bool fn_710098afac(UnkGloveState_l9a9784* state, void* a, void* b, void* c);

extern void* g_unk_7101a22c88[];
extern const CVector2D g_unk_7101648dac __attribute__((visibility("hidden")));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkMoveParams_l30a8fc {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 mode;                     // 0x38
    Vector3 speed;                // 0x3c

    explicit UnkMoveParams_l30a8fc(void* derived_vtable)
        : vtable(&g_unk_7101a22cb8[2]),
          request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                  base::global::timeline::AllLayers().bits),
          mode(3),
          speed(0.0f, 0.0f, 0.0f) {
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkMoveParams_l30a8fc) == 0x48, "layout");

// CSamusHangMovementState::CParams (vtable g_unk_7101a22c88).
struct UnkHangParams_l30a8fc : UnkMoveParams_l30a8fc {
    Vector3 position;  // 0x48
    Vector3 field_0x54;
    Vector3 field_0x60;
    void* field_0x70;
    Vector3 field_0x78;
    UnkSegment2D segment;  // 0x84
    u32 field_0x9c;

    UnkHangParams_l30a8fc()
        : UnkMoveParams_l30a8fc(&g_unk_7101a22c88[2]),
          position(0.0f, 0.0f, 0.0f),
          field_0x54(0.0f, 0.0f, 0.0f),
          field_0x60(0.0f, 0.0f, 0.0f),
          field_0x70(nullptr),
          field_0x78(0.0f, 0.0f, 0.0f),
          segment(g_unk_7101648dac, g_unk_7101648dac) {
        segment.field_0x14 = 0xffffffff;
        field_0x9c = 0xffffffff;
    }
};
static_assert(sizeof(UnkHangParams_l30a8fc) == 0xa0, "layout");

struct UnkGhostAuraTunables_l30a8fc {
    u8 pad_0x0[0x5c];
    s32 field_0x5c;
    u8 pad_0x60[0x38];
    f32 retry_delay;  // 0x98
};

struct UnkEnergyTunables_l30a8fc {
    u8 pad_0x0[0x2c];
    f32 recharge_delay;  // 0x2c
};

struct UnkAuraPose_l30a8fc {
    u8 pad_0x0[0x10];
    s32 state;  // 0x10
};

// A state of the movement's machine.
struct UnkAuraMoveState_l30a8fc {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
};

struct UnkAuraMovement_l30a8fc {
    u8 pad_0x0[0x2d08];
    UnkAuraPose_l30a8fc* pose;  // 0x2d08
    u8 pad_0x2d10[8];
    base::UnkCountedArray<UnkAuraMoveState_l30a8fc*, 16> states;  // 0x2d18
};

struct UnkAuraEffect_l30a8fc {
    u8 pad_0x0[0x64];
    bool active;  // 0x64
};

struct UnkAuraActor_l30a8fc {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x1b8 - 0x94];
    UnkAuraEffect_l30a8fc* effect;  // 0x1b8
    u8 pad_0x1c0[0x48];
    UnkAuraMovement_l30a8fc* movement;  // 0x208
    u8 pad_0x210[0x98];
    UnkAuraGunOwner* guns;  // 0x2a8
};

// The special energy, and the delays before it recharges.
struct UnkAuraMeter_l30a8fc {
    u8 pad_0x0[0x40];
    f32 max;    // 0x40
    f32 value;  // 0x44
    u8 pad_0x48[8];
    f32 delay;      // 0x50
    f32 max_delay;  // 0x54
};

struct UnkAuraMeterHolder_l30a8fc {
    u8 pad_0x0[0x10];
    UnkAuraMeter_l30a8fc* meter;  // 0x10
};

struct UnkAuraLink_l30a8fc {
    u8 pad_0x0[0x30];
    UnkAuraActor_l30a8fc* actor;  // 0x30
    u8 pad_0x38[0xb0];
    UnkAuraMeterHolder_l30a8fc* meters;  // 0xe8
};

struct UnkAuraPlayer_l30a8fc {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;  // 0x270
};

struct UnkGrappleHook_l30a8fc {
    u8 pad_0x0[0x10];
    s32 state;  // 0x10
};

struct UnkGrappleBeam_l30a8fc {
    u8 pad_0x0[0x490];
    UnkGrappleHook_l30a8fc* hook;  // 0x490
};

struct UnkAura_l30a8fc {
    u8 pad_0x0[0xc0];
    UnkAuraLink_l30a8fc* link;  // 0xc0
    u8 pad_0xc8[0x3c8 - 0xc8];
    UnkGhostAuraTrail_l308a90 trail;  // 0x3c8
    u8 pad_0x3f0[0x408 - 0x3f0];
    Vector3 direction;  // 0x408
    u8 pad_0x414[0x438 - 0x414];
    s32 side;  // 0x438
    u8 pad_0x43c[0xc];
    s32 state;       // 0x448
    s32 next_state;  // 0x44c
    s32 start_arg;   // 0x450
    s32 dashes;      // 0x454
    f32 field_0x458;
    u8 pad_0x45c[4];
    f32 field_0x460;
    f32 field_0x464;
    f32 covered;  // 0x468
    f32 length;   // 0x46c
    u8 pad_0x470[0x14];
    f32 retry_timer;  // 0x484
    u8 pad_0x488[8];
    f32 half_width;  // 0x490
    bool field_0x494;
    bool field_0x495;
    u8 pad_0x496[2];
    bool is_short;  // 0x498
    u8 pad_0x499;
    bool field_0x49a;
    bool field_0x49b;
    bool on_ceiling;  // 0x49c
    bool field_0x49d;
    bool to_edge;    // 0x49e
    bool to_magnet;  // 0x49f
    bool field_0x4a0;
    bool field_0x4a1;
};
static_assert(__builtin_offsetof(UnkAura_l30a8fc, field_0x4a1) == 0x4a1, "layout");

static inline const UnkGhostAuraTunables_l30a8fc& Tunables() {
    return reinterpret_cast<const UnkGhostAuraTunables_l30a8fc&>(g_tunable_ability_ghost_aura);
}

// CRntVector's append, growing to the next multiple of the step when full.
static inline void Append(UnkGhostAuraTrail_l308a90* trail, const UnkGhostAuraTrailPoint_l308a90& value) {
    u32 n = trail->count;
    u32 cap = trail->capacity;
    u32 new_capacity = cap;
    if (cap <= n && trail->step != 0)
        new_capacity = (n / trail->step + 1) * trail->step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    UnkGhostAuraTrailPoint_l308a90* p;
    if (cap < new_capacity) {
        p = static_cast<UnkGhostAuraTrailPoint_l308a90*>(
            trail->allocator->Allocate((u64)new_capacity * sizeof(UnkGhostAuraTrailPoint_l308a90), 8, trail->flags));
        if (trail->data) {
            UnkGhostAuraTrailPoint_l308a90* src = trail->data;
            UnkGhostAuraTrailPoint_l308a90* dst = p;
            for (u32 i = 0; i < trail->count; ++i, ++dst, ++src)
                new (dst) UnkGhostAuraTrailPoint_l308a90(*src);
            trail->allocator->Free(trail->data);
        }
        n = trail->count;
        trail->data = p;
        trail->capacity = new_capacity;
    } else {
        p = trail->data;
    }
    new (&p[n]) UnkGhostAuraTrailPoint_l308a90(value);
    ++trail->count;
}

// The trail's element at `index`, growing the trail to hold it when it grows on access.
static inline UnkGhostAuraTrailPoint_l308a90& At(UnkGhostAuraTrail_l308a90* trail, u32 index) {
    if (trail->grow_on_access && index >= trail->count) {
        u32 cap = trail->capacity;
        if (cap <= index && trail->step != 0) {
            u32 new_capacity = trail->GrownCapacity(index);
            if (cap < new_capacity) {
                auto* p = static_cast<UnkGhostAuraTrailPoint_l308a90*>(trail->allocator->Allocate(
                    (u64)new_capacity * sizeof(UnkGhostAuraTrailPoint_l308a90), 8, trail->flags));
                if (trail->data) {
                    UnkGhostAuraTrailPoint_l308a90* src = trail->data;
                    UnkGhostAuraTrailPoint_l308a90* dst = p;
                    for (u32 i = 0; i < trail->count; ++i, ++dst, ++src)
                        new (dst) UnkGhostAuraTrailPoint_l308a90(*src);
                    trail->allocator->Free(trail->data);
                }
                trail->data = p;
                trail->capacity = new_capacity;
            }
        }
        fn_7100314c88(reinterpret_cast<base::global::CRntVector<UnkGhostAuraEntry_b0040>*>(trail), index + 1);
    }
    return trail->data[index];
}

static inline u32 Count(const UnkGhostAuraTrail_l308a90* trail) {
    return trail->count;
}

// An item's qualified id, built on first use.
static inline const CGameBBPropID& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

// Whether the player's input has a steering axis: the function returns a bool, which its declaration calls a u8.
static inline bool IsSteering(char* input) {
    return reinterpret_cast<bool (*)(char*)>(fn_7100f0e228)(input);
}

// Whether the player steers against the dash's direction.
static inline bool IsSteeringBack(UnkGameManager* game, const Vector3& direction) {
    char* input = reinterpret_cast<char*>(game->field_0x38);
    bool active = IsSteering(input);
    f32 axis = fn_7100f0e4cc(input);
    return active && axis * direction.x < 0.0f;
}

// Under water the dash takes the gravity suit.
static inline bool CanDash(bool has_suit, bool under_water) {
    return has_suit || !under_water;
}

// Refuses the dash: arms the retry delay.
static inline void Refuse(UnkAura_l30a8fc* self) {
    if (self->retry_timer <= 0.0f && self->state != 1) {
        self->retry_timer = Tunables().retry_delay;
        fn_7100300bd0(self->link, 0);
        self->next_state = 1;
    }
}

static inline UnkWeakTarget* Target(WeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

void fn_710030a8fc(UnkGhostAura_l30ba88* aura) {
    auto* self = reinterpret_cast<UnkAura_l30a8fc*>(aura);
    if (UnkAuraEffect_l30a8fc* effect = self->link->actor->effect)
        effect->active = false;
    if (!self->link)
        return;
    UnkAuraActor_l30a8fc* actor = self->link->actor;
    if (!actor)
        return;
    UnkAuraMovement_l30a8fc* movement = actor->movement;
    if (!movement)
        return;
    UnkAuraMeter_l30a8fc* meter = self->link->meters ? self->link->meters->meter : nullptr;
    if (meter && meter->value >= meter->max)
        self->dashes = Tunables().field_0x5c + 1;

    fn_710030c1c0(reinterpret_cast<UnkGhostAura_l30c1c0*>(self), &self->side, &self->direction);
    self->on_ceiling = false;
    self->field_0x49d = false;
    if (UnkAuraPose_l30a8fc* pose = movement->pose) {
        if (pose->state == 13)
            self->field_0x49d = self->side == 2 && fn_71009ad430(reinterpret_cast<UnkGrappleMoveState_B71a6*>(pose));
        else
            self->on_ceiling = self->side == 2 && fn_71009e12d0(movement);
    }
    if (self->side == 0) {
        self->next_state = 0;
        return;
    }

    UnkGameManager* game = g_unk_7101d47310;
    bool back = IsSteeringBack(game, self->direction);
    bool under_water = game->field_0xc8 != 0 || game->field_0x10c;
    bool has_suit = false;
    auto* player = reinterpret_cast<UnkAuraPlayer_l30a8fc*>(fn_7100dec788(g_unk_7101d47310));
    if (player && player->inventory)
        has_suit = fn_71011428bc(player->inventory, ItemId(g_unk_717275a458));  // ITEM_GRAVITY_SUIT
    if (!CanDash(has_suit, under_water)) {
        Refuse(self);
        return;
    }

    self->covered = 0.0f;
    self->length = 0.0f;
    self->field_0x458 = 0.0f;
    self->field_0x4a0 = false;
    self->field_0x4a1 = false;
    UnkGhostAuraTrail_l308a90* trail = &self->trail;
    trail->Clear();
    if (back)
        self->dashes = 0;
    f32 range = back ? 200.0f : 800.0f;
    fn_710030c340(reinterpret_cast<UnkSelf_710030c0c0*>(self), self->side, &self->direction, range, &self->length,
                  trail);
    self->is_short = self->length < range - 1.0f;

    Vector3 pos = actor->transform.GetTranslation();
    bool probed = fn_710030b8b4(reinterpret_cast<UnkSelf_710030c0c0*>(self), &pos, nullptr);
    if (Count(trail) >= 2 && !self->field_0x49d && !self->on_ceiling) {
        self->field_0x494 = trail->data[0].field_0x10;
        self->field_0x495 = trail->data[Count(trail) - 1].field_0x10;
    } else {
        trail->Clear();
        self->field_0x460 = 0.0f;
        self->field_0x464 = 0.0f;
        self->length = 0.0f;
        self->dashes = 0;
        self->field_0x494 = self->field_0x495 = probed;
        Append(trail, UnkGhostAuraTrailPoint_l308a90(pos, 0.0f, probed));
        Append(trail, UnkGhostAuraTrailPoint_l308a90(pos, self->length, probed));
        self->is_short = true;
    }

    CGrappleBeamGun* gun = fn_710030c5fc(actor->guns, GameManagerIdTable().field_0x1240);
    auto* beam = reinterpret_cast<UnkGrappleBeam_l30a8fc*>(gun ? Target(gun->beam_component) : nullptr);
    if (beam && !(beam->hook && beam->hook->state == 1)) {
        if (!(self->length > self->half_width) || !fn_710081b434(reinterpret_cast<UnkGrappleComponent*>(beam))) {
            Refuse(self);
            return;
        }
        if (UnkWeakTarget* target = Target(gun->beam_component))
            fn_710081b510(reinterpret_cast<UnkTarget1449*>(target));
    }

    self->to_edge = false;
    self->to_magnet = false;
    if (UnkAuraMoveState_l30a8fc* air = base::FindState(movement->states, 1)) {
        UnkGhostAuraTrailPoint_l308a90& end = At(trail, Count(trail) - 1);
        UnkGhostAuraTrailPoint_l308a90& before = At(trail, Count(trail) > 1 ? Count(trail) - 2 : 0);
        UnkHangParams_l30a8fc params;
        if (fn_710098afac(reinterpret_cast<UnkGloveState_l9a9784*>(air), &end.pos, &self->direction, &params)) {
            self->to_edge = true;
            end.pos = params.position;
            end.walked = before.walked + Distance(end.pos, before.pos);
        }
        UnkAirRequest_B71a6 request;
        if (fn_710098abc0(reinterpret_cast<UnkAirState_l989278*>(air), reinterpret_cast<const UnkAirWords_B71a6*>(&end),
                          &request, true, true)) {
            self->to_edge = false;
            self->to_magnet = true;
        }
    }

    fn_71002f9f18(reinterpret_cast<UnkSmLockon_A1_b64*>(self), self->start_arg);
    meter->delay = meter->max_delay =
        reinterpret_cast<const UnkEnergyTunables_l30a8fc&>(g_tunable_special_energy_component).recharge_delay;
    fn_710030c7a8(reinterpret_cast<UnkDash_l30c7a8*>(self));
    self->field_0x49a = false;
    self->field_0x49b = false;
}
