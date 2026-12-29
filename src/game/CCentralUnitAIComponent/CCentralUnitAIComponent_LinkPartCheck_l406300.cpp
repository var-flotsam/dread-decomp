// CCentralUnitAIComponent's unit (tools/tu_map.py unit 614): takes a copy of the component's link at an
// index, resolves it, and reports whether the linked object's part has an AI component that passes
// fn_71003fc1e4, or a Rinka unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkGameLink_7101a20950.h"
#include "types.h"

bool fn_71003fc1e4(void* object);

struct UnkCentralUnitPart_l406300;

struct UnkCentralUnitPartHolder_l406300 {
    u8 pad_0x0[0x10];
    UnkCentralUnitPart_l406300* part;  // 0x10
};

struct UnkCentralUnitRegistered_l406300 {
    u8 pad_0x0[0x40];
    UnkCentralUnitPartHolder_l406300* holder;  // 0x40
};

struct UnkCentralUnitAI_l406300 {
    u8 pad_0x0[0x146d0];
    base::global::CRntVector<UnkGameLink_7101a20950> links;  // 0x146d0
};

struct UnkCentralUnitAI_b64a2;

bool fn_7100406300(UnkCentralUnitAI_b64a2* component, s32 id) {
    UnkCentralUnitAI_l406300* self = reinterpret_cast<UnkCentralUnitAI_l406300*>(component);
    u32 index = id;
    if (self->links.count <= index)
        return false;
    UnkGameLink_7101a20950 link(*reinterpret_cast<UnkGameLink_7101a20950*>(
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
