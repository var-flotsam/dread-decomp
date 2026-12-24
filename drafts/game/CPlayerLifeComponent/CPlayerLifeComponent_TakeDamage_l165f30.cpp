// CPlayerLifeComponent's unit (tools/tu_map.py unit 2716): fn_7101165f30 takes a damage request. It drops the ones
// the player's state ignores, answers a hyper suit contact by hurting the attacker, takes the life off, reacts to
// the hit and returns how it was taken (6 when ignored). Names and layouts are placeholders.
#include "base/global/CName.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAbilityOpticCamouflage.h"
#include "game/CBossAIComponent.h"
#include "game/CGrabComponent.h"
#include "game/CInputComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CLifeComponent.h"
#include "game/CMeleeComponent.h"
#include "game/CPlayerLifeComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkModeFlags.h"
#include "game/UnkPlayerLife_ovb0049.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU357.h"
#include "game/UnkTU39.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassConvertToMbOnDamageTrack.h"
#include "reflected/CCharClassIgnoreHitsFromMeleeFailEntityTrack.h"
#include "reflected/CCharClassIgnoreReactionTrack.h"
#include "types.h"

using base::global::CName;
using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

class CAbilityComponent;
struct UnkBlend_b44a2;
struct UnkCounters2571;
struct UnkDamageInfo_ovb0000;
struct UnkHitMsg_l9315b4;
struct UnkLifeDamaged_ovb0000;
struct UnkMeleeHit_l92b738;
struct UnkMelee_l92b738;
struct UnkMelee_l9315b4;
struct UnkSurvivalConfig_ca218;
struct UnkSurvivalObject_ca218;

UnkSurvivalObject_ca218* fn_7100dca218(UnkSurvivalConfig_ca218* self);
bool fn_7100870258(u8* part);
bool fn_7100870280(u8* part);
u32 fn_71003017a0(CAbilityComponent* self, void* arg);
u32 fn_71009315b4(UnkMelee_l9315b4* self, UnkHitMsg_l9315b4* msg);
void fn_71008c0e30(UnkStruct_71008c0c74* object);
void fn_71008c16e0(UnkBlend_b44a2* self);
void fn_710092b738(UnkMelee_l92b738* self, UnkMeleeHit_l92b738* hit);
void fn_7100ec6a24(UnkCounters2571* self, u32 index, u32 amount);
void fn_7101160f9c(UnkLifeDamaged_ovb0000* self, UnkDamageInfo_ovb0000* info, bool silent);

extern char g_unk_7172a0a1a8[] __attribute__((visibility("hidden")));

// How a request was taken.
enum UnkDamageResult_l165f30 : u32 {
    kNone = 0,
    kTaken = 1,
    kMelee = 3,
    kParried = 4,
    kIgnored = 6,
    kMeleeIgnored = 0xb,
};

// Calls the virtual function at `Offset` of an object's table.
template <class R, u32 Offset, class... Args>
static inline R CallVirtual(void* object, Args... args) {
    using Fn = R (*)(void*, Args...);
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[Offset / 8])(object, args...);
}

struct UnkMovementState_l165f30 {
    u8 pad_0x0[0x10];
    s32 id;
};

struct UnkMovement_l165f30 {
    u8 pad_0x0[0x2d08];
    UnkMovementState_l165f30* state;  // 0x2d08
};

// The owner's +0x200 part.
struct UnkBody_l165f30 {
    u8 pad_0x0[0x7b9];
    bool field_0x7b9;
    u8 pad_0x7ba[0x18a4 - 0x7ba];
    bool field_0x18a4;
    u8 pad_0x18a5[0x18b0 - 0x18a5];
    bool field_0x18b0;
};

struct UnkInput_l165f30 {
    u8 pad_0x0[0xad0];
    u8 part_0xad0[8];
};

#pragma pack(push, 4)
// Up to 16 (inferred) actors, kept from +4.
struct UnkVictims_l165f30 {
    u32 count;
    u8 storage[16 * sizeof(UnkWeakTarget*)];

