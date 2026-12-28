// Unit 2573: the constructor of the objects CTunableShotManager's resize builds: default values, two
// empty vectors, the identity transform, five parts and the liquid-splash sound preset.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkPathIdsFromText.h"
#include "base/core/CAssetLink.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "game/CSamusGunComponent.h"
#include "types.h"
#include "game/CShotManager/CTunableShotManager.h"

using base::global::CRntVector;


struct UnkObj290_b43a3;
struct UnkGunShot_ovb0070;

struct UnkShotRecord18_lecbddc {
    void* ref;
    u8 pad_0x8[0x10];
};

struct UnkShotRecord10_lecbddc {
    void* ref;
    u8 pad_0x8[0x8];
};

// Zeroed member by member.
struct UnkShotAxis_lecbddc {
    f32 x;
    f32 y;
    f32 z;

    UnkShotAxis_lecbddc() : x(0.0f), y(0.0f), z(0.0f) {}

    void Set(f32 new_x, f32 new_y, f32 new_z) {
        x = new_x;
        y = new_y;
        z = new_z;
    }
};

// One of the five parts: a position, four factors starting at one, and a flag.
struct UnkShotPart_lecbddc {
    f32 x;
    f32 y;
    f32 z;
    f32 factors[4];  // 0xc
    f32 field_0x1c;  // not set by the constructor
    f32 field_0x20;
    bool field_0x24;

    UnkShotPart_lecbddc()
        : x(0.0f), y(0.0f), z(0.0f), factors{1.0f, 1.0f, 1.0f, 1.0f}, field_0x20(0.0f), field_0x24(false) {}
};
static_assert(sizeof(UnkShotPart_lecbddc) == 0x28, "placeholder layout");

// The records at 0xf8, with room for five from the start.
struct UnkShotRecords_lecbddc : CRntVector<UnkShotRecord18_lecbddc> {
    UnkShotRecords_lecbddc() : CRntVector(0xf) {
        fn_710085c338(reinterpret_cast<CRntVector<UnkGunShot_ovb0070>*>(this), 5);
    }
};

// A transform that starts as the identity.
struct UnkShotTransform_lecbddc : base::math::Matrix44 {
    UnkShotTransform_lecbddc() { base::math::CopyMatrix(this, g_unk_7101a1a680); }
};

namespace {

struct UnkShot_lecbddc {
    void** vtable;
    u32 field_0x8;
    u32 field_0xc;
    f32 field_0x10;
    u8 pad_0x14[0x14];
    void* field_0x28;
    void* field_0x30;
    s32 field_0x38;
    UnkShotAxis_lecbddc field_0x3c;
    UnkShotAxis_lecbddc field_0x48;
    UnkShotAxis_lecbddc field_0x54;
    UnkShotAxis_lecbddc field_0x60;
    UnkShotAxis_lecbddc field_0x6c;
    f32 field_0x78;
    f32 field_0x7c;
    u8 pad_0x80[0xc];
    u32 field_0x8c;
    u8 pad_0x90[0x4];
    UnkShotAxis_lecbddc field_0x94;
    UnkShotAxis_lecbddc field_0xa0;
    UnkShotAxis_lecbddc field_0xac;
    UnkShotAxis_lecbddc axis_x;  // 0xb8
    UnkShotAxis_lecbddc axis_y;  // 0xc4
    UnkShotAxis_lecbddc field_0xd0;
    UnkShotAxis_lecbddc field_0xdc;
    UnkShotAxis_lecbddc field_0xe8;
    u8 pad_0xf4[0x4];
    UnkShotRecords_lecbddc field_0xf8;
    CRntVector<UnkShotRecord10_lecbddc> field_0x120;
    u64 field_0x148;
    u32 field_0x150;
    u8 pad_0x154[0x4];
    base::core::CAssetLink path;  // 0x158
    u64 field_0x170;
    u8 pad_0x178[0x4];
    UnkShotTransform_lecbddc transform;  // 0x17c
    bool field_0x1bc;
    u32 field_0x1c0;
    UnkShotPart_lecbddc parts[5];  // 0x1c4
    bool field_0x28c;

    UnkShot_lecbddc()
        : vtable(&g_unk_7101ca9fe0[2]), field_0x8(6), field_0xc(0), field_0x10(3.0f), field_0x28(nullptr),
          field_0x30(nullptr), field_0x38(-1), field_0x78(0.0f), field_0x7c(0.0f), field_0x8c(0),
          field_0x120(0xf), field_0x148(0), field_0x150(0), field_0x170(0),
          field_0x1bc(false), field_0x1c0(0), field_0x28c(false) {
        axis_x.Set(1.0f, 0.0f, 0.0f);
        axis_y.Set(0.0f, 1.0f, 0.0f);
        fn_71000267f8(&path, UnkPathIdsFromText(base::global::CRntString(
                                                    "audiopreset:system/snd/presets/weapons/common/liquidsplash"))
                                 .ids);
    }
};
static_assert(__builtin_offsetof(UnkShot_lecbddc, field_0xf8) == 0xf8, "placeholder layout");
static_assert(__builtin_offsetof(UnkShot_lecbddc, path) == 0x158, "placeholder layout");
static_assert(__builtin_offsetof(UnkShot_lecbddc, transform) == 0x17c, "placeholder layout");
static_assert(__builtin_offsetof(UnkShot_lecbddc, parts) == 0x1c4, "placeholder layout");
static_assert(sizeof(UnkShot_lecbddc) == 0x290, "placeholder layout");

}  // namespace

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100ecbddc(UnkObj290_b43a3* shot) {
    new (shot) UnkShot_lecbddc;
}
