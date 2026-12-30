// CDropterAIComponent's unit (tools/tu_map.py): the freezing impact. Every registered actor of the current
// sub-area inside the impact's region freezes, or is stunned when it cannot; the player there, unless
// boosting, takes a frozen-impact hit and is slowed.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityShinespark.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CCoreXAIComponent.h"
#include "game/CFrozenComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2689.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726db110;

struct UnkAbility;
struct UnkAbilitySet;
struct UnkObjMgrB_b189;
struct UnkObjB_b189;
struct UnkRecB_b189;
struct UnkDropterSelf_l4ec714;

ReflectedObject* fn_71004ee92c(void* owner);
ReflectedObject* fn_71004eea08(void* owner);
struct UnkDropterTunable_l4eddc8;
f32 fn_71004ebbf0(UnkDropterTunable_l4eddc8* tunable);

struct UnkImpactRegion_l4eddc8;
bool fn_7100d635b8(UnkImpactRegion_l4eddc8* region, const CVector2D* point);

struct UnkActorNode_l4eddc8 {
    UnkActor* actor;
    UnkActorNode_l4eddc8* next;
};

// The manager's list of actors.
struct UnkActorManager_l4eddc8 {
    u8 pad_0x0[0x20];
    UnkActorNode_l4eddc8* first;
};

// A sub-area as this function reads one: its id.
struct UnkSubAreaId_l4eddc8 {
    CStrId id;
};

struct UnkSubAreaManager_l4eddc8 {
    u8 pad_0x0[0x3f0];
    UnkSubAreaId_l4eddc8* current;
};

struct UnkDropterCharClass_l4eddc8 {
    u8 pad_0x0[0x50c];
    u8 field_0x50c;
};

struct UnkDropterComponent_l4eddc8 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;
};

struct UnkAbilityState_l4eddc8 {
    u8 pad_0x0[0x10];
    s32 state;
};

struct UnkAbility_l4eddc8 {
    virtual const CClass* vf_0x0();
    u8 pad_0x8[0x18];
    UnkAbilityState_l4eddc8* sub;  // 0x20
    u8 pad_0x28[0x8c];
    s32 state;  // 0xb4

    s32 GetState() const {
        if (state == 7)
            return sub ? sub->state : 7;
        return state;
    }
};

// The damage request (game/DamageRequest.h) with the members this hit sets.
struct UnkImpactRequest_l4eddc8 {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    u8 pad_0x10[0x8];
    bool field_0x18;
    u8 pad_0x19[0xa];
    bool field_0x23;
    u8 pad_0x24[0x25];
    bool field_0x49;
    f32 field_0x4c;
    f32 field_0x50;
    u8 pad_0x54[0x4c];
    u8 field_0xa0[0x8];  // a CStrId the constructor sets
    u8 pad_0xa8[0x10];
    u8 damage_id[0x8];  // 0xb8: a CStrId the constructor sets
    u8 pad_0xc0[0x40];

    CStrId& Impact() { return *reinterpret_cast<CStrId*>(field_0xa0); }
    CStrId& DamageId() { return *reinterpret_cast<CStrId*>(damage_id); }

    UnkImpactRequest_l4eddc8() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkImpactRequest_l4eddc8() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkImpactRequest_l4eddc8) == 0x100, "request layout");
static_assert(__builtin_offsetof(UnkImpactRequest_l4eddc8, damage_id) == 0xb8, "request layout");

// A component that takes stuns or damage.
struct UnkImpactTarget_l4eddc8 {
    void** vtable;

    void vf_0x180(bool a, bool b) {
        reinterpret_cast<void (*)(UnkImpactTarget_l4eddc8*, bool, bool)>(vtable[0x180 / 8])(this, a, b);
    }
    void vf_0x188(UnkImpactRequest_l4eddc8* request) {
        reinterpret_cast<void (*)(UnkImpactTarget_l4eddc8*, UnkImpactRequest_l4eddc8*)>(vtable[0x188 / 8])(this, request);
    }
};

struct UnkDropterTunable_l4eddc8 {
    u8 pad_0x0[0x510];
    f32 field_0x510;
    f32 field_0x514;
};

struct UnkDropterAI_l4eddc8 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x14738 - 0x38];
    UnkDropterTunable_l4eddc8* tunable;  // 0x14738
    u8 region[0x8];                      // 0x14740: the impact's region

    UnkImpactRegion_l4eddc8* Region() { return reinterpret_cast<UnkImpactRegion_l4eddc8*>(region); }
};
static_assert(__builtin_offsetof(UnkDropterAI_l4eddc8, region) == 0x14740, "layout");

static inline UnkManager_71726af468* ActorManager() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

static inline UnkManager* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

static inline UnkSubAreaId_l4eddc8* CurrentSubArea() {
    return reinterpret_cast<UnkSubAreaManager_l4eddc8*>(SubAreaManager())->current;
}

