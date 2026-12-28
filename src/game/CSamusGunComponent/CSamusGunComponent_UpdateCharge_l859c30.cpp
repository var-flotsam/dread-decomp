// CSamusGunComponent's unit (tools/tu_map.py): after the base update, marks the charge full when its time
// (+0x17c) reaches the limit (+0x174) and, unless the owner holds the screw attack, goes on to
// fn_7100859d0c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1501.h"
#include "types.h"

struct UnkInventory;

struct UnkSamusGunOwner_l859c30 {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;  // 0x270
    u8 pad_0x278[0x68];
    void* field_0x2e0;        // 0x2e0
};

struct UnkSamusGun_l859c30 {
    u8 pad_0x0[0x30];
    UnkSamusGunOwner_l859c30* owner;  // 0x30
    u8 pad_0x38[0x13c];
    f32 charge_limit;  // 0x174
    bool charging;     // 0x178
    u8 pad_0x179[0x3];
    f32 charge_time;   // 0x17c
    u8 pad_0x180[0x20a];
    bool charged;      // 0x38a
};

// The gun's part that the charged spin uses.
struct UnkSpinAttack_l859c30 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x2f8];
    bool spin_attacking;  // 0x330

    // Whether the actor is spinning and the charge doesn't hurt what it touches yet.
    bool CanStart() const {
        return actor && !spin_attacking && actor->field_0x208 &&
               fn_71009e75e8(static_cast<UnkFlagged*>(actor->field_0x208));
    }
};

struct UnkGunComponent_l83e4fc;
void fn_710083e4fc(UnkGunComponent_l83e4fc* self, f32 dt);
void fn_7100859d0c(UnkSamusGun_l859c30* self);

static inline const CGameBBPropID& GetQualifiedId_l859c30(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid;
}

void fn_7100859c30(UnkSamusGun_l859c30* self, f32 dt) {
    fn_710083e4fc(reinterpret_cast<UnkGunComponent_l83e4fc*>(self), dt);
    if (!self->owner->field_0x2e0)
        return;
    if (self->charging) {
        self->charged = self->charge_time >= self->charge_limit;
        if (self->charge_time >= self->charge_limit &&
            reinterpret_cast<const UnkSpinAttack_l859c30*>(self)->CanStart()) {
            if (UnkInventory* inventory = self->owner->inventory) {
                if (!fn_71011428bc(inventory, GetQualifiedId_l859c30(g_unk_717275a918)))
                    fn_7100859d0c(self);
            }
        }
    } else {
        self->charged = false;
    }
}