    UnkWeakTarget* const* begin() const { return reinterpret_cast<UnkWeakTarget* const*>(storage); }
    UnkWeakTarget* const* end() const { return begin() + count; }
};
#pragma pack(pop)

struct UnkMelee_l165f30 {
    u8 pad_0x0[0xe0];
    UnkVictims_l165f30 victims;  // 0xe0
};

struct UnkOtherLife_l165f30 {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70
};

struct UnkDamageRequest_l165f30;

// The player, and the actor that attacks it.
struct UnkActor_l165f30 {
    u8 pad_0x0[0x1b8];
    UnkOtherLife_l165f30* life;  // 0x1b8
    void* field_0x1c0;           // 0x1c0
    u8 pad_0x1c8[0x10];
    UnkInput_l165f30* input;  // 0x1d8
    u8 pad_0x1e0[0x20];
    UnkBody_l165f30* body;          // 0x200
    UnkMovement_l165f30* movement;  // 0x208
    void* field_0x210;              // 0x210
    u8 pad_0x218[0x8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x18];
    void* grab;  // 0x260
    u8 pad_0x268[0x8];
    UnkInventory* inventory;  // 0x270
    u8 pad_0x278[0x50];
    void* field_0x2c8;  // 0x2c8
    u8 pad_0x2d0[0x28];
    UnkMelee_l165f30* melee;  // 0x2f8
};
static_assert(__builtin_offsetof(UnkActor_l165f30, melee) == 0x2f8, "layout");

// The damage request (game/DamageRequest.h), as this function reads and fills it.
struct UnkDamageRequest_l165f30 {
    void** vtable;
    WeakHandle* source;  // 0x8
    WeakHandle* target;  // 0x10
    bool field_0x18;
    u32 forced_damage_mode;  // 0x1c
    bool field_0x20;
    bool field_0x21;
    bool field_0x22;
    bool field_0x23;
    bool field_0x24;
    u8 pad_0x25[0x4];
    bool field_0x29;
    f32 field_0x2c;
    u8 pad_0x30[0x30];
    void* field_0x60;
    s32 field_0x68;
    CVector3D position;    // 0x6c
    CVector3D field_0x78;  // 0x78
    CVector3D direction;   // 0x84
    f32 field_0x90;
    u32 flags;  // 0x94
    void* field_0x98;
    u8 pad_0xa0[0x10];
    s32 damage_type;  // 0xb0
    u32 field_0xb4;
    const base::global::StringPoolEntry* damage_id;  // 0xb8
    u8 pad_0xc0[0x8];
    s32 damage_strength;  // 0xc8
    u8 pad_0xcc[0x2c];
    f32 amount;  // 0xf8

    // The attacker, if it is still there.
    UnkActor_l165f30* Attacker() const {
        return reinterpret_cast<UnkActor_l165f30*>(source ? source->target : nullptr);
    }
    void SetAmount(f32 value) { fn_71008c1538(reinterpret_cast<UnkRequest*>(this), value); }
};
static_assert(sizeof(UnkDamageRequest_l165f30) == 0x100, "layout");
static_assert(__builtin_offsetof(UnkDamageRequest_l165f30, flags) == 0x94, "layout");
static_assert(__builtin_offsetof(UnkDamageRequest_l165f30, damage_strength) == 0xc8, "layout");
static_assert(__builtin_offsetof(UnkDamageRequest_l165f30, amount) == 0xf8, "layout");

// The request sent back to the attacker.
struct UnkReply_l165f30 : UnkDamageRequest_l165f30 {
    UnkReply_l165f30() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkReply_l165f30() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }

    void SetHit(s32 id, CVector3D at, CVector3D velocity, CVector3D normal, f32 fraction, u32 hit_flags) {
        field_0x68 = id;
        position = at;
        field_0x78 = velocity;
        direction = normal;
        field_0x90 = fraction;
        flags = hit_flags;
    }
};

void fn_710092a394(UnkMelee_l165f30* self, UnkDamageRequest_l165f30* request);
void fn_710116a4bc(void* self, UnkDamageRequest_l165f30* request);

struct UnkDebugColor_l165f30 {
    f32 r;
    f32 g;
    f32 b;

