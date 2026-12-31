// CDredhedAttackComponent's unit (tools/tu_map.py unit 776): the hit handler. When the hit's collider is a
// CCollisionComponent whose owner is floor-sliding (and not vulnerable to it) or morphing (+0x210 or the
// converting track) with its movement's +0xf9 clear, and the attacker's animation does not allow flag 0x200
// (fn_7101178aec), the hit is ignored; otherwise the base handler (fn_7101137c8c) takes it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkAnimationComponent.h"
#include "reflected/CCharClassVulnerableToFloorSlideAvoidableAttacksTrack.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkEmmyAttackComponent_A3_b64;
struct UnkTileHit_A3_b64;
u8 fn_7101137c8c(UnkEmmyAttackComponent_A3_b64* self, UnkTileHit_A3_b64* hit);
struct UnkAnimComp_l178aec;
bool fn_7101178aec(UnkAnimComp_l178aec* self, const u32* mask);

struct UnkDredhedMovement_l4e8374 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

struct UnkDredhedTarget_l4e8374 {
    u8 pad_0x0[0x1f0];
    UnkDredhedMovement_l4e8374* movement;  // 0x1f0
    u8 pad_0x1f8[0x18];
    void* field_0x210;
    u8 pad_0x218[0x8];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkDredhedCollision_l4e8374 : ReflectedObject {
    u8 pad_0x8[0x28];
    UnkDredhedTarget_l4e8374* owner;  // 0x30
};

struct UnkDredhedCollider_l4e8374 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkDredhedHitInfo_l4e8374 {
    u8 pad_0x0[0x10];
    UnkDredhedCollider_l4e8374* collider;  // 0x10
};

struct UnkDredhedHit_l4e8374 {
    u8 pad_0x0[0x10];
    UnkDredhedHitInfo_l4e8374* info;  // 0x10
};

struct UnkDredhedAttack_l4e8374 {
    u8 pad_0x0[0x30];
    UnkDredhedTarget_l4e8374* owner;  // 0x30
};

// The base attack component's hit handler.
static inline u8 Base(UnkDredhedAttack_l4e8374* self, UnkDredhedHit_l4e8374* hit) {
    return fn_7101137c8c(reinterpret_cast<UnkEmmyAttackComponent_A3_b64*>(self),
                         reinterpret_cast<UnkTileHit_A3_b64*>(hit));
}

// Whether the animation allows every one of `bits`.
static inline bool HasFlags_l4e8374(UnkAnimationComponent* animation, u32 bits) {
    alignas(8) u32 flags = bits;
    return fn_7101178aec(reinterpret_cast<UnkAnimComp_l178aec*>(animation), &flags);
}

u8 fn_71004e8374(UnkDredhedAttack_l4e8374* self, UnkDredhedHit_l4e8374* hit) {
    ReflectedObject* component = hit->info->collider->component;
    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44())) {
        UnkDredhedTarget_l4e8374* target = static_cast<UnkDredhedCollision_l4e8374*>(component)->owner;
        UnkAnimationComponent* animation = target->animation;
        UnkAnimationComponent* own = self->owner->animation;
        bool sliding = fn_710117b348(animation, fn_7100cf919c()) && !fn_710117b348(animation, CCharClassVulnerableToFloorSlideAvoidableAttacksTrack::refl_GetClass());
        bool morphing = (target->field_0x210 || fn_710117b348(animation, fn_7100cf2ae8())) &&
                        !target->movement->field_0xf9;
        if (animation && own) {
            if (!HasFlags_l4e8374(own, 0x200) && (sliding || morphing))
                return 0;
        }
    }
    return Base(self, hit);
}
