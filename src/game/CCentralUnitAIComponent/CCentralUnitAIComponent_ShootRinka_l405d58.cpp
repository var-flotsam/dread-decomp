// CCentralUnitAIComponent's unit (tools/tu_map.py unit 614): has the object behind link `index` of the component's
// links shoot a Rinka of the given kind, unless it refuses or still has a part out and the tunable forbids
// simultaneous Rinkas; whether it did.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkAIComponent.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkRinkaUnit_b61;
void CRinkaUnitComponent_SetKindAndRequestState2(UnkRinkaUnit_b61* self, u32 a, u32 b);

// The central unit's tunable (CTunableCharClassCentralUnitAIComponent).
extern base::reflection::UnkTunable g_tunable_char_class_central_unit_ai_component;
struct UnkCentralUnitTunable_l405d58 {
    u8 pad_0x0[0x21];
    bool bAllowSimultaneousRinkas;  // 0x21
};
static inline const UnkCentralUnitTunable_l405d58* Tunable() {
    return reinterpret_cast<const UnkCentralUnitTunable_l405d58*>(&g_tunable_char_class_central_unit_ai_component);
}

// A link to an actor (the 0x40-byte callback set of vtable g_unk_7101a20950): the key the lookup reads, a state
// that is 1 until the link is resolved, then 2, and the handle of the target.
struct UnkLinkTarget_l405d58 : base::RefCounted {
    void* actor;  // 0x10
};

struct UnkLinkHandle_l405d58 : base::CountedRef {
    ~UnkLinkHandle_l405d58() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkLinkBase_l405d58 {
    void** vtable;
    OwnedErasedValueVector key;  // 0x8
    u32 state;                   // 0x30

    UnkLinkBase_l405d58() : state(0) {}
    ~UnkLinkBase_l405d58() { vtable = &g_unk_7101a20998[2]; }
};

struct UnkLink_l405d58 : UnkLinkBase_l405d58 {
    UnkLinkHandle_l405d58 handle;  // 0x38

    UnkLink_l405d58(const UnkLink_l405d58& other) {
        vtable = &g_unk_7101a20950[2];
        handle.ptr = nullptr;
        handle.Set(other.handle.ptr);
        state = other.state;
        fn_710023b29c(&key, &other.key);
    }
    ~UnkLink_l405d58() { vtable = &g_unk_7101a20950[2]; }

    // Resolves the link once and returns its target, or null.
    void* Target() {
        if (state == 1) {
            {
                UnkRefPtr ref = fn_710023b580(&key);
                fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(&ref));
            }
            state = 2;
        }
        UnkLinkTarget_l405d58* target = static_cast<UnkLinkTarget_l405d58*>(handle.ptr);
        return target ? target->actor : nullptr;
    }
};
static_assert(sizeof(UnkLink_l405d58) == 0x40, "layout");

struct UnkCentralUnitPartHolder_l405d58 {
    u8 pad_0x0[0x10];
    void* part;  // 0x10
};

struct UnkCentralUnitRegistered_l405d58 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkCentralUnitPartHolder_l405d58* holder;  // 0x40

    void* Part() const { return holder ? holder->part : nullptr; }
    bool vf_0x168(f32 value) {
        return reinterpret_cast<bool (*)(UnkCentralUnitRegistered_l405d58*, f32)>(vtable[0x168 / 8])(this, value);
    }
};

struct UnkCentralUnitAI_l405d58 {
    u8 pad_0x0[0x146d0];
    base::global::CRntVector<UnkLink_l405d58> links;  // 0x146d0
    u8 pad_0x146f8[0x14730 - 0x146d0 - sizeof(base::global::CRntVector<UnkLink_l405d58>)];
    u32 field_0x14730;
};
static_assert(__builtin_offsetof(UnkCentralUnitAI_l405d58, field_0x14730) == 0x14730, "layout");

bool fn_7100405d58(UnkAIComponent* component, s32 index, u32 kind) {
    UnkCentralUnitAI_l405d58* self = reinterpret_cast<UnkCentralUnitAI_l405d58*>(component);
    if (self->links.count <= static_cast<u32>(index))
        return false;
    UnkLink_l405d58 link(*reinterpret_cast<const UnkLink_l405d58*>(
        fn_7100247340(reinterpret_cast<UnkCaterzillaLinks_ovb0054*>(&self->links), index)));
    UnkCentralUnitRegistered_l405d58* registered =
        reinterpret_cast<UnkCentralUnitRegistered_l405d58*>(fn_7100360044(link.Target()));
    if (!registered)
        return false;
    void* part = registered->Part();
    void* rinka = fn_7100405ba0(link.Target());
    if (rinka && registered->vf_0x168(0.0f)) {
        if (Tunable()->bAllowSimultaneousRinkas || !part) {
            CRinkaUnitComponent_SetKindAndRequestState2(static_cast<UnkRinkaUnit_b61*>(rinka), self->field_0x14730, kind);
            return true;
        }
    }
    return false;
}
