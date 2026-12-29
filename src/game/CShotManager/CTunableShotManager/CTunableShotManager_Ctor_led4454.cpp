// CShotManager::CTunableShotManager's unit (tools/tu_map.py unit 2576): the shot manager's constructor. It
// builds its arrays, sizes them (50 shots, 30 of field_0x30), clears the per-type tables, loads the projectile
// models and points the slots at +0x240 at the shot tunables.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/CShotManager/UnkShotManager.h"
#include "game/UnkObj290_b43a3.h"
#include "types.h"

using base::global::CRntVector;

extern void* g_unk_7101caa0d8[];

struct UnkProjectiles;
struct UnkShotManager_b0011;
// As src/game/CShotManager/CTunableShotManager_Resize_b43.cpp defines it.
void CShotManager_ResizeObj290Vector(base::global::CRntVector<UnkObj290_b43a3>* self, u32 n);
// As src/game/CShotManager/CTunableShotManager/fn_7100ed4cb8.cpp defines it: loads the projectile models.
void CShotManager_LoadProjectileModels(UnkProjectiles* self);
// As src/game/CShotManager/CTunableShotManager/CTunableShotManager_Shots_ovb0011.cpp defines it.
void CShotManager_AcquireShotLights(UnkShotManager_b0011* self);

static_assert(sizeof(UnkObj290_b43a3) == 0x290, "UnkObj290_b43a3 layout");

// An element of the array at +0x30 (0xfc bytes).
struct UnkShotEffectBody_led4454 {
    u8 data[0xe4];
};
struct UnkShotEffect_led4454;
void fn_7100ddebbc(UnkShotEffect_led4454* self);  // Constructor.
struct UnkShotEffect_led4454 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    UnkShotEffectBody_led4454 body;  // 0x18

    UnkShotEffect_led4454() { fn_7100ddebbc(this); }
    UnkShotEffect_led4454(const UnkShotEffect_led4454& other)
        : field_0x0(other.field_0x0), field_0x4(other.field_0x4), field_0x8(other.field_0x8),
          field_0xc(other.field_0xc), field_0x10(other.field_0x10), field_0x14(other.field_0x14),
          body(other.body) {}
};
static_assert(sizeof(UnkShotEffect_led4454) == 0xfc, "UnkShotEffect_led4454 layout");

struct UnkShotModel_led4454;
void fn_7100ecf93c(UnkShotModel_led4454* self);  // Constructor.
struct UnkShotModel_led4454 {
    u64 field_0x0;
    UnkShotModel_led4454() { fn_7100ecf93c(this); }
};

struct UnkShotModels_led4454 {
    UnkShotModel_led4454 items[5][2];
};

struct UnkShotPresetNames_led4454;
struct UnkShotPresets_led4454;
void fn_7100eda574(UnkShotPresetNames_led4454* self);  // Constructor.
void fn_7100ed4adc(UnkShotPresets_led4454* self);      // Constructor.
struct UnkShotPresetNames_led4454 {
    u8 data[0x3c0];
    UnkShotPresetNames_led4454() { fn_7100eda574(this); }
};
struct UnkShotPresets_led4454 {
    u8 data[0xb40];
    UnkShotPresets_led4454() { fn_7100ed4adc(this); }
};

// The shots, which move with fn_7100eddc68 and are destroyed through their vtables.
struct UnkShots_led4454 : CRntVector<UnkObj290_b43a3> {
    UnkShots_led4454() : CRntVector<UnkObj290_b43a3>(0xf) { Reserve(50); }

