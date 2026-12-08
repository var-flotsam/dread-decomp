// Unit 1449 (tools/tu_map.py): on an event of kind 1, releases the grapple's target, then asks the movement's
// magnet-glove state (when the owner holds ITEM_MAGNET_GLOVE) to grab and hands it the request; otherwise
// it falls back to the object's virtual at +0x70. Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CInventoryComponent.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1450.h"
#include "types.h"

struct UnkInventory;

struct UnkAirRequest_B71a6 {
    void* vtable;
    u8 pad_0x8[0x80 - 0x8];
    base::UnkRefPtrMember ref_0x80;
    base::UnkRefPtrMember ref_0x88;
    u8 pad_0x90[0xa0 - 0x90];
    u64 value;

    UnkAirRequest_B71a6();
    ~UnkAirRequest_B71a6() {
        vtable = reinterpret_cast<char*>(g_unk_7101a874f0) + 0x10;
    }
};

struct UnkAirMoveState_B71a6 {
    void* vtable;
    u8 pad_0x8[0x8];
    s32 kind;
};

struct UnkAirWords_B71a6 {
    u32 a, b, c;
};

void fn_71009a609c(UnkAirRequest_B71a6* self);
inline UnkAirRequest_B71a6::UnkAirRequest_B71a6() { fn_71009a609c(this); }
bool fn_71009a64cc(UnkAirMoveState_B71a6* state, const UnkAirWords_B71a6* words, s32 a, UnkAirRequest_B71a6* req,
                   s32 b);

struct UnkGrappleSm_b60;
void fn_710081b510(UnkGrappleSm_b60* self);

#pragma pack(push, 4)
struct UnkMovement_l97e088 {
    u8 pad_0x0[0x280];
    u8 field_0x280[0x2d18 - 0x280];
    u32 state_count;
    UnkAirMoveState_B71a6* states[1];  // 0x2d1c, 4-byte aligned
};
#pragma pack(pop)

struct UnkGunSlot_l97e088 {
    u8 pad_0x0[0x10];
    UnkGrappleSm_b60* target;
};

struct UnkGun_l97e088 {
    u8 pad_0x0[0x1888];
    UnkGunSlot_l97e088* slot;
};

struct UnkOwner_l97e088 {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;
};

struct UnkHandler_l97e088;

struct UnkHandlerVtable_l97e088 {
    u8 pad_0x0[0x70];
    void (*fallback)(UnkHandler_l97e088* self, void* movement_data);
};

struct UnkHandler_l97e088 {
    UnkHandlerVtable_l97e088* vtable;
    u8 pad_0x8[0x230 - 0x8];
    UnkAirWords_B71a6 words;
};

UnkGun_l97e088* fn_710097f1f8(UnkHandler_l97e088* self);
UnkOwner_l97e088* fn_710097f1a8(UnkHandler_l97e088* self);

static inline UnkMovement_l97e088* Movement_l97e088(UnkHandler_l97e088* self) {
    return reinterpret_cast<UnkMovement_l97e088*>(fn_710097f198(reinterpret_cast<UnkSmBase_b60*>(self)));
}

static inline UnkAirMoveState_B71a6* FindState_l97e088(UnkMovement_l97e088* movement, u32 kind) {
    UnkAirMoveState_B71a6** it = movement->states;
    for (u64 size = (u64)movement->state_count * sizeof(*it); size != 0; size -= sizeof(*it), ++it) {
        if ((u32)(*it)->kind == kind)
            return *it;
    }
    return nullptr;
}

static inline const CGameBBPropID& ItemId_l97e088(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

bool fn_710097e088(UnkHandler_l97e088* self, const s32* event) {
    if (*event != 1)
        return false;
    UnkMovement_l97e088* movement = Movement_l97e088(self);
    if (UnkGun_l97e088* gun = fn_710097f1f8(self)) {
        if (gun->slot && gun->slot->target)
            fn_710081b510(gun->slot->target);
    }
    UnkAirRequest_B71a6 req;
    UnkInventory* inventory = fn_710097f1a8(self)->inventory;
    if (inventory && fn_71011428bc(inventory, ItemId_l97e088(g_unk_717275a9d8))) {
        u32 kind = fn_71009a60fc();
        UnkAirMoveState_B71a6* state = kind <= 14 ? FindState_l97e088(movement, kind) : nullptr;
        if (fn_71009a64cc(state, &self->words, 0, &req, 1)) {
            fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(movement), &req);
            return false;
        }
    }
    void* data = Movement_l97e088(self)->field_0x280;
    self->vtable->fallback(self, data);
    return false;
}
