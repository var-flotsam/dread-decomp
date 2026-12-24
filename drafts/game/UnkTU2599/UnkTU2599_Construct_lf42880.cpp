// Unit 2599 (hint CEnvironmentData::SFogTransition): the constructor of the 0x3a8-byte environment data
// block: twelve sections of settings, each followed by its transitions array (flags 0x53), and an empty
// string id. Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkTransition_lf42880;

struct UnkColor_lf42880 {
    f32 r = 0.0f;
    f32 g = 0.0f;
    f32 b = 0.0f;
    f32 a = 0.0f;
};

struct UnkSection0_lf42880 {
    u32 field_0x0;
    UnkColor_lf42880 field_0x4;
    u8 pad_0x14[0xc];
    UnkColor_lf42880 field_0x20;
    f32 field_0x30 = 0.0f;
    f32 field_0x34 = 0.0f;
    u8 pad_0x38[0x8];
    CRntVector<UnkTransition_lf42880> transitions{0x53};
};
static_assert(sizeof(UnkSection0_lf42880) == 0x68, "layout");

struct UnkSection68_lf42880 {
    u32 field_0x0;
    UnkColor_lf42880 field_0x4;
    u8 pad_0x14[0x4];
    CRntVector<UnkTransition_lf42880> transitions{0x53};
};
static_assert(sizeof(UnkSection68_lf42880) == 0x40, "layout");

struct UnkSectionA8_lf42880 {
    u8 pad_0x0[0x14];
    f32 field_0x14;
    f32 field_0x18;
    f32 field_0x1c;
    f32 field_0x20;
    u8 pad_0x24[0x4];
    CRntVector<UnkTransition_lf42880> transitions{0x53};
};
static_assert(sizeof(UnkSectionA8_lf42880) == 0x50, "layout");

struct UnkSectionF8_lf42880 {
    u32 field_0x0;
    UnkColor_lf42880 field_0x4;
    u8 pad_0x14[0xc];
    CRntVector<UnkTransition_lf42880> transitions{0x53};
};
static_assert(sizeof(UnkSectionF8_lf42880) == 0x48, "layout");

struct UnkSection140_lf42880 {
    u32 field_0x0;
    UnkColor_lf42880 field_0x4;
    UnkColor_lf42880 field_0x14;
    UnkColor_lf42880 field_0x24;
    u8 pad_0x34[0x4];
    f32 field_0x38 = 0.0f;
    f32 field_0x3c = 0.0f;
    CRntVector<UnkTransition_lf42880> transitions{0x53};
};
static_assert(sizeof(UnkSection140_lf42880) == 0x68, "layout");

struct UnkSection1a8_lf42880 {
    u32 field_0x0;
    f32 field_0x4 = 0.0f;
    f32 field_0x8 = 0.0f;
    f32 field_0xc = 0.0f;
    u32 field_0x10;
    f32 field_0x14 = 0.0f;
    f32 field_0x18 = 0.0f;
    f32 field_0x1c = 0.0f;
    CRntVector<UnkTransition_lf42880> transitions{0x53};
};
static_assert(sizeof(UnkSection1a8_lf42880) == 0x48, "layout");

struct UnkSection1f0_lf42880 {
    u32 field_0x0;
    f32 field_0x4 = 0.0f;
    f32 field_0x8 = 0.0f;
    f32 field_0xc = 0.0f;
    CRntVector<UnkTransition_lf42880> transitions{0x53};
};
static_assert(sizeof(UnkSection1f0_lf42880) == 0x38, "layout");

struct UnkSection228_lf42880 {
    u32 field_0x0;
    UnkColor_lf42880 field_0x4;
    u8 pad_0x14[0xc];
    f32 field_0x20 = 0.0f;
    f32 field_0x24 = 0.0f;
    u32 field_0x28;
    f32 field_0x2c = 0.0f;
    f32 field_0x30 = 0.0f;
    f32 field_0x34 = 0.0f;
    f32 field_0x38 = 0.0f;
    u8 pad_0x3c[0x4];
    f32 field_0x40 = 0.0f;
    f32 field_0x44 = 1.0f;
    f32 field_0x48 = 0.0f;
    f32 field_0x4c = 1.0f;
    CRntVector<UnkTransition_lf42880> transitions{0x53};
};
static_assert(sizeof(UnkSection228_lf42880) == 0x78, "layout");

struct UnkSection2a0_lf42880 {
    u8 pad_0x0[0x8];
    CFilePathStrId field_0x8;
    CRntVector<UnkTransition_lf42880> transitions{0x53};
};
static_assert(sizeof(UnkSection2a0_lf42880) == 0x38, "layout");

struct UnkSection2d8_lf42880 {
    f32 field_0x0 = 1.0f;
    f32 field_0x4 = 0.5f;
    f32 field_0x8 = 0.5f;
    u8 pad_0xc[0x4];
    CRntVector<UnkTransition_lf42880> transitions{0x53};
};
static_assert(sizeof(UnkSection2d8_lf42880) == 0x38, "layout");

struct UnkSection310_lf42880 {
    f32 field_0x0 = 1.0f;
    UnkColor_lf42880 field_0x4;
    f32 field_0x14 = 0.0f;
    f32 field_0x18 = 1.0f;
    f32 field_0x1c = 1.0f;
    f32 field_0x20 = 1.0f;
    f32 field_0x24 = 1.0f;
    u32 field_0x28 = 0;
    bool field_0x2c = false;
    CRntVector<UnkTransition_lf42880> transitions{0x53};
};
static_assert(sizeof(UnkSection310_lf42880) == 0x58, "layout");

struct UnkSection368_lf42880 {
    f32 field_0x0 = 1.0f;
    f32 field_0x4 = 1.0f;
    f32 field_0x8 = 0.0f;
    f32 field_0xc = 0.0f;
    CRntVector<UnkTransition_lf42880> transitions{0x53};
};
static_assert(sizeof(UnkSection368_lf42880) == 0x38, "layout");

struct UnkEnvData_lf42880 {
    UnkSection0_lf42880 field_0x0;
    UnkSection68_lf42880 field_0x68;
    UnkSectionA8_lf42880 field_0xa8;
    UnkSectionF8_lf42880 field_0xf8;
    UnkSection140_lf42880 field_0x140;
    UnkSection1a8_lf42880 field_0x1a8;
    UnkSection1f0_lf42880 field_0x1f0;
    UnkSection228_lf42880 field_0x228;
    UnkSection2a0_lf42880 field_0x2a0;
    UnkSection2d8_lf42880 field_0x2d8;
    UnkSection310_lf42880 field_0x310;
    UnkSection368_lf42880 field_0x368;
    CStrId field_0x3a0;

    UnkEnvData_lf42880() asm("fn_7100f42880");
};
static_assert(sizeof(UnkEnvData_lf42880) == 0x3a8, "layout");

UnkEnvData_lf42880::UnkEnvData_lf42880() {
    field_0xa8.field_0x14 = 1.0f;
    field_0xa8.field_0x18 = 1.0f;
    field_0xa8.field_0x1c = 1000.0f;
    field_0xa8.field_0x20 = 1000.0f;
}
