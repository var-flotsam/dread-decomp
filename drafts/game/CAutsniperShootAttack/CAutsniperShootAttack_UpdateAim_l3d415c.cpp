// CAutsniperShootAttack unit: the step of aiming mode 0: takes the target position, checks that the shot is
// free and locks, shoots or re-aims. Names and layouts are placeholders.
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CAutsniperShootAttack.h"
#include "game/CEnemyMovement.h"
#include "types.h"

struct UnkAutsniperShootAttack_ovb0122;
void fn_71003d49f0(UnkAutsniperShootAttack_ovb0122* self, u8* out);
void fn_71003d4864(UnkAutsniperShootAttack_ovb0122* self, u8* out);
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

inline bool IsAtTarget(UnkAutsniperMovement_l3d415c* movement, base::math::Vector3 target) {
    if (fn_71010cc3a4(movement) == 1 && IsWithin(target.x, movement->position_x, 10.0f) &&
        IsWithin(target.y, movement->position_y, 10.0f) && IsWithin(target.z, 0.0f, 10.0f))
        return true;
    return false;
}

inline void SendAim(UnkAutsniperShootAttack_ovb0122* self, base::math::Vector3 aim, u32 release) {
    fn_71003d5450(reinterpret_cast<UnkSelf_71003d5a14*>(self), reinterpret_cast<const UnkVec3_71003d5a14*>(&aim), release);
}

void fn_71003d415c(UnkAutsniperShootAttack_ovb0122* self) {
    UnkAutsniperAttack_l3d415c* attack = reinterpret_cast<UnkAutsniperAttack_l3d415c*>(self);
    bool wait = false;
    bool fire = false;
    base::math::Vector3 target = fn_71003d4300(self, &wait, &fire);
    u8 ready = 1;
    fn_71003d4864(self, &ready);
    if (ready) {
        fn_71003d49f0(self, &ready);
        if (ready)
            ready = IsAtTarget(attack->owner->movement, target) ? 0 : 1;
    }
    bool hit = CallVf448_l3d415c(attack->owner->ai, attack->field_0x58);
    if (fire && ready) {
        SendAim(self, target, 1);
    } else if (hit & !ready) {
        fn_71003d57dc(self);
    } else if (!wait || attack->field_0xc8 == 0.0f) {
        SendAim(self, target, 0);
    }
}
