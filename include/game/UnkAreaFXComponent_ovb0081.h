#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkModel;

struct UnkAreaFXComponent_ovb0081 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* def;  // 0x10
    u8 pad_0x18[0x2d];
    bool field_0x45;
    u8 pad_0x46[0x2];
    u64 field_0x48[400];
    base::global::CFilePathStrId path;  // 0xcc8
    UnkModel* field_0xcd0;
    u32 model_count;        // 0xcd8
    u8 models_raw[50 * 8];  // 0xcdc, 50 UnkModel*
    u8 pad_0xe6c[0x4];
    UnkModel* model;  // 0xe70

    // A model slot; an index past the end first extends the list with empty slots.
    UnkModel*& Model(u32 i) {
        UnkModel** models = reinterpret_cast<UnkModel**>(models_raw);
        u32 n = i + 1;
        if (i >= model_count) {
            __builtin_memset(&models[model_count], 0, (u64)(n - model_count) * sizeof(UnkModel*));
            model_count = n;
        }
        return models[i];
    }
};
static_assert(__builtin_offsetof(UnkAreaFXComponent_ovb0081, model) == 0xe70, "UnkAreaFXComponent_ovb0081 layout");
