// GUI::CMapMenuController's unit (1689): selects the marker after or before the selected one, or the one nearest
// to the middle of the map when none is selected, and moves the map onto it. Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;

struct UnkMapMenuController;
struct UnkMapMenuController_ovb0203;
struct UnkRecordTable_le91018;
struct UnkKeyHolder_le91018;
void* fn_7100e91018(UnkRecordTable_le91018* self, UnkKeyHolder_le91018** keyRef, u32 index);
// The base handler takes a flag here, where src/game/GUI/CMapMenuController_3.cpp passes an argument pointer: the
// same symbol under a flag signature.
void fn_7100b43b30_flag(UnkMapMenuController* self, const CStrId* id, u32 flag) asm("_Z13fn_7100b43b30P20UnkMapMenuControllerPKN4base6global6CStrIdEPv");

struct UnkMapRect_lb3cf40 {
    CVector2D min;
    CVector2D max;

    CVector2D Center() const { return (min + max) * 0.5f; }
};

struct UnkMapRecord_lb3cf40 {
    u8 pad_0x0[0x8];
    CVector2D position;      // 0x8
    UnkMapRect_lb3cf40 box;  // 0x10
};

struct UnkMap_lb3cf40 {
    u8 pad_0x0[0xd63d30];
    UnkMapRect_lb3cf40 view;  // 0xd63d30

    UnkMapRecord_lb3cf40* Record(const base::UnkStrIdMember* id) {
        return static_cast<UnkMapRecord_lb3cf40*>(
            fn_7100e91018(reinterpret_cast<UnkRecordTable_le91018*>(this),
                          reinterpret_cast<UnkKeyHolder_le91018**>(const_cast<base::UnkStrIdMember*>(id)), 0));
    }
};

struct UnkMapMenuMarkers_lb3cf40 {
    u8 pad_0x0[0x4a8];
    CStrId selected;  // 0x4a8
    u8 pad_0x4b0[0x4];
    bool field_0x4b4;
    u8 pad_0x4b5[0x618 - 0x4b5];
    u8 label[0x2d8];                                           // 0x618
    base::global::CRntVector<base::UnkStrIdMember> markers;  // 0x8f0

    s32 IndexOf(const CStrId& id) const {
        for (u32 i = 0; i < markers.count; ++i)
            if (markers.data[i].data == id.data)
                return i;
        return -1;
    }

    void Select(const CStrId* id) {
        fn_7100b43b30_flag(reinterpret_cast<UnkMapMenuController*>(this), id, 0);
        field_0x4b4 = true;
        if (id->data == &g_string_pool->empty)
            fn_7100eb7358(label, 0, 1);
    }
};
static_assert(__builtin_offsetof(UnkMapMenuMarkers_lb3cf40, markers) == 0x8f0, "UnkMapMenuMarkers_lb3cf40 layout");

// Sets `index` to the marker nearest to `point`, and leaves it when there are no markers.
inline void FindNearest_lb3cf40(UnkMap_lb3cf40* map, base::global::CRntVector<base::UnkStrIdMember>& markers,
                                const CVector2D& point, s32& index) {
    f32 nearest = __FLT_MAX__;
    for (u32 i = 0; i < markers.count; ++i) {
        const f32 distance = LengthSq(map->Record(fn_71000ce740(&markers, i))->position - point);
        if (distance < nearest) {
            nearest = distance;
            index = i;
        }
    }
}

void fn_7100b3cf40(UnkMapMenuController_ovb0203* controller, bool backwards) {
    UnkMapMenuMarkers_lb3cf40* self = reinterpret_cast<UnkMapMenuMarkers_lb3cf40*>(controller);
    UnkMap_lb3cf40* map = reinterpret_cast<UnkMap_lb3cf40*>(fn_7100e8d8b0());
    base::global::CRntVector<base::UnkStrIdMember>& markers = self->markers;
    s32 index = self->IndexOf(self->selected);
    if (index >= 0) {
        index += backwards ? -1 : 1;
        if (index < 0)
            index += markers.count;
        else if (index == static_cast<s32>(markers.count))
            index = 0;
    } else {
        FindNearest_lb3cf40(map, markers, map->view.Center(), index);
    }
    if (index < 0)
        return;
    const UnkMapRecord_lb3cf40* record = map->Record(fn_71000ce740(&markers, index));
    const CVector2D center = record->box.Center();
    fn_7100e910fc(reinterpret_cast<UnkMapData*>(map), &center);
    self->Select(reinterpret_cast<const CStrId*>(fn_71000ce740(&markers, index)));
}
