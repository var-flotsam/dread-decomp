// CCentralUnitAIComponent's unit (tools/tu_map.py unit 614): takes a copy of the component's link at an
// index, resolves it, and reports whether the linked object's part has an AI component that passes
// fn_71003fc1e4, or a Rinka unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

bool fn_71003fc1e4(void* object);

struct UnkCentralUnitPart_l406300;
struct UnkCentralUnitActor_l406300;

struct UnkCentralUnitPartHolder_l406300 {
    u8 pad_0x0[0x10];
    UnkCentralUnitPart_l406300* part;  // 0x10
};

struct UnkCentralUnitRegistered_l406300 {
    u8 pad_0x0[0x40];
    UnkCentralUnitPartHolder_l406300* holder;  // 0x40
};

// The weak handle a resolved link holds: its actor at +0x10.
struct UnkCentralUnitLinkTarget_l406300 : base::RefCounted {
    UnkCentralUnitActor_l406300* actor;  // 0x10
};

struct UnkCentralUnitLinkHandle_l406300 : base::CountedRef {
    ~UnkCentralUnitLinkHandle_l406300() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkCentralUnitLinkBase_l406300 {
    char* vtable;
    OwnedErasedValueVector key;  // 0x8
    u32 state;                   // 0x30: 1 not resolved yet, 2 resolved

    UnkCentralUnitLinkBase_l406300() : state(0) {}
    ~UnkCentralUnitLinkBase_l406300() { vtable = reinterpret_cast<char*>(g_unk_7101a20998 + 2); }
};

// A link to an actor (the 0x40-byte callback set of vtable g_unk_7101a20950).
struct UnkCentralUnitLink_l406300 : UnkCentralUnitLinkBase_l406300 {
    UnkCentralUnitLinkHandle_l406300 handle;  // 0x38

    UnkCentralUnitLink_l406300(const UnkCentralUnitLink_l406300& other) {
        vtable = reinterpret_cast<char*>(g_unk_7101a20950 + 2);
        handle.ptr = nullptr;
        handle.Set(other.handle.ptr);
        state = other.state;
        fn_710023b29c(&key, &other.key);
    }
    ~UnkCentralUnitLink_l406300() { vtable = reinterpret_cast<char*>(g_unk_7101a20950 + 2); }

    // Resolves the link once and returns its target, or null.
    UnkCentralUnitActor_l406300* Target() {
        if (state == 1) {
            {
                UnkRefPtr ref = fn_710023b580(&key);
                fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(&ref));
            }
            state = 2;
        }
        UnkCentralUnitLinkTarget_l406300* target = static_cast<UnkCentralUnitLinkTarget_l406300*>(handle.ptr);
        return target ? target->actor : nullptr;
    }
};
static_assert(sizeof(UnkCentralUnitLink_l406300) == 0x40, "layout");

struct UnkCentralUnitAI_l406300 {
    u8 pad_0x0[0x146d0];
    base::global::CRntVector<UnkCentralUnitLink_l406300> links;  // 0x146d0
};

struct UnkCentralUnitAI_b64a2;

bool fn_7100406300(UnkCentralUnitAI_b64a2* component, s32 id) {
    UnkCentralUnitAI_l406300* self = reinterpret_cast<UnkCentralUnitAI_l406300*>(component);
    u32 index = id;
    if (self->links.count <= index)
        return false;
    UnkCentralUnitLink_l406300 link(*reinterpret_cast<UnkCentralUnitLink_l406300*>(
        fn_7100247340(reinterpret_cast<UnkCaterzillaLinks_ovb0054*>(&self->links), index)));
    UnkCentralUnitRegistered_l406300* registered = reinterpret_cast<UnkCentralUnitRegistered_l406300*>(
        fn_7100360044(link.Target()));
    if (!registered)
        return false;
    UnkCentralUnitPart_l406300* part = registered->holder ? registered->holder->part : nullptr;
    bool passes = false;
    if (part) {
        if (void* ai = fn_7100405c7c(part))
            passes = fn_71003fc1e4(ai);
    }
    return passes | (fn_7100405ba0(part) != nullptr);
}
