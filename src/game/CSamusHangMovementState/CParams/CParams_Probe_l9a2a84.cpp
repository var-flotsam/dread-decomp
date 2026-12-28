// CSamusHangMovementState::CParams unit (unit 1463): finds the kind-6 entry of the owner's list and runs
// fn_71009eb240 on the movement with the entry's position and its negated direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/math/Vector3.h"
#include "types.h"

using base::math::Vector3;

struct UnkHangEntry_l9a2a84 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
    u8 pad_0x14[0x19c - 0x14];
    Vector3 position;   // 0x19c
    Vector3 direction;  // 0x1a8
};

struct UnkHangList_l9a2a84 {
    u8 pad_0x0[0x20];
    base::UnkCountedArray<UnkHangEntry_l9a2a84*, 8> entries;  // 0x20
};

struct CSamusHangMovementState;
struct UnkHangMovement_l9a2a84;

struct UnkHangState_l9a2a84 {
    void* vtable;
    UnkHangList_l9a2a84* list;  // 0x8
    u8 pad_0x10[0x38 - 0x10];
    UnkHangMovement_l9a2a84* movement;  // 0x38
};

bool fn_71009eb240(UnkHangMovement_l9a2a84* movement, const Vector3& position, const Vector3& direction,
                   Vector3& out_a, Vector3& out_b, Vector3& out_c, void* extra_a, void* extra_b);

inline Vector3 Negated(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

bool fn_71009a2a84(CSamusHangMovementState* state) {
    UnkHangState_l9a2a84* self = reinterpret_cast<UnkHangState_l9a2a84*>(state);
    bool result = false;
    UnkHangList_l9a2a84* list = self->list;
    if (list) {
        UnkHangEntry_l9a2a84* entry = base::FindState(list->entries, 6);
        if (entry) {
            Vector3 position = entry->position;
            Vector3 out_a(0.0f, 0.0f, 0.0f);
            Vector3 out_b(0.0f, 0.0f, 0.0f);
            Vector3 out_c(0.0f, 0.0f, 0.0f);
            result = fn_71009eb240(self->movement, position, Negated(entry->direction), out_a, out_b, out_c,
                                   nullptr, nullptr);
        }
    }
    return result;
}