    UnkDebugColor_l165f30(f32 red, f32 green, f32 blue) : r(red), g(green), b(blue) {}
};

void fn_7100dab61c(UnkManager_71726af468* self, const CVector3D* position, f32 amount,
                   const UnkDebugColor_l165f30& color);

struct UnkLifeClass_l165f30 {
    u8 pad_0x0[0xa4];
    f32 field_0xa4;
};

struct UnkPlayerLife_l165f30 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor_l165f30* actor;  // 0x30
    u8 pad_0x38[0x1c];
    f32 life;  // 0x54
    u8 pad_0x58[0x8];
    f32 field_0x60;
    u8 pad_0x64[0x4];
    f32 field_0x68;
    u8 pad_0x6c[0x4];
    s32 state;  // 0x70
    u8 pad_0x74[0x80];
    Vector3 hit_position;  // 0xf4
    u8 pad_0x100[0x230];
    bool field_0x330;
    f32 field_0x334;  // the grace period left
    f32 field_0x338;  // the hit flash left
    f32 field_0x33c;
    s32 field_0x340;
    u8 pad_0x344[0x4];
    u8 field_0x348;
    bool field_0x349;
    u8 pad_0x34a[0x6];
    u8 message_0x350[0x100];
    bool field_0x450;
    UnkLifeClass_l165f30* char_class;  // 0x458
    u8 pad_0x460[0x8];
    u8 timer_0x468[0xb0];

    bool IsDead() { return CallVirtual<bool, 0x198>(this); }
    // Whether the player lives and takes no ordinary damage at the moment.
    bool IsProtected() {
        if (!IsDead()) {
            if (fn_7101161088(this))
                return true;
            if (fn_710002fb70(timer_0x468))
                return true;
        }
        return false;
    }
    UnkActor* Actor() { return reinterpret_cast<UnkActor*>(actor); }
    // Starts the grace period after a hit.
    void StartGrace(s32 kind) {
        field_0x33c = 0.0f;
        field_0x340 = kind;
        field_0x334 = char_class->field_0xa4;
        fn_7101164f0c(reinterpret_cast<UnkPlayerLife_ovb0049*>(this), 0.0f);
    }
};
static_assert(__builtin_offsetof(UnkPlayerLife_l165f30, timer_0x468) == 0x468, "layout");
static_assert(__builtin_offsetof(UnkPlayerLife_l165f30, field_0x33c) == 0x33c, "layout");

struct UnkGameManager_l165f30 {
    u8 pad_0x0[0x498];
    void* field_0x498;
    u8 pad_0x4a0[0x1040 - 0x4a0];
    u8 field_0x1040[0x1c28 - 0x1040];
    u8 field_0x1c28[8];
};

struct UnkSubAreaManager_l165f30 {
    u8 pad_0x0[0x148];
    UnkActor_l165f30* field_0x148;
};

struct UnkCamouflageTunable_l165f30 {
    u8 pad_0x0[0x38];
    u32 mode;
};

struct UnkAITunable_l165f30 {
    u8 pad_0x0[0x32];
    bool field_0x32;
};

static inline UnkGameManager_l165f30* GameManager() {
    return reinterpret_cast<UnkGameManager_l165f30*>(g_unk_7101d47310);
}

static inline UnkManager* SubAreaManager() {
    if (!g_unk_7101d47360) {
        UnkManager* m = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(m);
        g_unk_7101d47360 = m;
    }
    return g_unk_7101d47360;
}

static inline UnkCounters2571* Counters() {
    u8* counters = g_unk_71726bc558;
    if (!counters) {
        counters = static_cast<u8*>(AllocateObject(0x10, 0x3f));
        fn_7100ec65fc(counters);
        g_unk_71726bc558 = counters;
    }
    return reinterpret_cast<UnkCounters2571*>(counters);
}

