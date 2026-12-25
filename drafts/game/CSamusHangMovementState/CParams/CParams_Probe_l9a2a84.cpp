// CSamusHangMovementState::CParams unit (unit 1463): finds the kind-6 entry of the owner's list and runs
// fn_71009eb240 on the movement with the entry's position and its negated direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

using base::math::Vector3;

struct UnkHangEntry_l9a2a84 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
    u8 pad_0x14[0x19c - 0x14];
    Vector3 position;   // 0x19c
    Vector3 direction;  // 0x1a8
};

struct __attribute__((packed)) UnkHangList_l9a2a84 {
    u8 pad_0x0[0x20];
    u32 count;                        // 0x20
    UnkHangEntry_l9a2a84* entries[1];  // 0x24

    UnkHangEntry_l9a2a84** begin() { return entries; }
    UnkHangEntry_l9a2a84** end() { return entries + count; }

    UnkHangEntry_l9a2a84* Find(s32 kind) {
        for (UnkHangEntry_l9a2a84* entry : *this) {
            if (entry->kind == kind)
                return entry;
        }
        return nullptr;
    }
};

struct UnkHangMovement_l9a2a84;

struct UnkHangState_l9a2a84 {
    void* vtable;
    UnkHangList_l9a2a84* list;  // 0x8
    u8 pad_0x10[0x38 - 0x10];
    UnkHangMovement_l9a2a84* movement;  // 0x38
};

bool fn_71009eb240(UnkHangMovement_l9a2a84* movement, const Vector3& position, const Vector3& direction,
                   Vector3& out_a, Vector3& out_b, Vector3& out_c, void* extra_a, void* extra_b);

static inline Vector3 Negated(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

bool fn_71009a2a84(UnkHangState_l9a2a84* self) {
    UnkHangList_l9a2a84* list = self->list;
    if (!list)
        return false;
    UnkHangEntry_l9a2a84* entry = list->Find(6);
    if (!entry)
        return false;
    Vector3 position = entry->position;
    Vector3 out_a(0.0f, 0.0f, 0.0f);
    Vector3 out_b(0.0f, 0.0f, 0.0f);
    Vector3 out_c(0.0f, 0.0f, 0.0f);
    return fn_71009eb240(self->movement, position, Negated(entry->direction), out_a, out_b, out_c, nullptr,
                         nullptr);
}
