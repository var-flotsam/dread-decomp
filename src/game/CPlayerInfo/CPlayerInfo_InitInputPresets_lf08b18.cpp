// CPlayerInfo's unit (the class name from reflection): builds the two input presets, "Default" and
// "Switch L/R with ZL/ZR", each a name and twenty pairs of masks, then sets the four asset links.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "base/UnkPathIdsFromText.h"
#include "base/core/CAssetLink.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

__attribute__((visibility("hidden"))) extern CRntString g_unk_71729db9c0;
__attribute__((visibility("hidden"))) extern CRntString g_unk_71729db9f0;
__attribute__((visibility("hidden"))) extern CRntString g_unk_71729dba20;
__attribute__((visibility("hidden"))) extern CRntString g_unk_71729dba50;

struct UnkMaskPair_lf08b18 {  // vtable g_unk_7101caa490
    u32 field_0x8;
    u32 field_0xc;

    UnkMaskPair_lf08b18(u32 a, u32 b) : field_0x8(a), field_0xc(b) {}
    virtual ~UnkMaskPair_lf08b18() {}
};

struct UnkPlayerInfo;

struct UnkInputPreset_lf08b18 {
    void** vtable;
    CStrId name;
    CRntVector<UnkMaskPair_lf08b18> pairs;

    UnkInputPreset_lf08b18() asm("fn_7100f0f574");
    void SetName(const char* text) { name.ReleaseAndTake(CStrId(text, true)); }
    inline void Add(const UnkMaskPair_lf08b18& pair) { pairs.PushBackCopy(pair); }
};

struct UnkPlayerInfo_lf08b18 {
    void** vtable;
    u64 field_0x8;
    base::FixedVector<UnkInputPreset_lf08b18, 2> presets;  // 0x10
    u8 pad_0x84[0x17c];
    base::core::CAssetLink links[4];  // 0x200
};
static_assert(__builtin_offsetof(UnkPlayerInfo_lf08b18, links) == 0x200, "layout");

static inline void SetLink(base::core::CAssetLink* link, const CRntString& path) {
    fn_71000267f8(link, UnkPathIdsFromText(path).ids);
}

void fn_7100f08b18(UnkPlayerInfo* info) {
    auto* self = reinterpret_cast<UnkPlayerInfo_lf08b18*>(info);
    UnkInputPreset_lf08b18& first = self->presets.At(0);
    first.SetName("Default");
    first.Add(UnkMaskPair_lf08b18(0x1, 0x400000));
    first.Add(UnkMaskPair_lf08b18(0x2, 0x800000));
    first.Add(UnkMaskPair_lf08b18(0x10000, 0x1000000));
    first.Add(UnkMaskPair_lf08b18(0x20000, 0x2000000));
    first.Add(UnkMaskPair_lf08b18(0x4, 0x800));
    first.Add(UnkMaskPair_lf08b18(0x20, 0x2));
    first.Add(UnkMaskPair_lf08b18(0x4000, 0x80000));
    first.Add(UnkMaskPair_lf08b18(0x10, 0x100));
    first.Add(UnkMaskPair_lf08b18(0x40, 0x200));
    first.Add(UnkMaskPair_lf08b18(0x80, 0x400));
    first.Add(UnkMaskPair_lf08b18(0x100, 0x1));
    first.Add(UnkMaskPair_lf08b18(0x200, 0x4000000));
    first.Add(UnkMaskPair_lf08b18(0x400, 0x8000000));
    first.Add(UnkMaskPair_lf08b18(0x800, 0x1000));
    first.Add(UnkMaskPair_lf08b18(0x8000, 0x200000));
    first.Add(UnkMaskPair_lf08b18(0x40000, 0x100000));
    first.Add(UnkMaskPair_lf08b18(0x80000, 0x2000));
    first.Add(UnkMaskPair_lf08b18(0x100000, 0x1000));
    first.Add(UnkMaskPair_lf08b18(0x200000, 0x10));
    first.Add(UnkMaskPair_lf08b18(0x400000, 0x20));
    UnkInputPreset_lf08b18& second = self->presets.At(1);
    second.SetName("Switch L/R with ZL/ZR");
    second.Add(UnkMaskPair_lf08b18(0x1, 0x400000));
    second.Add(UnkMaskPair_lf08b18(0x2, 0x800000));
    second.Add(UnkMaskPair_lf08b18(0x10000, 0x1000000));
    second.Add(UnkMaskPair_lf08b18(0x20000, 0x2000000));
    second.Add(UnkMaskPair_lf08b18(0x4, 0x800));
    second.Add(UnkMaskPair_lf08b18(0x20, 0x2));
    second.Add(UnkMaskPair_lf08b18(0x4000, 0x80000));
    second.Add(UnkMaskPair_lf08b18(0x10, 0x100000));
    second.Add(UnkMaskPair_lf08b18(0x40, 0x200000));
    second.Add(UnkMaskPair_lf08b18(0x80, 0x400));
    second.Add(UnkMaskPair_lf08b18(0x100, 0x1));
    second.Add(UnkMaskPair_lf08b18(0x200, 0x4000000));
    second.Add(UnkMaskPair_lf08b18(0x400, 0x8000000));
    second.Add(UnkMaskPair_lf08b18(0x800, 0x1000));
    second.Add(UnkMaskPair_lf08b18(0x8000, 0x200));
    second.Add(UnkMaskPair_lf08b18(0x40000, 0x100));
    second.Add(UnkMaskPair_lf08b18(0x80000, 0x2000));
    second.Add(UnkMaskPair_lf08b18(0x100000, 0x1000));
    second.Add(UnkMaskPair_lf08b18(0x200000, 0x10));
    second.Add(UnkMaskPair_lf08b18(0x400000, 0x20));
    SetLink(&self->links[0], g_unk_71729db9c0);
    SetLink(&self->links[1], g_unk_71729db9f0);
    SetLink(&self->links[2], g_unk_71729dba20);
    SetLink(&self->links[3], g_unk_71729dba50);
}
