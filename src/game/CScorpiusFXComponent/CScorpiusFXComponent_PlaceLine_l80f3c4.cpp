// CScorpiusFXComponent's unit: spreads the component's effects along a line, one step apart: those between the two
// limits are placed and switched on, the others are switched off.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "types.h"

struct UnkScorpiusLine_l80f3c4 {
    u8 pad_0x0[0x48];
    base::math::Vector3 origin;     // 0x48
    base::math::Vector3 direction;  // 0x54
    f32 step;                       // 0x60
    u32 count;                      // 0x64
    UnkFxObject_ovb0041* effects[1];  // 0x68
};

static inline base::math::Vector3 operator*(f32 s, const base::math::Vector3& v) {
    return base::math::Vector3(s * v.x, s * v.y, s * v.z);
}

static inline base::math::Vector3& operator+=(base::math::Vector3& a, const base::math::Vector3& b) {
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    return a;
}

static inline UnkSwitchObject* Switch(UnkFxObject_ovb0041* effect) { return reinterpret_cast<UnkSwitchObject*>(effect); }

void fn_710080f3c4(void* component, f32 from, f32 to) {
    UnkScorpiusLine_l80f3c4* self = static_cast<UnkScorpiusLine_l80f3c4*>(component);
    if (self->step <= 0.01f)
        return;
    for (u64 next = 0; next < self->count;) {
        u64 index = next++;
        UnkFxObject_ovb0041* effect = self->effects[index];
        f32 distance = self->step * (u32)index;
        if (distance < from || distance > to) {
            fn_7100146e60(Switch(effect), false);
        } else {
            base::math::Vector3 position = self->origin;
            position += distance * self->direction;
            fn_7100146dac(Switch(effect), true);
            fn_7100146d84(effect, &position);
            fn_7100146e60(Switch(effect), true);
        }
    }
}
