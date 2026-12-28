// Dropped-item manager's unit (2562): the box around the active slots' positions, each widened by 100
// on x and y; returns whether any slot was active.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

using base::math::Vector3;

struct UnkSlot_le2d4ec {
    u8 pad_0x0[0x75];
    bool active;  // 0x75
    u8 pad_0x76[6];
    Vector3 position;  // 0x7c
    u8 pad_0x88[0xf0 - 0x88];

    Vector3 Position() const { return position; }
};
static_assert(sizeof(UnkSlot_le2d4ec) == 0xf0, "size");

struct UnkSlotManager_le2d4ec {
    u8 pad_0x0[0x8];
    UnkSlot_le2d4ec slots[128];  // 0x8
};

inline Vector3 Add(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vector3 Subtract(const Vector3& a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct UnkBox_le2d4ec {
    Vector3 min;
    Vector3 max;

    void Set(const Vector3& low, const Vector3& high) {
        min = low;
        max = high;
    }

    void Include(const Vector3& p) {
        const f32 low_x = min.x < p.x ? min.x : p.x;
        const f32 low_y = min.y < p.y ? min.y : p.y;
        const f32 low_z = min.z < p.z ? min.z : p.z;
        const f32 high_x = max.x > p.x ? max.x : p.x;
        const f32 high_y = max.y > p.y ? max.y : p.y;
        const f32 high_z = max.z > p.z ? max.z : p.z;
        min.x = low_x;
        min.y = low_y;
        min.z = low_z;
        max.x = high_x;
        max.y = high_y;
        max.z = high_z;
    }
};

bool fn_7100e2d4ec(UnkSlotManager_le2d4ec* self, UnkBox_le2d4ec* box) {
    const Vector3 extent(100.0f, 100.0f, 0.0f);
    bool any = false;
    for (u32 i = 0; i < 128; ++i) {
        const UnkSlot_le2d4ec& slot = self->slots[i];
        if (!slot.active)
            continue;
        if (!any) {
            box->Set(Add(slot.Position(), extent), Subtract(slot.Position(), extent));
        } else {
            box->Include(Add(slot.Position(), extent));
            box->Include(Subtract(slot.Position(), extent));
        }
        any = true;
    }
    return any;
}
