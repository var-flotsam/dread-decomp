// CDropterAIComponent unit: walks the registered actors, freezes or stuns those inside the view region, then
// sends the player a frozen-impact hit. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/UnkAtExit.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CFrozenComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

extern CStrId g_unk_71726db110 __attribute__((visibility("hidden")));

struct UnkObjMgrB_b189;
struct UnkRecB_b189 {
    u64 key;
};
bool fn_7100ee2bd8(UnkObjMgrB_b189* self, base::global::CRntVector<UnkRecB_b189*>* out, const CVector2D* pos, u32 mask,
                   struct UnkObjB_b189* skip);

struct UnkViewRegion;
bool fn_7100d635b8(UnkViewRegion* region, const CVector2D* pos);
const CStrId& fn_710033b6a4();
const CStrId& fn_7100327d14();
void* fn_71004ee92c(UnkActor* actor);
void* fn_71004daf78(UnkActor* actor);
f32 fn_71004ebbf0();
struct UnkPlayerMovementCache;
void fn_71010da220(f32 a, f32 b, f32 c, UnkPlayerMovementCache* movement);

struct UnkDropterAIObject {
    virtual const base::reflection::CType* vf_0x0();
    u8 pad_0x8[0x504];
    bool field_0x50c;
};

struct UnkAIHolder {
    u8 pad_0x0[0x10];
    UnkDropterAIObject* object;
};
UnkAIHolder* fn_71004eea08(UnkActor* actor);

struct UnkActorNode {
    UnkActor* actor;
    UnkActorNode* next;
};

struct UnkActorRegistry {
    u8 pad_0x0[0x20];
    UnkActorNode* head;
};

struct UnkSubAreaKey {
    u64 key;
};

struct UnkSubAreaMgrView {
    u8 pad_0x0[0x3f0];
    UnkSubAreaKey* field_0x3f0;
};

struct UnkViewConfig {
    u8 pad_0x0[0x510];
    f32 field_0x510;
    f32 field_0x514;
};

struct UnkAbilityState {
    u8 pad_0x0[0x10];
    s32 state;
};

struct UnkAbility {
    virtual const base::reflection::CType* vf_0x0();
    u8 pad_0x8[0x18];
    UnkAbilityState* field_0x20;
    u8 pad_0x28[0x8c];
    s32 field_0xb4;
};

struct UnkFrostbiteComponent;

struct UnkHitTarget {
    virtual void vf_0x0();
    u8 pad_0x8[0x180];
    virtual void vf_0x180(u32 a, u32 b);
    virtual void vf_0x188(void* request);
};

struct UnkFrozenHitRequest {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    u8 pad_0x10[0x8];
    bool field_0x18;
    u8 pad_0x19[0xa];
    bool field_0x23;
    u8 pad_0x24[0x25];
    bool field_0x49;
    u8 pad_0x4a[2];
    f32 field_0x4c;
    f32 field_0x50;
    u8 pad_0x54[0x4c];
    u8 id_a_raw[0x8];  // 0xa0
    u8 pad_0xa8[0x10];
    u8 id_b_raw[0x8];  // 0xb8
    u8 pad_0xc0[0x40];

    CStrId& IdA() { return *reinterpret_cast<CStrId*>(id_a_raw); }
    CStrId& IdB() { return *reinterpret_cast<CStrId*>(id_b_raw); }

    UnkFrozenHitRequest() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkFrozenHitRequest() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkFrozenHitRequest) == 0x100, "request layout");

struct UnkDropterScene {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;
    u8 pad_0x38[0x14700];
    UnkViewConfig* field_0x14738;
    u8 pad_0x14740[0x8];
};
static_assert(__builtin_offsetof(UnkDropterScene, field_0x14738) == 0x14738, "scene layout");

static UnkSubAreaMgrView* GetSubAreaMgr() {
    UnkObjMgrB_b189*& slot = reinterpret_cast<UnkObjMgrB_b189*&>(g_unk_7101d47360);
    if (!slot) {
        void* mem = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(mem);
        slot = static_cast<UnkObjMgrB_b189*>(mem);
    }
    return reinterpret_cast<UnkSubAreaMgrView*>(slot);
}

