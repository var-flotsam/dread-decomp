// CCentralUnitAIComponent's unit: asks whether the part of the object behind link `index` of the component's
// links passes this unit's two checks.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkSmCannon_A1_b64;
bool fn_71003fc0a8(UnkSmCannon_A1_b64* self, u32 value);

struct UnkLinkTarget_l406080 : base::RefCounted {
    void* field_0x10;
};

// The resolved handle, assigned out of line.
struct UnkLinkHandle_l406080 {
    base::CountedRef handle;
    UnkLinkHandle_l406080& operator=(const base::CountedRef& other) {
        fn_7100234f78(&handle, &other);
        return *this;
    }
};

struct UnkLinkBase_l406080 {
    void** vtable;
    OwnedErasedValueVector callbacks;  // 0x8
    u32 state;                         // 0x30: 1 not resolved yet, 2 resolved

    UnkLinkBase_l406080() {}
    ~UnkLinkBase_l406080() { vtable = &g_unk_7101a20998[2]; }
};

struct UnkLink_l406080 : UnkLinkBase_l406080 {
    UnkLinkHandle_l406080 owner;  // 0x38

    UnkLink_l406080(const UnkLink_l406080& other) {
        state = 0;
        vtable = &g_unk_7101a20950[2];
        owner.handle.ptr = nullptr;
        if (base::RefCounted* p = other.owner.handle.ptr) {
            ++p->ref_count;
            if (base::RefCounted* old = owner.handle.ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            owner.handle.ptr = p;
        }
        state = other.state;
        fn_710023b29c(&callbacks, &other.callbacks);
    }
    ~UnkLink_l406080() {
        vtable = &g_unk_7101a20950[2];
        if (base::RefCounted* p = owner.handle.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    // Resolves the link once and returns its target, or null.
    void* Target() {
        if (state == 1) {
            {
                UnkRefPtr ref = fn_710023b580(&callbacks);
                owner = reinterpret_cast<const base::CountedRef&>(ref);
            }
            state = 2;
        }
        UnkLinkTarget_l406080* target = static_cast<UnkLinkTarget_l406080*>(owner.handle.ptr);
        return target ? target->field_0x10 : nullptr;
    }
};
static_assert(sizeof(UnkLink_l406080) == 0x40, "layout");

struct UnkCentralUnitPartHolder_l406080 {
    u8 pad_0x0[0x10];
    void* part;  // 0x10
};

struct UnkCentralUnitRegistered_l406080 {
    u8 pad_0x0[0x40];
    UnkCentralUnitPartHolder_l406080* holder;  // 0x40
};

struct UnkCentralUnitAI_l406080 {
    u8 pad_0x0[0x146d0];
    base::global::CRntVector<UnkLink_l406080> links;  // 0x146d0
    u8 pad_0x146e0[0x14730 - 0x146d0 - sizeof(base::global::CRntVector<UnkLink_l406080>)];
    u32 field_0x14730;
};
static_assert(__builtin_offsetof(UnkCentralUnitAI_l406080, field_0x14730) == 0x14730, "layout");

bool fn_7100406080(UnkCentralUnitAI_l406080* self, u32 index) {
    if (self->links.count <= index)
        return false;
    UnkLink_l406080 link(*reinterpret_cast<const UnkLink_l406080*>(
        fn_7100247340(reinterpret_cast<UnkCaterzillaLinks_ovb0054*>(&self->links), index)));
    UnkCentralUnitRegistered_l406080* registered =
        reinterpret_cast<UnkCentralUnitRegistered_l406080*>(fn_7100360044(link.Target()));
    if (!registered || !registered->holder)
        return false;
    void* part = registered->holder->part;
    if (!part)
        return false;
    void* ai = fn_7100405c7c(part);
    bool passes = false;
    if (ai)
        passes = fn_71003fc0a8(static_cast<UnkSmCannon_A1_b64*>(ai), self->field_0x14730);
    if (fn_7100405ba0(part))
        passes = true;
    return passes;
}
