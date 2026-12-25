// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/CLifeComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "base/UnkPooledStrId.h"
#include "game/UnkTUProperty.h"

struct UnkLifeOwner_710115fd10 {
    u8 pad_0x0[0x270];
    UnkInventory* field_0x270;  // 0x270
};

struct UnkLifeComponent_710115fd10 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168(f32 value, bool flag);
    virtual void vf_0x170(f32 value);

    u8 pad_0x8[0x28];
    UnkLifeOwner_710115fd10* field_0x30;  // 0x30
    u8 pad_0x38[0x18];
    f32 field_0x50;  // 0x50
};

// The item's qualified id, built on first use.
static inline const CGameBBPropID& BuiltItemQualifiedId(UnkPropertyEx<>& item) {
    CGameBBPropID& id = ItemQualifiedId(item);
    if (id.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&id, ItemSource(item), base::global::CStrId::Empty());
    return id;
}

void fn_710115fd10(UnkLifeComponentFull_ovb0000* component) {
    UnkLifeComponent_710115fd10* self = reinterpret_cast<UnkLifeComponent_710115fd10*>(component);
    UnkInventory* inventory = self->field_0x30->field_0x270;
    if (inventory) {
        f32 max = fn_7101142988(inventory, BuiltItemQualifiedId(g_unk_717275a058), 0.0f);
        f32 current = fn_7101142988(inventory, BuiltItemQualifiedId(g_unk_717275a118), max);
        self->vf_0x170(max);
        self->vf_0x168(current, false);
    } else {
        self->vf_0x168(self->field_0x50, true);
    }
}
