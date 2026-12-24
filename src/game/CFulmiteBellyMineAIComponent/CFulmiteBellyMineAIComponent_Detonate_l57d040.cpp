// CFulmiteBellyMineAIComponent's unit: the mine goes off. In the current sub-area it spawns its shock wave and
// stops; anywhere else it only runs the shared finish (fn_710057df04). Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CShockWaveComponent.h"
#include "game/UnkActor.h"
#include "game/UnkSubArea.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2577.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726e4740;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726e4748;

struct UnkBellyMineKey_b60;
extern UnkBellyMineKey_b60 g_unk_7101649f70;  // reached through the GOT
extern UnkBellyMineKey_b60 g_unk_7101649f78;  // reached through the GOT

struct UnkObjB_b189;
struct UnkShockWaveDesc_l4697e8;

struct UnkInfesterAI_l57d040 {
    virtual const base::reflection::CClass* vf_0x0();
    u8 pad_0x8[0x146e1 - 0x8];
    bool field_0x146e1;
};

// The mine's tunables, seen through the members this function reads.
struct UnkBellyMineTunable_l57d040 {
    u8 pad_0x0[0x510];
    f32 radius;  // 0x510
    f32 field_0x514;
    f32 field_0x518;
};

// The attack component's tunables (g_tunable_char_class_attack_component).
struct UnkAttackTunables_l57d040 {
    u8 pad_0x0[0x438];
    f32 explosion_damage;  // 0x438
};

struct UnkBellyMineAI_b60;
struct UnkBellyMineDef_l57c914;
struct UnkMovement_71010d08d4;

struct UnkBellyMineState_l57c914 {
    UnkMovement_71010d08d4* movement;  // 0x146c8
    UnkBellyMineDef_l57c914* def;      // 0x146d0
    u8 sound[0x10];                    // 0x146d8
    f32 fuse;                          // 0x146e8
    f32 elapsed;                       // 0x146ec
    UnkActor* carrier;                 // 0x146f0
    bool done;                         // 0x146f8
    bool field_0x146f9;
    bool armed;      // 0x146fa
    bool pending_b;  // 0x146fb
    bool pending_c;  // 0x146fc
    u8 pad_0x146fd[3];
    u8 move[0xc];       // 0x14700
    bool pending_move;  // 0x1470c
    u8 pad_0x1470d[0x27];
    f32 still_time;  // 0x14734
    CVector3D home;  // 0x14738
    u8 pad_0x14744[0xc];
    bool warned;    // 0x14750
    bool in_shape;  // 0x14751
    f32 beep_time;  // 0x14754
};
static_assert(sizeof(UnkBellyMineState_l57c914) == 0x90, "layout");

struct UnkBellyMineAI_l57c914 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkBellyMineState_l57c914 state;  // 0x146c8
};

void fn_710057df04(UnkBellyMineAI_b60* self, bool flag);
bool fn_7100ee2bd8(UnkObjMgrB_b189* self, base::global::CRntVector<UnkRecB_b189*>* out, const base::math::CVector2D* pos,
                   u32 mask, UnkObjB_b189* skip);

struct UnkPoint_l57d040 {
    f32 x;
    f32 y;
    f32 z;
};

// The shock wave description fn_71009f35b0 builds and fn_71003cc474 destroys.
struct UnkShockWaveDesc_l57d040 {
    u8 pad_0x0[0x8];
    u8 damage[0xb8];                        // 0x8
    base::global::StringPoolEntry* effect;  // 0xc0: a string id
    u8 pad_0xc8[0x10c - 0xc8];
    u32 kind;  // 0x10c
    u8 pad_0x110[0x4];
    UnkPoint_l57d040 position;  // 0x114
    bool field_0x120;
    u8 pad_0x121[0x3];
    f32 radius;  // 0x124
    u8 pad_0x128[0x8];
    f32 field_0x130;
    f32 field_0x134;
    u8 pad_0x138[0x188 - 0x138];
    WeakHandle* owner;  // 0x188
    bool tinted;        // 0x190
    u8 pad_0x191[0x1b0 - 0x191];
    base::global::StringPoolEntry* name;  // 0x1b0: a string id
    u8 pad_0x1b8[0x210 - 0x1b8];

    UnkShockWaveDesc_l57d040() { fn_71009f35b0(reinterpret_cast<char*>(this)); }
    ~UnkShockWaveDesc_l57d040() { fn_71003cc474(reinterpret_cast<UnkShockWaveMember*>(this)); }

