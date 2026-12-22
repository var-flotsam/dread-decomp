// Dropped-item manager's unit (2562): the box around the active slots' positions, each widened by 100
// on x and y; returns whether any slot was active. Names and layouts are placeholders.
#include "types.h"

#include "base/math/Vector3.h"

using base::math::Vector3;

struct UnkSlot_le2d4ec {
    u8 pad_0x0[0x75];
    bool active;  // 0x75
    u8 pad_0x76[6];
    Vector3 position;  // 0x7c
    u8 pad_0x88[0xf0 - 0x88];
};
static_assert(sizeof(UnkSlot_le2d4ec) == 0xf0, "size");

struct UnkSlotManager_le2d4ec {
    u8 pad_0x0[0x8];
    UnkSlot_le2d4ec slots[128];  // 0x8
};
static_assert(__builtin_offsetof(UnkSlotManager_le2d4ec, slots[0].position) == 0x84, "position");

inline Vector3 Add(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vector3 Subtract(const Vector3& a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct UnkBox_le2d4ec {
    Vector3 min;
    Vector3 max;

    void Include(const Vector3& p) {
        min.x = min.x < p.x ? min.x : p.x;
        min.y = min.y < p.y ? min.y : p.y;
        min.z = min.z < p.z ? min.z : p.z;
        max.x = max.x > p.x ? max.x : p.x;
        max.y = max.y > p.y ? max.y : p.y;
        max.z = max.z > p.z ? max.z : p.z;
    }
};

bool fn_7100e2d4ec(UnkSlotManager_le2d4ec* self, UnkBox_le2d4ec* box) {
    const Vector3 extent(100.0f, 100.0f, 0.0f);
    bool any = false;
    for (u32 i = 0; i < 128; ++i) {
        UnkSlot_le2d4ec& slot = self->slots[i];
        if (!slot.active) {
            continue;
        }
        const Vector3 high = Add(slot.position, extent);
        if (!any) {
            box->min = high;
            box->max = Subtract(slot.position, extent);
        } else {
            box->Include(high);
            box->Include(Subtract(slot.position, extent));
        }
        any = true;
    }
    return any;
}
