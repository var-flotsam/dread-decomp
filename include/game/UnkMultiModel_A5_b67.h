#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "types.h"

__attribute__((visibility("hidden"))) extern const f32 g_unk_710164b290;

struct UnkModelScene_l938fcc {
    u8 pad_0x0[0x29b0];
    u8 dirty;  // 0x29b0
};

struct UnkModelSkeleton_l938fcc {
    u8 pad_0x0[0x78];
    UnkModelScene_l938fcc* scene;  // 0x78
};

struct UnkModelInstance_l938fcc {
    void* vtable;
    u8 node[0x8];               // 0x8, UnkSceneNode
    base::reflection::ReflectedObject* resource;  // 0x10
    u8 pad_0x18[0x138 - 0x18];
    UnkModelSkeleton_l938fcc* skeleton;  // 0x138
};

struct UnkModelSettings_l938fcc {
    u8 pad_0x0[0x94];
    f32 scale;  // 0x94
};

struct UnkModelEntry_A5_b67 {
    u8 pad_0x0[0x20];
};

struct UnkMultiModel_A5_b67 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkModelSettings_l938fcc* settings;  // 0x30
    u8 pad_0x38[0x8];
    s32 layer;  // 0x40
    u8 pad_0x44[0xc];
    UnkModelInstance_l938fcc* model;  // 0x50
    u8 pad_0x58[0x8];
    f32 height;  // 0x60
    u8 pad_0x64[0x1e8 - 0x64];
    UnkModelEntry_A5_b67* values;  // 0x1e8
    const void** keys;
    u32 count;
    u8 pad_0x1fc[0x14];
    base::global::CStrId name;  // 0x210
    bool flag;                  // 0x218

    UnkModelEntry_A5_b67* Find(const void* const& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return values + count;
    }

    void vf_0x190(UnkModelEntry_A5_b67* entry) {
        reinterpret_cast<void (*)(UnkMultiModel_A5_b67*, UnkModelEntry_A5_b67*)>(vtable[0x190 / 8])(this, entry);
    }

    f32 Scale() const { return *(settings ? &settings->scale : &g_unk_710164b290); }
};
static_assert(__builtin_offsetof(UnkMultiModel_A5_b67, flag) == 0x218, "component layout");
