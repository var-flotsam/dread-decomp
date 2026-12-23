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

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726e4740;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726e4748;

struct UnkBellyMineKey_b60;
extern UnkBellyMineKey_b60 g_unk_7101649f70;  // reached through the GOT
extern UnkBellyMineKey_b60 g_unk_7101649f78;  // reached through the GOT

struct UnkBellyMineInfesterAI_b60 {
    virtual const base::reflection::CClass* vf_0x0();
    u8 pad_0x8[0x146e1 - 0x8];
    bool field_0x146e1;
};

struct UnkBellyMineInfester_b60 {
    u8 pad_0x0[0x240];
    UnkBellyMineInfesterAI_b60* ai;
};

struct UnkBellyMineTunable_l57d040 {
    u8 pad_0x0[0x510];
    f32 radius;       // 0x510
    f32 field_0x514;
    f32 field_0x518;
};

struct UnkAttackTunables_l57d040 {
    u8 pad_0x0[0x438];
    f32 explosion_damage;  // 0x438
};

struct UnkBellyMineAI_b60 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x146d0 - 0x38];
    UnkBellyMineTunable_l57d040* tunable;  // 0x146d0
    u8 pad_0x146d8[0x146f0 - 0x146d8];
    UnkBellyMineInfester_b60* infester;  // 0x146f0
    bool done;                           // 0x146f8
    bool field_0x146f9;
};

void fn_710057df04(UnkBellyMineAI_b60* self, bool flag);
bool fn_7100ee2bd8(UnkSubAreaMgr_b190* manager, base::global::CRntVector<UnkSubArea*>* out,
                   const base::math::CVector2D* position, u32 kind, void* filter);

// The shock wave description fn_71009f35b0 builds and fn_71003cc474 destroys.
struct UnkShockWaveDesc_l57d040 {
    u8 pad_0x0[0x8];
    u8 damage[0xb8];  // 0x8
    CStrId effect;    // 0xc0
    u8 pad_0xc8[0x10c - 0xc8];
    u32 kind;  // 0x10c
    u8 pad_0x110[0x4];
    f32 x;  // 0x114
    f32 y;
    f32 z;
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
    u8 name[0x8];  // 0x1b0: a string id
    u8 pad_0x1b8[0x210 - 0x1b8];

    UnkShockWaveDesc_l57d040() { fn_71009f35b0(reinterpret_cast<char*>(this)); }
    ~UnkShockWaveDesc_l57d040() { fn_71003cc474(reinterpret_cast<UnkShockWaveMember*>(this)); }

    CStrId& Name() { return reinterpret_cast<CStrId&>(name); }
};
static_assert(sizeof(UnkShockWaveDesc_l57d040) == 0x210, "");

struct UnkShockWaveDesc_l4697e8;

static inline UnkSubAreaMgr_b190* SubAreaManager_l57d040() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return static_cast<UnkSubAreaMgr_b190*>(manager);
}

// Whether one of the sub-areas at the actor's position is the current one.
static inline bool IsInCurrentSubArea_l57d040(UnkBellyMineAI_b60* self) {
    bool found = false;
    base::global::CRntVector<UnkSubArea*> areas(0xf);
    UnkSubAreaMgr_b190* manager = SubAreaManager_l57d040();
    UnkActor* actor = self->owner;
    const f32 px = actor->field_0x44;
    const f32 py = actor->field_0x54;
    const f32 pz = actor->field_0x64;
    base::math::CVector3D position = {px, py, pz};
    base::math::CVector2D flat;
    fn_710007b430(&flat, &position);
    if (fn_7100ee2bd8(manager, &areas, &flat, 4, nullptr)) {
        for (UnkSubArea* const& area : areas) {
            if (area->field_0x0 == SubAreaManager_l57d040()->field_0x3f0->field_0x0) {
                found = true;
                break;
            }
        }
    }
    areas.Free();
    return found;
}

// Sets the explosion's effect and returns the damage that goes with it.
static inline f32 SetEffect_l57d040(UnkShockWaveDesc_l57d040* desc) {
    desc->effect = g_unk_71726e4740;
    return reinterpret_cast<const UnkAttackTunables_l57d040&>(g_tunable_char_class_attack_component).explosion_damage;
}

static inline void SetAll_l57d040(UnkTimelineComponent* timeline, UnkBellyMineKey_b60* key) {
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, reinterpret_cast<const u64*>(key), &mask.id, false, -1.0f);
}

static inline void Explode_l57d040(UnkBellyMineAI_b60* self) {
    UnkParams params;
    params.field_0x1c = 0;
    __builtin_memset(params.field_0x8, 0, 13);
    __builtin_memset(params.field_0x20, 0, 16);
    params.field_0x30 = 0;
    params.field_0x34 = 5;
    params.vtable = g_unk_7101a25b10 + 2;
    params.field_0x39 = 0;
    params.field_0x3d = 0;
    *reinterpret_cast<u16*>(&params.pad_0x3a) = 0x101;
    fn_71006f4b0c(self->owner->field_0x298, &params, 0);
    self->done = true;

    UnkShockWaveDesc_l57d040 desc;
    AssignRef(&desc.owner, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->owner)));
    UnkBellyMineTunable_l57d040* const& tunable = self->tunable;
    desc.Name() = g_unk_71726e4748;
    UnkActor* actor = self->owner;
    f32 x = actor->field_0x44;
    f32 y = actor->field_0x54;
    f32 z = actor->field_0x64;
    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.field_0x120 = false;
    const UnkBellyMineTunable_l57d040* values = tunable;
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
    UnkBellyMineInfesterAI_b60* ai = self->infester->ai;
    if (ai && fn_710009d50c(ai->vf_0x0(), fn_71005ca678()))
        ai->field_0x146e1 = false;
}

void fn_710057d040(UnkBellyMineAI_b60* self, bool keep) {
    if (self->done)
        return;
    if (!keep)
        self->field_0x146f9 = true;
    UnkSubAreaMgr_b190* manager = SubAreaManager_l57d040();
    if (manager->field_0x3f0 && IsInCurrentSubArea_l57d040(self))
        Explode_l57d040(self);
    else
        fn_710057df04(self, true);
}
