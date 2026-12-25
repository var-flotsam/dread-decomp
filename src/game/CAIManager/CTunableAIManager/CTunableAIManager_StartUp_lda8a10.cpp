// CAIManager::CTunableAIManager's unit: initialises the manager's parts (each reports whether it succeeded)
// and fills its slot arrays: for each of the three kinds, 64 models of each of the two paths of that kind are
// created, put on layer 0 and given back as free slots (fn_7100da8f00).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/FixedVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/UnkModelManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU1110.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkPoisonFlyReset_b66a4;
struct UnkVulkranRefList_b66a4;
struct UnkUnit1055Object_b66a4;
struct UnkU1038Self_A4_b71;
bool fn_7100639ec0(UnkPoisonFlyReset_b66a4* self);
bool fn_71006de888(UnkVulkranRefList_b66a4* self);
bool fn_71006bd074(UnkUnit1055Object_b66a4* self);
bool fn_71006a1e04(UnkU1038Self_A4_b71* self);

struct UnkSonarModel_ovb0085;
void* fn_7100339900(UnkRenderPool* pool, const CFilePathStrId* path, UnkSonarModel_ovb0085** out,
                    const CStrId* name);

// A slot for a model; a new one is free.
struct UnkModelSlot_lda8a10 {
    UnkSwitchObject* object = nullptr;
    bool free = true;
};

using UnkModelSlots_lda8a10 = base::FixedVector<UnkModelSlot_lda8a10, 64>;
static_assert(sizeof(UnkModelSlots_lda8a10) == 0x404, "layout");

struct UnkAIManagerParts_lda8a10 {
    u8 pad_0x0[0x80];
    u8 field_0x80[0x368 - 0x80];
    u8 field_0x368[0x3f0 - 0x368];
    u8 field_0x3f0[0x470 - 0x3f0];
    u8 field_0x470[0x5e0 - 0x470];
    u8 field_0x5e0[0x928 - 0x5e0];
    u8 field_0x928[0xbf8 - 0x928];
    UnkModelSlots_lda8a10 slots_a[3];  // 0xbf8
    UnkModelSlots_lda8a10 slots_b[3];  // 0x1804
};
static_assert(__builtin_offsetof(UnkAIManagerParts_lda8a10, slots_b) == 0x1804, "layout");

// The unit's statics, down to the paths of the models of each kind.
struct UnkAIManagerStatics_lda8a10 {
    u8 pad_0x0[0x48];
    CFilePathStrId paths_a[3];  // 0x48
    CFilePathStrId paths_b[3];  // 0x60
};

static inline void MakeModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
}

static inline void Append(UnkModelSlots_lda8a10& slots, const UnkModelSlot_lda8a10& slot) {
    new (&slots.items()[slots.count]) UnkModelSlot_lda8a10(slot);
    ++slots.count;
}

// Creates the model at `path` and puts it on layer 0.
static inline UnkSwitchObject* MakeModel(const CFilePathStrId& path) {
    MakeModelManager();
    UnkRenderManager* render = g_unk_7101d47300;
    UnkSonarModel_ovb0085* model = nullptr;
    fn_7100339900(render->field_0x218, &path, &model, &g_empty_str_id);
    auto* overlay = reinterpret_cast<UnkOverlayModel*>(model);
    fn_7100219ae0(render, overlay ? &overlay->node : nullptr, 0);
    return reinterpret_cast<UnkSwitchObject*>(model);
}

bool fn_7100da8a10(UnkManager_71726af468* manager) {
    auto* self = reinterpret_cast<UnkAIManagerParts_lda8a10*>(manager);
    bool poison_fly = fn_7100639ec0(reinterpret_cast<UnkPoisonFlyReset_b66a4*>(self->field_0x80));
    bool vulkran = fn_71006de888(reinterpret_cast<UnkVulkranRefList_b66a4*>(self->field_0x368));
    bool unit1055_a = fn_71006bd074(reinterpret_cast<UnkUnit1055Object_b66a4*>(self->field_0x3f0));
    bool unit1055_b = fn_71006bd074(reinterpret_cast<UnkUnit1055Object_b66a4*>(self->field_0x470));
    bool unit1038 = fn_71006a1e04(reinterpret_cast<UnkU1038Self_A4_b71*>(self->field_0x5e0));
    bool other = fn_71006f345c(self->field_0x928);
    auto& statics = reinterpret_cast<const UnkAIManagerStatics_lda8a10&>(g_unk_71727bc598);
    for (u32 kind = 0; kind < 3; ++kind) {
        for (u32 i = 0; i < 64; ++i) {
            // Each model is given back at once, so that it waits switched off.
            Append(self->slots_a[kind], UnkModelSlot_lda8a10());
            UnkSwitchObject* model_a = MakeModel(statics.paths_a[kind]);
            self->slots_a[kind].At(i).object = model_a;
            fn_7100da8f00(reinterpret_cast<UnkSlotOwner_b0025*>(self), self->slots_a[kind].At(i).object);

            Append(self->slots_b[kind], UnkModelSlot_lda8a10());
            UnkSwitchObject* model_b = MakeModel(statics.paths_b[kind]);
            self->slots_b[kind].At(i).object = model_b;
            fn_7100da8f00(reinterpret_cast<UnkSlotOwner_b0025*>(self), self->slots_b[kind].At(i).object);
        }
    }
    return poison_fly & vulkran & unit1055_a & unit1055_b & unit1038 & other;
}
