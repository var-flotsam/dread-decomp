// CCentralUnitAIComponent's unit (tools/tu_map.py unit 614): for each of the component's links at
// +0x146d0, takes a copy of it, resolves the copy, and flags the linked object's AI component, or else
// its Rinka unit and part.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkCallbackSet_7101a20950.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkRinkaUnit_b61;
void CRinkaUnitComponent_ClearKindAndRequestState1(UnkRinkaUnit_b61* self);

// The part's AI component: flagged at +0x146d0.
struct UnkCentralUnitFlagged_l4053b8 {
    u8 pad_0x0[0x146d0];
    bool flag;  // 0x146d0
};
bool fn_71003fc1e4(void* object);

// The part's other component: flagged at +0x146c8.
struct UnkCentralUnitFlagged2_l4053b8 {
    u8 pad_0x0[0x146c8];
    bool flag;  // 0x146c8
};
struct UnkObj_7101129240;
struct UnkWeakTarget;
UnkWeakTarget* fn_7100406d54(UnkObj_7101129240* part);

// The resolved link's weak handle: its target at +0x10.
struct UnkCentralUnitLinkHandle_l4053b8 {
    u8 pad_0x0[0x10];
    void* target;  // 0x10
};

struct UnkCentralUnitPartHolder_l4053b8 {
    u8 pad_0x0[0x10];
    void* part;  // 0x10
};

struct UnkCentralUnitRegistered_l4053b8 {
    u8 pad_0x0[0x40];
    UnkCentralUnitPartHolder_l4053b8* holder;  // 0x40
};

struct UnkCentralUnitAI_l4053b8 {
    u8 pad_0x0[0x146d0];
    base::global::CRntVector<UnkCallbackSet_7101a20950> links;  // 0x146d0
};

// Resolves the link once (while its state is 1) and returns its target, or null.
inline void* CentralUnitLinkTarget_l4053b8(UnkCallbackSet_7101a20950& link) {
    if (link.field_0x30 == 1) {
        {
            UnkRefPtr ref = fn_710023b580(&link.callbacks);
            fn_7100234f78(reinterpret_cast<base::CountedRef*>(&link.owner),
                          reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link.field_0x30 = 2;
    }
    UnkCentralUnitLinkHandle_l4053b8* handle =
        reinterpret_cast<UnkCentralUnitLinkHandle_l4053b8*>(link.owner);
    return handle ? handle->target : nullptr;
}

struct UnkCentralUnitAI_l404c24;

void fn_71004053b8(UnkCentralUnitAI_l404c24* component) {
    UnkCentralUnitAI_l4053b8* self = reinterpret_cast<UnkCentralUnitAI_l4053b8*>(component);
    for (UnkCallbackSet_7101a20950* it = self->links.data, *end = it + self->links.count; it != end; ++it) {
        UnkCallbackSet_7101a20950 link(*it);
        UnkCentralUnitRegistered_l4053b8* registered = reinterpret_cast<UnkCentralUnitRegistered_l4053b8*>(
            fn_7100360044(CentralUnitLinkTarget_l4053b8(link)));
        if (registered && registered->holder && registered->holder->part) {
            if (void* ai = fn_7100405c7c(registered->holder->part)) {
                UnkCentralUnitFlagged_l4053b8* flagged = static_cast<UnkCentralUnitFlagged_l4053b8*>(ai);
                fn_71003fc1e4(flagged);
                flagged->flag = true;
            } else {
                if (void* rinka = fn_7100405ba0(CentralUnitLinkTarget_l4053b8(link)))
                    CRinkaUnitComponent_ClearKindAndRequestState1(static_cast<UnkRinkaUnit_b61*>(rinka));
                UnkCentralUnitPartHolder_l4053b8* holder = registered->holder;
                if (UnkWeakTarget* other = fn_7100406d54(static_cast<UnkObj_7101129240*>(holder ? holder->part : nullptr)))
                    reinterpret_cast<UnkCentralUnitFlagged2_l4053b8*>(other)->flag = true;
            }
        }
    }
}
