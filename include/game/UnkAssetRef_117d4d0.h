#pragma once

// The list of counted resource references that CAnimationComponent's unit sorts, with the order it sorts them in
// (src/game/CAnimationComponent/fn_710117d4d0.cpp has the sort).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "types.h"

// The resource of base/core/CAsset.h with the sort key at +0x60. The references hold the
// resource type itself (a conversion at the free call folds a known-null argument differently
// and changes both non-matching sorts); the comparator casts for the key.
struct UnkObj_0117d4d0 : base::core::CAsset {
    u8 pad_0x58[8];
    u32 field_0x60;
};

// The counted resource reference of base/UnkAssetResRef.h (same layout and members, plus the copy
// constructor). It stays apart until that header has one definition: CAsset's own unit
// (src/base/core/CAsset/UnkAssetResolve_b53.cpp) writes the release out inline, which needs
// fn_710001737c hand-written in that unit and its lifted copy pruned.
struct UnkAssetRef_117d4d0 {
    base::core::CAsset* p;
    UnkAssetRef_117d4d0(const UnkAssetRef_117d4d0& o) : p(o.p) {
        if (p)
            ++p->ref_count;
    }
    UnkAssetRef_117d4d0& operator=(const UnkAssetRef_117d4d0& o) {
        base::core::CAsset* np = o.p;
        if (p != np) {
            if (np)
                ++np->ref_count;
            base::core::CAsset* old = p;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            p = np;
        }
        return *this;
    }
    ~UnkAssetRef_117d4d0() {
        base::core::CAsset* old = p;
        if (old && --old->ref_count == 0)
            fn_710001737c(old);
    }
};

// By the u32 at +0x60, descending.
struct UnkSortCmp {
    bool operator()(UnkAssetRef_117d4d0 a, UnkAssetRef_117d4d0 b) const {
        return static_cast<UnkObj_0117d4d0*>(b.p)->field_0x60 < static_cast<UnkObj_0117d4d0*>(a.p)->field_0x60;
    }
};
