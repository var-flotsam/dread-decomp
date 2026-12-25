// Re-pointing a holder's two-state variant at the holder's own value, one copy per unit (two in
// CBlendSpaceResource's unit with the variant's id at +0x20, two in the flag-id unit with it at
// +0x18): the variant is reset (state 1 holds a file-path id and a counted reference, released;
// state 2 a pair of pointers) and, when the value at +8 is set, takes state 2 with the holder and
// that value. The reset is that of src/base/animation/CBlendSpaceResource/fn_710000c2c0.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/navmesh/CDynamicSmartLinkGroup.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkCountedPtr_b42a1 {
    base::core::CAsset* ptr;

    ~UnkCountedPtr_b42a1() {
        if (base::core::CAsset* p = ptr) {
            if (--p->ref_count == 0)
                fn_710001737c(p);
        }
    }
};

template <u32 Skip>
struct UnkIdRef_b42a1 {
    u8 unk_0x0[Skip];
    UnkPathIdTwoStep id;
    UnkCountedPtr_b42a1 ref;
};

struct UnkPtrPair_b42a1 {
    void* first;
    void* second;
};

template <u32 Skip>
struct UnkIdRefVariant_b42a1 {
    union {
        UnkIdRef_b42a1<Skip> id_ref;
        UnkPtrPair_b42a1 pair;
    };
    s32 state;

    void Reset() {
        switch (state) {
        case 1:
            id_ref.~UnkIdRef_b42a1<Skip>();
            state = 0;
            break;
        case 2:
            state = 0;
            break;
        }
    }

    void SetPair(void* first, void* second) {
        // Read through a plain pointer: the original does not merge this read with Reset's.
        s32* p = &state;
        switch (*p) {
        case 1:
            id_ref.~UnkIdRef_b42a1<Skip>();
            state = 0;
            break;
        case 2:
            state = 0;
            break;
        }
        state = 2;
        pair.first = first;
        pair.second = second;
    }
};

template <u32 Skip>
struct UnkVariantHolder_b42a1 {
    u64 field_0x0;
    void* value;
    UnkIdRefVariant_b42a1<Skip> variant;

    void Update() {
        if (void* v = value)
            variant.SetPair(this, v);
        else
            variant.Reset();
    }
};

void fn_710000c3dc(UnkVariantHolder_b42a1<0x10>* self) { self->Update(); }
void fn_710000c878(UnkVariantHolder_b42a1<0x10>* self) { self->Update(); }

void fn_7100266c44(void* iter) { static_cast<UnkVariantHolder_b42a1<0x8>*>(iter)->Update(); }
void fn_71002670e0(UnkVariantHolder_b42a1<0x8>* self) { self->Update(); }
