// CTakumakuAIComponent's unit: the damage handler. It takes the attack's id, damage and kind from the owner's
// attack component, and cancels a hit from behind unless the owner is frozen. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CFrozenComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkRefObject.h"
#include "reflected/CCharClassTakumakuAllowSpikesTrack.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;
using base::reflection::ReflectedObject;

// The damage being handled.
struct UnkTakumakuDamage_l6d49e4 {
    u8 pad_0x0[0x60];
    void* source;     // 0x60
    u8 settings[0x30];  // 0x68
    void* other;      // 0x98
    u8 pad_0xa0[0x18];
    CStrId attackId;  // 0xb8
    u8 pad_0xc0[8];
    s32 kind;  // 0xc8
};
static_assert(__builtin_offsetof(UnkTakumakuDamage_l6d49e4, kind) == 0xc8, "layout");

// A counted handle that fn_71006d4d4c fills (no initializer: the query is built by that call).
struct UnkTakumakuRef_l6d49e4 {
    UnkRefObject* ptr;

    ~UnkTakumakuRef_l6d49e4() {
        if (UnkRefObject* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// The query handed to the attack component (built by fn_71006d4d4c): the two handles and the settings.
struct UnkTakumakuQuery_l6d49e4 {
    UnkTakumakuRef_l6d49e4 owner;
    UnkTakumakuRef_l6d49e4 other;
    u32 settings[13];
};

void fn_71006d4d4c(UnkTakumakuQuery_l6d49e4* self, void* source, const u8* settings, void* other);

// What the attack component answers: the attack's id, its kind (0x7fffffff: none) and its damage
// (negative: the id's default).
struct UnkTakumakuHit_l6d49e4 {
    CStrId id;
    s32 kind;
    f32 damage;

    UnkTakumakuHit_l6d49e4() : id(CStrId::Empty()), kind(0x7fffffff), damage(-1.0f) {}
};

struct UnkTakumakuAttack_l6d49e4 : ReflectedObject {
    u8 pad_0x8[0x50];
    CStrId id;  // 0x58
};

struct UnkTakumakuAttackSlot_l6d49e4 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkTakumakuActor_l6d49e4 {
    u8 pad_0x0[0x38];
    u8 transform[0xc];  // 0x38
    u8 pad_0x44[0x184];
    void* field_0x1c8;
    u8 pad_0x1d0[0x30];
    void* field_0x200;
    u8 pad_0x208[0x18];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x30];
    UnkTakumakuAttackSlot_l6d49e4* attack;  // 0x258
    u8 pad_0x260[0x68];
    void* frozen;  // 0x2c8
};
static_assert(__builtin_offsetof(UnkTakumakuActor_l6d49e4, attack) == 0x258, "layout");
static_assert(__builtin_offsetof(UnkTakumakuActor_l6d49e4, frozen) == 0x2c8, "layout");

struct UnkTakumakuAI_l6d49e4 {
    u8 pad_0x0[0x30];
    UnkTakumakuActor_l6d49e4* owner;  // 0x30
    u8 pad_0x38[0x14698];
    u8 field_0x146d0[8];
};

bool fn_71006d01fc(void* self);
bool fn_71011368a0(UnkTakumakuAttackSlot_l6d49e4* slot, UnkTakumakuQuery_l6d49e4* query, UnkTakumakuHit_l6d49e4* hit);
Vector3 fn_7101158fa0(void* component, UnkTakumakuDamage_l6d49e4* damage);
Vector3 fn_71010d8590(void* component, const Vector3& point, UnkTakumakuDamage_l6d49e4* damage);

// The front axis of a transform (column 2 of its matrix).
static inline Vector3 Front_l6d49e4(const base::math::Matrix44& m) {
    const Vector3 column(m.m[2], m.m[6], m.m[10]);
    return Vector3(column);
}

void fn_71006d49e4(UnkTakumakuAI_l6d49e4* self, void* arg, UnkTakumakuDamage_l6d49e4* damage) {
    fn_7101105c90(reinterpret_cast<UnkKraidAI2*>(self), arg, reinterpret_cast<UnkKraidRequest*>(damage));
    UnkTakumakuActor_l6d49e4* owner = self->owner;
    bool onSpikes = owner && owner->animation &&
                    fn_710117b348(owner->animation, CCharClassTakumakuAllowSpikesTrack::refl_GetClass());
    if (!onSpikes && fn_71006d01fc(self->field_0x146d0)) {
        UnkTakumakuAttackSlot_l6d49e4* slot = self->owner->attack;
        if (slot) {
            ReflectedObject* component = slot->component;
            if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710078a054())) {
                UnkTakumakuQuery_l6d49e4 query;
                fn_71006d4d4c(&query, damage->source, damage->settings, damage->other);
                UnkTakumakuHit_l6d49e4 hit;
                bool found = fn_71011368a0(slot, &query, &hit);
                const CStrId& id = found && hit.id.data != &g_string_pool->empty
                                       ? hit.id
                                       : static_cast<UnkTakumakuAttack_l6d49e4*>(component)->id;
                damage->attackId.ReleaseAndTake(CStrId(id));
                if (found) {
                    fn_71008c1538(reinterpret_cast<UnkRequest*>(damage),
                                  hit.damage < 0.0f ? fn_7100789f5c(&damage->attackId) : hit.damage);
                    damage->kind = hit.kind == 0x7fffffff ? 0 : hit.kind;
                } else {
                    fn_71008c1538(reinterpret_cast<UnkRequest*>(damage), fn_7100789f5c(&damage->attackId));
                    damage->kind = 0;
                }
            }
        }
    }

    if (damage->kind == 0)
        return;
    void* frozen = self->owner->frozen;
    bool canTurn = frozen ? !fn_71007f9f20(frozen) : true;
    UnkTakumakuActor_l6d49e4* target = reinterpret_cast<UnkTakumakuActor_l6d49e4*>(
        fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner)));
    if (!target)
        return;
    const base::math::Matrix44& m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->transform));
    const Vector3 forward = Front_l6d49e4(m);
    Vector3 direction = forward;
    if (target->field_0x1c8 && target->field_0x200)
        direction = fn_71010d8590(target->field_0x200, fn_7101158fa0(target->field_0x1c8, damage), damage);
    if (canTurn && !(forward.x * direction.x + forward.y * direction.y + forward.z * direction.z >= 0.0f))
        damage->kind = 0;
}