static inline UnkManager_71726af468* Manager() {
    UnkManager_71726af468* m = g_unk_71726af468;
    if (!m) {
        m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return m;
}

// An item's qualified id, built on first use.
static inline const CGameBBPropID& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

static inline ReflectedObject* AsEmmyAI(ReflectedObject* ai) {
    ReflectedObject* emmy = nullptr;
    if (ai)
        emmy = fn_710009d50c(ai->refl_GetDynamicClass(), fn_710053b934()) ? ai : nullptr;
    asm("" : "+r"(emmy));  // the original tests the cast pointer, not the class check
    return emmy;
}

static inline bool IsEmmy(UnkActor_l165f30* actor) {
    return actor && AsEmmyAI(actor->ai) != nullptr;
}

static inline const u64* KeyOf(const CName& name) {
    return &name.hash;
}

static inline WeakHandle* HandleOf(UnkActor_l165f30* actor) {
    return fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor));
}

static inline bool IsNear(f32 value, f32 to, f32 tolerance) {
    return value + tolerance >= to && value - tolerance <= to;
}

// Whether the player shrugs `amount` off: dead already, or a hit of nothing while protected.
static inline bool ShrugsOff(UnkPlayerLife_l165f30* self, f32 amount) {
    if (self->IsDead())
        return true;
    UnkActor_l165f30* actor = self->actor;
    bool shielded = false;
    if (actor->movement) {
        shielded = fn_7101161088(self);
    } else if (actor->field_0x210 && actor->input) {
        u8* part = actor->input->part_0xad0;
        shielded = fn_7100870280(part) && fn_7100870258(part);
    }
    return shielded && IsNear(amount, 0.0f, 0.1f);
}

static inline bool AllowsReaction(UnkActor_l165f30* actor) {
    return actor->body ? CallVirtual<bool, 0x388>(actor->body) : true;
}

// Whether a hit taken this way shows a reaction.
static inline bool ShowsReaction(u32 result) {
    switch (result) {
    case 2:
    case 3:
    case 4:
    case 6:
        return false;
    default:
        return true;
    }
}