    void Reserve(u32 n) {
        if (capacity < n) {
            UnkObj290_b43a3* p =
                static_cast<UnkObj290_b43a3*>(allocator->Allocate((u64)n * sizeof(UnkObj290_b43a3), 8, flags));
            if (UnkObj290_b43a3* old = data) {
                UnkObj290_b43a3* dst = p;
                for (u32 i = 0; i < count; ++i) {
                    CShotManager_CopyConstructElement290(dst, old);
                    old->vf_0x0();
                    ++dst;
                    ++old;
                }
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }

    // Grows (fn_7100ede9e4) or shrinks to `n` shots.
    void Resize(u32 n) {
        if (count < n) {
            CShotManager_ResizeObj290Vector(this, n);
        } else if (count != n) {
            for (u32 i = n; i < count; ++i)
                data[i].vf_0x0();
            count = n;
        }
    }
};

// Gives the array room for `n` elements, copying them over to the new storage.
static void ReserveEffects(CRntVector<UnkShotEffect>& effects, u32 n) {
    if (effects.capacity < n) {
        UnkShotEffect_led4454* p = static_cast<UnkShotEffect_led4454*>(
            effects.allocator->Allocate((u64)n * sizeof(UnkShotEffect_led4454), 8, effects.flags));
        if (effects.data) {
            UnkShotEffect_led4454* src = reinterpret_cast<UnkShotEffect_led4454*>(effects.data);
            UnkShotEffect_led4454* dst = p;
            for (u32 i = 0; i < effects.count; ++i, ++dst, ++src)
                new (dst) UnkShotEffect_led4454(*src);
            effects.allocator->Free(effects.data);
        }
        effects.capacity = n;
        effects.data = reinterpret_cast<UnkShotEffect*>(p);
    }
}

// Grows the array to `n` elements, constructing the new ones in place.
static void ResizeEffects(CRntVector<UnkShotEffect>& effects, u32 n) {
    u32 old = effects.count;
    if (old < n) {
        ReserveEffects(effects, n);
        old = effects.count;
        for (u32 i = old; i < n; ++i)
            new (&effects.data[i]) UnkShotEffect_led4454();
    } else if (old == n) {
        return;
    }
    effects.count = n;
}

struct UnkShotManager_led4454;

// The shot tunables: 14 blocks of 0x278 bytes from +0x28.
struct UnkShotTunable_led4454 {
    u8 data[0x278];
};
struct UnkStruct_71729cf280 {
    u8 pad_0x0[0x28];
    UnkShotTunable_led4454 field_0x28[14];
};
extern UnkStruct_71729cf280 g_tunable_shot_manager;

// The constructor, under the name and signature src/engine/UnkStartupManagers.cpp declares it with.
void fn_7100ed4454_led4454(UnkShotManager* manager) asm("_Z13fn_7100ed4454P22UnkShotManager_led4454");
void fn_7100ed4454_led4454(UnkShotManager* manager) {
    manager->vtable = g_unk_7101caa0d8 + 2;
    new (&manager->field_0x8) UnkShots_led4454;
    new (&manager->field_0x30) CRntVector<UnkShotEffect_led4454>(0xf);
    new (&manager->field_0x58) CRntVector<UnkShot*>(0xf);
    manager->field_0x58.Reserve(50);
    manager->field_0x80 = 0;
    new (&manager->field_0x88) UnkShotModels_led4454;
    new (&manager->field_0x308) UnkShotPresetNames_led4454;
    new (&manager->field_0x6c8) UnkShotPresets_led4454;
    manager->field_0x1208 = 0.0f;
    new (&manager->field_0x1210) CRntVector<UnkShotWeakRef>(0xf);
    new (&manager->field_0x1238) CRntVector<UnkListedObj*>(0xf);
    manager->field_0x1238.Reserve(50);
    manager->field_0x1260 = 0;
    manager->field_0x1268 = nullptr;
    manager->field_0x1270 = false;

    reinterpret_cast<UnkShots_led4454*>(&manager->field_0x8)->Resize(50);
    ResizeEffects(manager->field_0x30, 30);
    manager->field_0x58.Resize(50);
    manager->field_0x1210.Reserve(50);
    for (u32 i = 0; i < manager->field_0x58.count; ++i)
        *fn_7100ed4b68(&manager->field_0x58, i) = nullptr;

    for (u32 i = 0; i < 5; ++i) {
        for (u32 j = 0; j < 2; ++j)
            manager->field_0xd8[i][j] = 0;
    }
    for (u32 i = 0; i < 5; ++i) {
        for (u32 j = 0; j < 2; ++j)
            manager->field_0x100[i][j] = 0;
    }
    for (u32 i = 0; i < 5; ++i) {
        for (u32 j = 0; j < 2; ++j)
            manager->field_0x150[i][j] = 0;
    }
    for (u32 i = 0; i < 5; ++i) {
        for (u32 j = 0; j < 2; ++j) {
            manager->field_0x1a0[i][j][0] = nullptr;
            manager->field_0x1a0[i][j][1] = nullptr;
        }
    }
    CShotManager_LoadProjectileModels(reinterpret_cast<UnkProjectiles*>(manager));

    UnkShotTunable_led4454* tunables = g_tunable_shot_manager.field_0x28;
    manager->field_0x240[0][0] = &tunables[0];
    manager->field_0x240[0][1] = &tunables[1];
    manager->field_0x240[0][2] = &tunables[2];
    manager->field_0x240[0][4] = &tunables[12];
    manager->field_0x240[0][3] = &tunables[13];
    manager->field_0x240[1][0] = &tunables[3];
    manager->field_0x240[1][1] = &tunables[4];
    manager->field_0x240[1][2] = &tunables[5];
    manager->field_0x240[1][4] = &tunables[12];
    manager->field_0x240[1][3] = &tunables[13];
    manager->field_0x240[2][0] = &tunables[6];
    manager->field_0x240[2][1] = &tunables[7];
    manager->field_0x240[2][2] = &tunables[8];
    manager->field_0x240[2][4] = &tunables[12];
    manager->field_0x240[2][3] = &tunables[13];
    manager->field_0x240[3][0] = &tunables[11];
    manager->field_0x240[3][4] = &tunables[12];
    manager->field_0x240[3][3] = &tunables[13];
    manager->field_0x240[4][0] = &tunables[9];
    manager->field_0x240[4][1] = &tunables[9];
    manager->field_0x240[4][2] = &tunables[9];
    manager->field_0x240[4][4] = &tunables[10];
    manager->field_0x240[4][3] = &tunables[13];

    CShotManager_AcquireShotLights(reinterpret_cast<UnkShotManager_b0011*>(manager));
}
