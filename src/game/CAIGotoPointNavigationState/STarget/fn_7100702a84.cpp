// CAIGotoPointNavigationState::SEntityTarget (reflection: size 0x20, parent SPointTarget): its
// copy constructor (fn_7100702a84) and move constructor (fn_7100702b18), both the implicit copy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"

#include <new>

// Three floats copied one by one without type-based alias info (each a 4-byte memcpy), so the
// store of the base vtable before them stays.
struct UnkVec3_7100702a84 {
    f32 x, y, z;

    UnkVec3_7100702a84(const UnkVec3_7100702a84& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

struct SPointTarget {
    virtual ~SPointTarget();
    UnkVec3_7100702a84 field_0x8;
};

struct SEntityTarget : SPointTarget {
    ~SEntityTarget() override;
    UnkAttackRefPtr field_0x18;
};

void fn_7100702a84(SEntityTarget* self, const SEntityTarget* other) {
    new (self) SEntityTarget(*other);
}

void fn_7100702b18(SEntityTarget* self, const SEntityTarget* other) {
    new (self) SEntityTarget(*other);
}