    CStrId& Effect() { return reinterpret_cast<CStrId&>(effect); }
    CStrId& Name() { return reinterpret_cast<CStrId&>(name); }
};
static_assert(sizeof(UnkShockWaveDesc_l57d040) == 0x210, "");

// The sub-area manager singleton, created on first use.
static inline UnkSubAreaMgr_b190* SubAreaManager_l57d040() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkSubAreaMgr_b190*>(manager);
}

static inline bool IsCurrent_l57d040(const UnkRecB_b189* area) {
    return reinterpret_cast<const UnkSubArea*>(area)->field_0x0 == SubAreaManager_l57d040()->field_0x3f0->field_0x0;
}

static inline base::math::CVector3D PositionOf_l57d040(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

template <u32 N>
static inline void Clear_l57d040(u8 (&bytes)[N]) {
    for (u8& byte : bytes)
        byte = 0;
}

// Sets the explosion's effect and returns the damage that goes with it.
static inline f32 SetEffect_l57d040(UnkShockWaveDesc_l57d040* desc) {
    desc->Effect() = g_unk_71726e4740;
    return reinterpret_cast<const UnkAttackTunables_l57d040&>(g_tunable_char_class_attack_component).explosion_damage;
}

static inline void SetAll_l57d040(UnkTimelineComponent* timeline, UnkBellyMineKey_b60* key) {
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, reinterpret_cast<const u64*>(key), &mask.id, false, -1.0f);
}

void fn_710057d040(UnkBellyMineAI_l57c914* self, bool keep) {
    if (self->state.done)
        return;
    UnkBellyMineDef_l57c914* const& def = self->state.def;
    if (!keep)
        self->state.field_0x146f9 = true;

    // Inside when one of the sub-areas at the mine's position is the current one.
    bool inside = false;
    if (SubAreaManager_l57d040()->field_0x3f0) {
        base::global::CRntVector<UnkRecB_b189*> areas(0xf);
        UnkSubAreaMgr_b190* manager = SubAreaManager_l57d040();
        base::math::CVector2D flat;
        {
            base::math::CVector3D position = PositionOf_l57d040(self->owner);
            fn_710007b430(&flat, &position);
        }
        if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager), &areas, &flat, 4, nullptr)) {
            bool done = false;
            for (UnkRecB_b189 **it = areas.data, **end = it + areas.count; !done && it != end; ++it) {
                done = IsCurrent_l57d040(*it);
                if (done)
                    inside = true;
            }
        }
        areas.Free();
    }
    if (!inside) {
        fn_710057df04(reinterpret_cast<UnkBellyMineAI_b60*>(self), true);
        return;
    }

    UnkParams params;
    params.field_0x1c = 0;
    Clear_l57d040(params.field_0x8);
    Clear_l57d040(params.field_0x20);
    params.field_0x30 = 0;
    params.field_0x34 = 5;
    params.vtable = g_unk_7101a25b10 + 2;
    params.field_0x39 = 0;
    params.field_0x3d = 0;
    params.pad_0x3a = 1;
    params.field_0x3b = 1;
    fn_71006f4b0c(self->owner->field_0x298, &params, 0);
    self->state.done = true;

    UnkShockWaveDesc_l57d040 desc;
    AssignRef(&desc.owner, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->owner)));
    desc.Name() = g_unk_71726e4748;
    UnkActor* actor = self->owner;
    UnkPoint_l57d040 position = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    desc.position = position;
    desc.field_0x120 = false;
    const auto* values = reinterpret_cast<const UnkBellyMineTunable_l57d040*>(def);
    desc.radius = values->radius;
    desc.field_0x130 = values->field_0x514;
    desc.field_0x134 = values->field_0x518;
    desc.kind = 1;
    fn_71008c1538(reinterpret_cast<UnkRequest*>(desc.damage), SetEffect_l57d040(&desc));
    desc.tinted = false;
    fn_71009f51f8(reinterpret_cast<UnkShockWaveDesc_l4697e8*>(&desc), self->owner);

    if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8)) {
        SetAll_l57d040(timeline, &g_unk_7101649f78);
        fn_7100a2b7b8(timeline, reinterpret_cast<const u64*>(&g_unk_7101649f70));
    }
    auto* ai = static_cast<UnkInfesterAI_l57d040*>(self->state.carrier->field_0x240);
    if (ai && fn_710009d50c(ai->vf_0x0(), fn_71005ca678()))
        ai->field_0x146e1 = false;
}
