// CCentralUnitAIComponent's unit (tools/tu_map.py unit 614): takes a copy of the component's link at an
// index, resolves it, and asks the linked object's part two questions. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkCallbackSet_7101a20950.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

bool fn_71003fc1e4(void* object);

struct UnkCentralUnitLinkHandle_l406300 {
    u8 pad_0x0[0x10];
    void* target;  // 0x10
};

struct UnkCentralUnitPartHolder_l406300 {
    u8 pad_0x0[0x10];
    void* part;  // 0x10
};

struct UnkCentralUnitRegistered_l406300 {
    u8 pad_0x0[0x40];
    UnkCentralUnitPartHolder_l406300* holder;  // 0x40
};

struct UnkCentralUnitAI_l406300 {
    u8 pad_0x0[0x146d0];
    base::global::CRntVector<UnkCallbackSet_7101a20950> links;  // 0x146d0
};

inline void* CentralUnitLinkTarget_l406300(UnkCallbackSet_7101a20950& link) {
    if (link.field_0x30 == 1) {
        {
            UnkRefPtr ref = fn_710023b580(&link.callbacks);
            fn_7100234f78(reinterpret_cast<base::CountedRef*>(&link.owner),
                          reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link.field_0x30 = 2;
    }
    UnkCentralUnitLinkHandle_l406300* handle = reinterpret_cast<UnkCentralUnitLinkHandle_l406300*>(link.owner);
    return handle ? handle->target : nullptr;
}

struct UnkCentralUnitAI3_ovb0125;

bool fn_7100406300(UnkCentralUnitAI3_ovb0125* component, u32 index) {
    UnkCentralUnitAI_l406300* self = reinterpret_cast<UnkCentralUnitAI_l406300*>(component);
    if (index >= self->links.count)
        return false;
    UnkCallbackSet_7101a20950 link(
        *reinterpret_cast<UnkCallbackSet_7101a20950*>(fn_7100247340(
            reinterpret_cast<UnkCaterzillaLinks_ovb0054*>(&self->links), index)));
    bool result = false;
    UnkCentralUnitRegistered_l406300* registered =
        reinterpret_cast<UnkCentralUnitRegistered_l406300*>(fn_7100360044(CentralUnitLinkTarget_l406300(link)));
    if (registered) {
        void* part = nullptr;
        if (registered->holder)
            part = registered->holder->part;
        bool a = false;
        if (part) {
            if (void* sub = fn_7100405c7c(part))
                a = fn_71003fc1e4(sub);
        }
        result = a | (fn_7100405ba0(part) != nullptr);
    }
    return result;
}
