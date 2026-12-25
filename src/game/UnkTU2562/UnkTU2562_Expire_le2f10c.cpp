// Unit 2562 (CLogicDroppedItemManager): walks the dropped-item slots and, for each active one
// inside the given area, refreshes its timer or expires it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "game/CPickable.h"
#include "types.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"

struct UnkDroppedItem_le2f10c {
    u8 pad_0x0[0x4c];
    f32 field_0x4c;
    f32 field_0x50;
    f32 field_0x54;
    u8 pad_0x58[0x1d];
    bool field_0x75;
    u8 pad_0x76[0x34];
    bool field_0xaa;
    u8 pad_0xab[0x45];
};
static_assert(sizeof(UnkDroppedItem_le2f10c) == 0xf0, "UnkDroppedItem_le2f10c size");

struct UnkDroppedItemList_le2f10c {
    u8 pad_0x0[0x8];
    UnkDroppedItem_le2f10c items[128];
};

struct UnkArea_le2f10c {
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
    virtual bool Contains(const base::math::CVector2D* point);
};

struct UnkShape;
struct UnkPickable_lf062e8;
struct UnkDropSlot_ovb0208;

base::math::Vector3 fn_7100f062e8(UnkPickable_lf062e8*);

void fn_7100e2f10c(void* manager, UnkShape* shape) {
    UnkDroppedItemList_le2f10c* self = static_cast<UnkDroppedItemList_le2f10c*>(manager);
    UnkArea_le2f10c* area = reinterpret_cast<UnkArea_le2f10c*>(shape);
    for (UnkDroppedItem_le2f10c& item : self->items) {
        if (!item.field_0x75 || !item.field_0xaa)
            continue;
        base::math::CVector2D point;
        base::math::Vector3 pos = fn_7100f062e8(reinterpret_cast<UnkPickable_lf062e8*>(&item));
        fn_710007b430(&point, reinterpret_cast<const base::math::CVector3D*>(&pos));
        if (!area->Contains(&point))
            continue;
        if (item.field_0x54 > 0.0f) {
            item.field_0x4c = item.field_0x54;
        } else if (item.field_0x50 > 0.0f) {
            item.field_0x4c = item.field_0x50;
        } else {
            UnkDropSlot_ovb0208* slot = reinterpret_cast<UnkDropSlot_ovb0208*>(&item);
            fn_7100f05fb4(slot, false);
            fn_7100f05cc8(slot);
        }
    }
}
