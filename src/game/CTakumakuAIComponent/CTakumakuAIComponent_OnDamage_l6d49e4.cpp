// CTakumakuAIComponent's unit: the damage handler. During the dash attack without spikes, the attack component gives
// the damage's source, amount and kind; then a hit that pushes the target back does nothing unless the owner is
// frozen.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttackComponent.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CFrozenComponent.h"
#include "game/CTakumakuAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2702.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassTakumakuAllowSpikesTrack.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkPlayerLife_l167aec;
struct UnkHit_l167aec;
struct UnkTU2689Speed;
struct UnkTU2689SpeedFacing;
struct UnkTU2689SpeedInput;
base::math::Vector3 fn_7101158fa0(UnkPlayerLife_l167aec* self, UnkHit_l167aec* hit);
base::math::Vector3 fn_71010d8590(UnkTU2689Speed*, const UnkTU2689SpeedFacing*, const UnkTU2689SpeedInput*);

// The damage being handled.
struct UnkTakumakuDamage_l6d49e4 {
    u8 pad_0x0[0x60];
    UnkWeakTarget* collider;  // 0x60
    u8 settings[0x30];        // 0x68
    UnkWeakTarget* other;     // 0x98
    u8 pad_0xa0[0x18];
    CStrId source;  // 0xb8
    u8 pad_0xc0[8];
    s32 kind;  // 0xc8
};
static_assert(__builtin_offsetof(UnkTakumakuDamage_l6d49e4, kind) == 0xc8, "layout");

// A counted reference to a weak handle, dropped when it goes out of scope.
struct UnkTakumakuRef_l6d49e4 {
    WeakHandle* handle;

    ~UnkTakumakuRef_l6d49e4() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
};

// What fn_71006d4d4c builds: weak references to the collider and the other object, and the settings.
struct UnkTakumakuRequest_l6d49e4 {
    UnkTakumakuRef_l6d49e4 owner;
    UnkTakumakuRef_l6d49e4 other;
    u8 settings[0x38];
};

struct UnkAttackComponent_l1368a0;
struct UnkHit_l1368a0;
struct UnkDamageSource_l1368a0;

// What the attack component answers: the source, its kind (0x7fffffff: none) and its amount (negative: the source's
// own).
struct UnkTakumakuAnswer_l6d49e4 {
    CStrId source;
    s32 kind;
    f32 amount;

    UnkTakumakuAnswer_l6d49e4() : source(CStrId::Empty()), kind(0x7fffffff), amount(-1.0f) {}
};

struct UnkTakumakuAttackClass_l6d49e4 {
    u8 pad_0x0[0x58];
    CStrId default_source;  // 0x58
};

struct UnkTakumakuAttack_l6d49e4 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
};

struct UnkTakumakuAI_l6d49e4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x146d0 - 0x38];
    u8 dash_attack[8];  // 0x146d0: a CTakumakuDashAttack
};

bool fn_71006d01fc(void* self);

// The target of the damage: its life and its movement.
struct UnkTakumakuTarget_l6d49e4 {
    u8 pad_0x0[0x1c8];
    UnkPlayerLife_l167aec* life;  // 0x1c8
    u8 pad_0x1d0[0x30];
    UnkTU2689Speed* movement;  // 0x200
};

// The front axis of a transform (column 2 of its matrix).
inline Vector3 Front_l6d49e4(const base::math::Matrix44& m) { return Vector3(m.m[2], m.m[6], m.m[10]); }

inline f32 Dot_l6d49e4(const Vector3& a, const Vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

static inline bool AllowsSpikes(UnkActor* owner) {
    if (!owner)
        return false;
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(owner->field_0x220);
    return animation && fn_710117b348(animation, CCharClassTakumakuAllowSpikesTrack::refl_GetClass());
}

// The attack component's class as a CCharClassAttackComponent, else null.
static inline UnkTakumakuAttackClass_l6d49e4* AttackClass(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), fn_710078a054())
               ? reinterpret_cast<UnkTakumakuAttackClass_l6d49e4*>(object)
               : nullptr;
}

// The way the damage pushes something that moves and faces along `facing`.
static inline Vector3 Push(UnkTU2689Speed* movement, const Vector3& facing, UnkTakumakuDamage_l6d49e4* damage) {
    return fn_71010d8590(movement, reinterpret_cast<const UnkTU2689SpeedFacing*>(&facing),
                         reinterpret_cast<const UnkTU2689SpeedInput*>(damage));
}

void fn_71006d49e4(UnkTakumakuAI_l6d49e4* self, void* arg, UnkTakumakuDamage_l6d49e4* damage) {
    UnkRequest* request_base = reinterpret_cast<UnkRequest*>(damage);
    fn_7101105c90(reinterpret_cast<UnkKraidAI2*>(self), arg, reinterpret_cast<UnkKraidRequest*>(damage));
    if (!AllowsSpikes(self->owner) && fn_71006d01fc(self->dash_attack)) {
        if (auto* attack = static_cast<UnkTakumakuAttack_l6d49e4*>(self->owner->field_0x258)) {
            if (UnkTakumakuAttackClass_l6d49e4* attack_class = AttackClass(attack->char_class)) {
                UnkTakumakuRequest_l6d49e4 request;
                fn_71006d4d4c(reinterpret_cast<UnkTakumakuRequest*>(&request), damage->collider,
                              reinterpret_cast<const UnkTakumakuSettings*>(damage->settings), damage->other);
                UnkTakumakuAnswer_l6d49e4 answer;
                bool found = fn_71011368a0(reinterpret_cast<UnkAttackComponent_l1368a0*>(attack),
                                           reinterpret_cast<UnkHit_l1368a0*>(&request),
                                           reinterpret_cast<UnkDamageSource_l1368a0*>(&answer));
                // The attack component's own source when the answer has none.
                damage->source.ReleaseAndTake(found && answer.source.data != &g_string_pool->empty
                                                  ? CStrId(answer.source)
                                                  : attack_class->default_source);
                if (found) {
                    fn_71008c1538(request_base,
                                  answer.amount >= 0.0f ? answer.amount : fn_7100789f5c(&damage->source));
                    damage->kind = answer.kind == 0x7fffffff ? 0 : answer.kind;
                } else {
                    fn_71008c1538(request_base, fn_7100789f5c(&damage->source));
                    damage->kind = 0;
                }
            }
        }
    }

    if (damage->kind == 0)
        return;
    void* frozen = self->owner->field_0x2c8;
    bool blocks = frozen ? !fn_71007f9f20(frozen) : true;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target)
        return;
    const Vector3 front =
        Front_l6d49e4(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)));
    // The way the damage pushes the target; the owner's front when it has no life or no movement to tell.
    Vector3 push = front;
    auto* pushed = reinterpret_cast<const UnkTakumakuTarget_l6d49e4*>(target);
    if (UnkPlayerLife_l167aec* life = pushed->life) {
        if (UnkTU2689Speed* movement = pushed->movement)
            push = Push(movement, fn_7101158fa0(life, reinterpret_cast<UnkHit_l167aec*>(damage)), damage);
    }
    bool pushes_back = !(Dot_l6d49e4(front, push) >= 0.0f);
    bool blocked = pushes_back && blocks;
    if (blocked)
        damage->kind = 0;
}
