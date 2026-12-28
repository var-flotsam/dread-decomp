// CAutsniperShootAttack unit: the step of aiming mode 0: takes the target position, checks that the shot is
// blocked and out of reach of where the movement already goes, then fires, locks or re-aims.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CAutsniperShootAttack.h"
#include "game/CEnemyMovement.h"
#include "types.h"

struct UnkAutsniperShootAttack_ovb0122;
// The original's unit defines both, so the compiler knows they don't keep `out`; noescape says so here.
void fn_71003d49f0(UnkAutsniperShootAttack_ovb0122* self, u8* __attribute__((noescape)) out);
void fn_71003d4864(UnkAutsniperShootAttack_ovb0122* self, u8* __attribute__((noescape)) out);
void fn_71003d57dc(UnkAutsniperShootAttack_ovb0122* self);
base::math::Vector3 fn_71003d4300(UnkAutsniperShootAttack_ovb0122* self, bool* wait, bool* fire);

struct UnkAutsniperMovement_l3d415c {
    u8 pad_0x0[0x974];
    f32 position_x;  // 0x974
    f32 position_y;  // 0x978
};

struct UnkAutsniperOwner_l3d415c {
    u8 pad_0x0[0x218];
    UnkAutsniperMovement_l3d415c* movement;  // 0x218
    u8 pad_0x220[0x20];
    void* ai;  // 0x240, a CAutsniperAIComponent
};

struct UnkAutsniperAttack_l3d415c {
    void** vtable;
    UnkAutsniperOwner_l3d415c* owner;  // 0x8
    u8 pad_0x10[0x48];
    u8 field_0x58[0xc];
    u8 pad_0x64[0x64];
    f32 field_0xc8;
};

inline bool CallVf448_l3d415c(void* ai, void* out) {
    using Fn = bool (*)(void*, u32, const base::math::CVector2D*, const base::math::CVector2D*, u32, u32, void*, void*);
    return (*reinterpret_cast<Fn**>(ai))[0x448 / 8](ai, 1, &g_unk_7101647780, &g_unk_7101647780, 3, 7, nullptr, out);
}

inline bool IsWithin(f32 value, f32 center, f32 range) {
    return center - range <= value && center + range >= value;
}

// False when the movement is in state 1 and already goes to `target`.
inline bool IsAwayFromTarget(UnkAutsniperMovement_l3d415c* movement, base::math::Vector3 target) {
    if (fn_71010cc3a4(movement) == 1) {
        if (IsWithin(target.x, movement->position_x, 10.0f) && IsWithin(target.y, movement->position_y, 10.0f) &&
            IsWithin(target.z, 0.0f, 10.0f))
            return false;
    }
    return true;
}

inline void SendAim(UnkAutsniperShootAttack_ovb0122* self, base::math::Vector3 aim, u32 release) {
    fn_71003d5450(reinterpret_cast<UnkSelf_71003d5a14*>(self), reinterpret_cast<const UnkVec3_71003d5a14*>(&aim), release);
}

void fn_71003d415c(UnkAutsniperShootAttack_ovb0122* self) {
    UnkAutsniperAttack_l3d415c* attack = reinterpret_cast<UnkAutsniperAttack_l3d415c*>(self);
    bool wait = false;
    bool fire = false;
    base::math::Vector3 target = fn_71003d4300(self, &wait, &fire);
    u8 blocked = true;
    fn_71003d4864(self, &blocked);
    if (blocked)
        fn_71003d49f0(self, &blocked);
    if (blocked)
        blocked = IsAwayFromTarget(attack->owner->movement, target);
    bool hit = CallVf448_l3d415c(attack->owner->ai, attack->field_0x58);
    if (fire && blocked) {
        SendAim(self, target, 1);
    } else if (hit && blocked == 0) {
        fn_71003d57dc(self);
    } else if (!wait || attack->field_0xc8 == 0.0f) {
        SendAim(self, target, 0);
    }
}