// Whether the actor sits on a sub-area record that matches the manager's current one.
static bool InCurrentSubArea(UnkActor* actor) {
    bool found = false;
    if (GetSubAreaMgr()->field_0x3f0) {
        base::global::CRntVector<UnkRecB_b189*> records(0xf);
        UnkSubAreaMgrView* mgr = GetSubAreaMgr();
        CVector3D pos = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
        CVector2D pos2d;
        fn_710007b430(&pos2d, &pos);
        if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(mgr), &records, &pos2d, 4, nullptr)) {
            for (u32 i = 0; i < records.count; ++i) {
                if (records.data[i]->key == GetSubAreaMgr()->field_0x3f0->key) {
                    found = true;
                    break;
                }
            }
        }
    }
    return found;
}

static UnkAbility* FindAbility(UnkAbilitySet* set, const CStrId& id,const base::reflection::CClass* cls) {
    UnkAbility* ability = fn_71003012f8(set, id);
    if (ability && fn_710009d50c(ability->vf_0x0(), cls))
        return ability;
    return nullptr;
}

static bool IsCharging(UnkAbility* ability) {
    if (!ability)
        return false;
    s32 state = ability->field_0xb4;
    if (state == 7) {
        if (!ability->field_0x20)
            return false;
        state = ability->field_0x20->state;
    }
    return state == 6;
}

void fn_71004eddc8(UnkDropterScene* self) {
    UnkManager_71726af468* mgr = g_unk_71726af468;
    if (!mgr) {
        mgr = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(mgr);
        g_unk_71726af468 = mgr;
    }

    for (UnkActorNode* node = reinterpret_cast<UnkActorRegistry*>(mgr)->head; node; node = node->next) {
        UnkActor* actor = node->actor;
        void* a = fn_71004ee92c(actor);
        void* b = fn_71004daf78(actor);
        bool flagged = false;
        if (UnkAIHolder* holder = fn_71004eea08(actor)) {
            UnkDropterAIObject* ai = holder->object;
            if (!fn_710009d50c(ai->vf_0x0(), fn_71004eb2d0()))
                ai = nullptr;
            flagged = ai->field_0x50c;
        }
        bool inArea = InCurrentSubArea(actor);
        if (a || b || flagged || !inArea)
            continue;

        CVector3D pos = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
        CVector2D pos2d;
        fn_710007b430(&pos2d, &pos);
        if (!fn_7100d635b8(reinterpret_cast<UnkViewRegion*>(&self->pad_0x14740), &pos2d))
            continue;
        if (actor->field_0x2c8) {
            fn_71007f9428(static_cast<UnkFrostbiteComponent*>(actor->field_0x2c8), 2);
        } else if (actor->field_0x1d0) {
            static_cast<UnkHitTarget*>(actor->field_0x1d0)->vf_0x180(1, 0);
        }
    }

    UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    if (!player || !player->field_0x200)
        return;
    CVector3D ppos = {player->field_0x44, player->field_0x54, player->field_0x64};
    CVector2D ppos2d;
    fn_710007b430(&ppos2d, &ppos);
    if (!fn_7100d635b8(reinterpret_cast<UnkViewRegion*>(&self->pad_0x14740), &ppos2d))
        return;

    UnkAbilitySet* abilities = static_cast<UnkAbilitySet*>(player->field_0x2e0);
    if (abilities) {
        UnkAbility* speedBooster = FindAbility(abilities, fn_710033b6a4(), fn_710033a31c());
        UnkAbility* shinespark = FindAbility(abilities, fn_7100327d14(), fn_71003255a4());
        if (IsCharging(speedBooster) || IsCharging(shinespark))
            return;
    }

    UnkFrozenHitRequest request;
    request.IdB() = g_unk_71726db110;
    fn_71008c1538(nullptr, 0.0f);
    AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->field_0x30)));
    request.field_0x18 = true;
    request.field_0x23 = true;
    f32 dx = player->field_0x44 - self->field_0x30->field_0x44;
    request.field_0x49 = true;
    request.field_0x4c = (dx > 0) - (dx < 0);
    request.field_0x50 = 1.0f;
    static const CStrId frozenImpact("frozen_impact", true);
    request.IdA() = frozenImpact;
    static_cast<UnkHitTarget*>(player->field_0x1b8)->vf_0x188(&request);
    fn_71010da220(self->field_0x14738->field_0x510, self->field_0x14738->field_0x514, fn_71004ebbf0(),
                  player->field_0x200);
}