// CLEANUP(steering): barrier in AsEmmyAI: the original compares the cast AI pointer with null after the class check.
u32 fn_7101165f30(UnkPlayerLife_l165f30* self,UnkDamageRequest_l165f30* request) {
    if (g_unk_71726bc570->field_0xb8 && !fn_7100dca218(reinterpret_cast<UnkSurvivalConfig_ca218*>(g_unk_71726bc570)))
        request->SetAmount(0.0f);
    if (request->damage_type == 5)
        return kIgnored;
    if (CallVirtual<bool, 0x68>(GameManager()->field_0x498))
        return kIgnored;
    if (fn_710002fb70(self->timer_0x468))
        return kIgnored;
    if (fn_7100eef674(SubAreaManager()) && fn_7101053a98(GameManager()->field_0x1040))
        return kIgnored;
    if (reinterpret_cast<UnkSubAreaManager_l165f30*>(SubAreaManager())->field_0x148 == self->actor)
        return kIgnored;
    const u32 camouflage = reinterpret_cast<UnkCamouflageTunable_l165f30&>(g_tunable_ability_optic_camouflage).mode;
    if ((camouflage == 1 || camouflage == 2) && fn_7100df5740(g_unk_7101d47310) && request->Attacker())
        return kIgnored;
    if (self->actor->movement && self->actor->movement->state && self->actor->movement->state->id == 0xc) {
        if (!self->actor->animation || !fn_710117ae38(self->actor->animation, 0xc24b9b4052356064, false))
            return kIgnored;
    }
    if (self->actor->body && self->actor->body->field_0x7b9)
        return kIgnored;
    if (self->actor->animation && fn_710117b348(self->actor->animation, fn_7100c4041c()) &&
        request->damage_id->Key() != 0x2633044667d58a23)
        return kIgnored;
    if (self->actor->grab && fn_710113d83c(self->actor->grab))
        return kIgnored;
    if (fn_7101196fd8(g_unk_7101d47330))
        return kIgnored;
    if (request->forced_damage_mode == 0 &&
        fn_710117b348(self->actor->animation, CCharClassIgnoreHitsFromMeleeFailEntityTrack::refl_GetClass()) &&
        self->actor->melee) {
        for (UnkWeakTarget* victim : self->actor->melee->victims) {
            if (reinterpret_cast<UnkActor_l165f30*>(victim) == request->Attacker())
                return kIgnored;
        }
    }
    if (u32 suit = fn_7101166c6c(reinterpret_cast<UnkGrabLife_A2_b71*>(self),
                                 reinterpret_cast<UnkGrabRequest_A2_b71*>(request)))
        return suit;

    if (self->field_0x330) {
        // The hyper suit: what touches the player takes the damage.
        if (UnkOtherLife_l165f30* attacker_life =
                reinterpret_cast<UnkActor_l165f30*>(request->source->target)->life) {
            if (!request->field_0x98 || !(CallVirtual<u32, 0x58>(request->field_0x98) & 0x1080))
                return kIgnored;
            UnkReply_l165f30 reply;
            reply.field_0x60 = request->field_0x98;
            reply.field_0x98 = request->field_0x60;
            AssignRef(&reply.source, HandleOf(self->actor));
            AssignRef(&reply.target, HandleOf(request->Attacker()));
            reply.SetHit(-1, request->position, -request->field_0x78, CVector3D{0.0f, 0.0f, 0.0f}, 0.0f, 0x28);
            reply.damage_strength = 4;
            reply.damage_type = 0;
            reply.field_0xb4 |= 0x40000;
            reply.SetAmount(999999.0f);
            u32 answer = CallVirtual<u32, 0x188>(attacker_life, &reply);
            if (answer != kTaken)
                request->SetAmount(0.0f);
            if (self->actor->inventory && fn_71011428bc(self->actor->inventory, ItemId(g_unk_717275a418))) {
                if (answer == kTaken)
                    fn_7100d7c828(self->Actor(), KeyOf(CName("onhypersuitcontact")), false);
                else if (fn_7100286ad4(request->Attacker()))
                    fn_7100d7c828(self->Actor(), KeyOf(CName("onhypersuitcontactswarm")), false);
            }
            return kIgnored;
        }
    }

    if (self->actor->body && self->actor->body->field_0x18b0)
        request->forced_damage_mode = 2;
    if (self->actor->body && self->actor->body->field_0x18a4)
        request->forced_damage_mode = 2;
    if (request->forced_damage_mode == 0 && !request->field_0x29 && self->IsProtected())
        return kIgnored;
    if (!self->IsDead() && self->state == 2)
        return kIgnored;

    self->field_0x349 = false;
    fn_71008c0e30(reinterpret_cast<UnkStruct_71008c0c74*>(self->message_0x350));
    if (UnkActor_l165f30* attacker = request->Attacker()) {
        if (attacker->life && attacker->life->state == 2)
            return kIgnored;
        if (attacker->field_0x2c8 && !CallVirtual<bool, 0x170>(attacker->field_0x2c8))
            return kIgnored;
    }
    if (request->flags & 8)
        self->hit_position = reinterpret_cast<const Vector3&>(request->position);

    const bool counts =
        !request->field_0x23 && !ShrugsOff(self, request->amount) && request->forced_damage_mode != 1;

    u32 result = kNone;
    if (!self->IsDead() && (!self->field_0x330 || request->amount != 0.0f)) {
        if (self->actor->melee)
            result = fn_71009315b4(reinterpret_cast<UnkMelee_l9315b4*>(self->actor->melee),
                                   reinterpret_cast<UnkHitMsg_l9315b4*>(request));
        if (result == kNone) {
            if (void* abilities = fn_7100df5440(g_unk_7101d47310))
                result = fn_71003017a0(static_cast<CAbilityComponent*>(abilities), request);
        }
        if (result == kIgnored || result == kMeleeIgnored)
            return kIgnored;
    }

    const bool by_emmy = IsEmmy(request->Attacker());
    if (self->field_0x450 && !by_emmy) {
        if (!request->field_0x21)
            request->forced_damage_mode = 1;
        request->SetAmount(0.0f);
    }

    const bool dead = self->IsDead();
    bool grace_started = false;
    if (result == kNone && !dead) {
        const f32 life_before = self->life;
        if ((request->forced_damage_mode != 0 || self->IsDead() ||
             !(fn_7101161088(self) || fn_710002fb70(self->timer_0x468))) &&
            (result = CallVirtual<u32, 0x1a8>(self, request)) == kTaken) {
            fn_710116a4bc(GameManager()->field_0x1c28, request);
            const f32 lost = life_before - self->life;
            fn_7100ec6a24(Counters(), 1, static_cast<s32>(lost * 1000.0f));
            fn_7101160f9c(reinterpret_cast<UnkLifeDamaged_ovb0000*>(self),
                          reinterpret_cast<UnkDamageInfo_ovb0000*>(request), false);
            if (request->field_0x24 || (!request->field_0x21 && counts)) {
                self->StartGrace(1);
            } else if (request->field_0x29) {
                self->field_0x338 = request->field_0x2c + 0.1f;
                if (self->field_0x348 != 1 && self->state != 2) {
                    self->field_0x348 = 1;
                    fn_7100d7c828(self->Actor(), &g_unk_710164d050, false);
                }
            }
            if (g_unk_71726bc570->field_0xb8)
                fn_7100dcdc18(g_unk_71726bc570);
            grace_started = counts;
        } else {
            if (request->forced_damage_mode == 1)
                fn_710116a4bc(GameManager()->field_0x1c28, request);
            if (request->field_0x29 && request->field_0x2c != 0.0f)
                self->field_0x338 = request->field_0x2c;
        }
    }

    bool reacts = !request->field_0x21 && !(self->field_0x60 > 0.0f) &&
                  !fn_710117b348(self->actor->animation, CCharClassIgnoreReactionTrack::refl_GetClass()) &&
                  ShowsReaction(result);
    const bool is_free = !self->actor->grab || !fn_710113d83c(self->actor->grab);
    reacts = reacts || (request->field_0x18 && is_free);

    const bool melee_hit = result == kMelee;
    const bool parried = result == kParried;
    if (!parried) {
        if (!melee_hit ? (reacts & AllowsReaction(self->actor)) != 0
                       : !(self->actor->field_0x1c0 && CallVirtual<bool, 0x1a0>(self->actor->field_0x1c0)))
            CallVirtual<void, 0x1e0>(self, request);
    }

    if (self->life > 0.0f) {
        if (reacts) {
            if (self->actor->animation &&
                fn_710117b348(self->actor->animation, CCharClassConvertToMbOnDamageTrack::refl_GetClass()))
                fn_7100df3418(g_unk_7101d47310, true, false, request);
            else
                CallVirtual<void, 0x1b0>(self, request);
        }
        if (melee_hit) {
            if (self->actor->melee)
                fn_710092a394(self->actor->melee, request);
            return kMelee;
        }
        if (parried) {
            if (self->actor->melee) {
                fn_71008c16e0(reinterpret_cast<UnkBlend_b44a2*>(request));
                if (self->actor->melee && fn_710092b6f8(self->actor->melee))
                    request->field_0xb4 = 0x40000;
                fn_710092b738(reinterpret_cast<UnkMelee_l92b738*>(self->actor->melee),
                              reinterpret_cast<UnkMeleeHit_l92b738*>(request));
            }
            return kParried;
        }
        if (result == 2)
            return 2;
        if (counts && result != kIgnored && !request->field_0x21) {
            self->field_0x68 = self->char_class->field_0xa4;
            if (!grace_started)
                self->StartGrace(2);
        }
        if (!request->field_0x18 && result == kNone)
            result = kTaken;
    } else if (fn_7101160408(reinterpret_cast<UnkCharacterLife_b0050*>(self))) {
        if (self->actor->input)
            fn_7100872460(reinterpret_cast<UnkInputComponent*>(self->actor->input), true, false,
                          g_unk_7172a0a1a8);
    } else {
        CallVirtual<void, 0x1d0>(self, 2, request);
    }

    if (reinterpret_cast<UnkAITunable_l165f30&>(g_tunable_ai_manager).field_0x32 && result == kTaken)
        fn_7100dab61c(Manager(), &request->position, request->amount, UnkDebugColor_l165f30(1.0f, 0.0f, 1.0f));
    if (result == kNone && request->forced_damage_mode == 2)
        result = kTaken;
    return result;
}