// An actor's position.
static inline CVector3D Pos(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// Whether the sub-area is the current one.
static inline bool IsCurrent(UnkRecB_b189* area) {
    return reinterpret_cast<UnkSubAreaId_l4eddc8*>(area)->id == CurrentSubArea()->id;
}

static inline bool InRegion(UnkImpactRegion_l4eddc8* region, const UnkActor* actor) {
    CVector2D point;
    CVector3D position = Pos(actor);
    fn_710007b430(&point, &position);
    return fn_7100d635b8(region, &point);
}

// The component's class as a Dropter's (null when it is another's).
static inline UnkDropterCharClass_l4eddc8* CharClass(const UnkDropterComponent_l4eddc8* component) {
    ReflectedObject* object = component->char_class;
    return reinterpret_cast<UnkDropterCharClass_l4eddc8*>(
        fn_710009d50c(object->refl_GetDynamicClass(), fn_71004eb2d0()) ? object : nullptr);
}

template <const CClass* (*GetClass)()>
static inline UnkAbility_l4eddc8* FindAbility(UnkAbilitySet* abilities, const CStrId& id) {
    auto* ability = reinterpret_cast<UnkAbility_l4eddc8*>(fn_71003012f8(abilities, id));
    if (!ability)
        return nullptr;
    return fn_710009d50c(ability->vf_0x0(), GetClass()) ? ability : nullptr;
}

static inline bool InState6(UnkAbility_l4eddc8* ability) {
    return ability && ability->GetState() == 6;
}

// True while the player is speed-boosting or shinesparking (either ability in state 6).
static inline bool IsBoosting(UnkActor* player) {
    auto* abilities = static_cast<UnkAbilitySet*>(player->field_0x2e0);
    if (!abilities)
        return false;
    UnkAbility_l4eddc8* boost = FindAbility<fn_710033a31c>(abilities, fn_710033b6a4());
    UnkAbility_l4eddc8* spark = FindAbility<fn_71003255a4>(abilities, fn_7100327d14());
    return InState6(boost) || InState6(spark);
}

// CLEANUP(steering): barrier: keeps the tests of the two components as separate branches
void fn_71004eddc8(UnkDropterSelf_l4ec714* dropter) {
    UnkDropterAI_l4eddc8* self = reinterpret_cast<UnkDropterAI_l4eddc8*>(dropter);
    for (auto* node = reinterpret_cast<UnkActorManager_l4eddc8*>(ActorManager())->first; node; node = node->next) {
        UnkActor* actor = node->actor;
        ReflectedObject* ai = fn_71004ee92c(actor);
        UnkXParasiteAI* parasite = fn_71004daf78(actor);
        bool spared = false;
        if (auto* component = reinterpret_cast<UnkDropterComponent_l4eddc8*>(fn_71004eea08(actor)))
            spared = CharClass(component)->field_0x50c != 0;
        bool here = false;
        if (CurrentSubArea()) {
            base::global::CRntVector<UnkRecB_b189*> areas(0xf);
            UnkManager* manager = SubAreaManager();
            CVector2D point;
            {
                CVector3D position = Pos(actor);
                fn_710007b430(&point, &position);
            }
            if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager), &areas, &point, 4, nullptr)) {
                bool done = false;
                for (UnkRecB_b189 **it = areas.data, **end = it + areas.count; !done && it != end; ++it) {
                    done = IsCurrent(*it);
                    if (done)
                        here = true;
                }
            }
            areas.Free();
        }
        if (ai)
            continue;
        // Keeps the two component tests as two branches.
        asm volatile("" ::: "memory");
        if (parasite)
            continue;
        CVector2D point;
        if (spared)
            continue;
        CVector3D position;
        if (!here)
            continue;
        position = Pos(actor);
        fn_710007b430(&point, &position);
        if (fn_7100d635b8(self->Region(), &point)) {
            if (actor->field_0x2c8)
                fn_71007f9428(static_cast<UnkFrostbiteComponent*>(actor->field_0x2c8), 2);
            else if (actor->field_0x1d0)
                static_cast<UnkImpactTarget_l4eddc8*>(actor->field_0x1d0)->vf_0x180(true, false);
        }
    }

    UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    if (!player || !player->field_0x200)
        return;
    if (!InRegion(self->Region(), player) || IsBoosting(player))
        return;

    UnkImpactRequest_l4eddc8 request;
    fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), 0.0f);
    request.DamageId() = g_unk_71726db110;
    request.field_0x18 = true;
    request.field_0x23 = true;
    AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->owner)));
    request.field_0x49 = true;
    f32 dx = player->field_0x44 - self->owner->field_0x44;
    request.field_0x4c = (dx > 0.0f) - (dx < 0.0f);
    request.field_0x50 = 1.0f;
    static const CStrId s_frozen_impact("frozen_impact", true);
    request.Impact() = s_frozen_impact;
    static_cast<UnkImpactTarget_l4eddc8*>(player->field_0x1b8)->vf_0x188(&request);
    UnkDropterTunable_l4eddc8* tunable = self->tunable;
    fn_71010da220(reinterpret_cast<UnkPlayerMovementD_b0204*>(player->field_0x200), tunable->field_0x510,
                  tunable->field_0x514, fn_71004ebbf0(tunable));
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
