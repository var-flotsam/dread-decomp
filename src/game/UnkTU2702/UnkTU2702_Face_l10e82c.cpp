// Unit 2702 (hint CAIComponent): lists the owner with the game manager, turns it to face along the
// attack's kind (left or right, up or down, away from or towards its target) keeping its up axis, then
// sends the animation value 2 (hooking the callback fn_71004db7f8 to the tracked object when it is
// taken) and sets the timeline value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector3D;

struct UnkTU2553Manager_le023e8;
struct UnkTU2553ListedObject;
void fn_7100e023e8(UnkTU2553Manager_le023e8* self, UnkTU2553ListedObject* obj);
void fn_71000769f0(base::math::Matrix44* out, const void* a, const void* b, const void* c, const void* d);
void fn_71004db7f8();

extern const f32 g_unk_710164cf5c[3] __attribute__((visibility("hidden")));  // the origin
extern const u64 g_unk_710164cf80;  // the timeline id

struct UnkMovement_l10e82c {
    u8 pad_0x0[0x1c08];
    u8 flags_0x1c08[2];  // byte flags; [1] is cleared here
};

struct UnkAttack_l10e82c {
    u8 pad_0x0[0x46c];
    s32 kind;  // 0x46c: 1 to 4 pick the facing
};

// A listener on an animation: the callback with its context, and the weak handle of what it listens to.
struct UnkAnimLink_l10e82c {
    void* node;          // 0x0
    void* context;       // 0x8
    void (*callback)();  // 0x10
    UnkWeakRef ref;      // 0x18

    // Stops listening to the animation the handle points at, and drops the handle.
    void Detach() {
        if (WeakHandle* h = ref.handle) {
            if (UnkWeakTarget* target = h->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    // Listens to `animation` instead.
    void Attach(UnkWeakTarget* animation) {
        Detach();
        if (animation) {
            fn_7100316018(animation, &ref);
            fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
        }
    }
};

struct UnkSource_l10e82c {
    u8 pad_0x0[0x14724];
    u32 field_0x14724;
};

struct UnkSelf_l10e82c {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x11a8];
    u8 field_0x11e0;
    u8 pad_0x11e1[0x3f3];
    u32 field_0x15d4;
    u8 pad_0x15d8[0x38];
    UnkAttack_l10e82c* attack;  // 0x1610
    u8 pad_0x1618[0x12e80];
    UnkAnimLink_l10e82c link;  // 0x14498
};
static_assert(__builtin_offsetof(UnkSelf_l10e82c, attack) == 0x1610, "UnkSelf_l10e82c layout");
static_assert(__builtin_offsetof(UnkSelf_l10e82c, link) == 0x14498, "UnkSelf_l10e82c layout");

static inline const base::math::Matrix44& Matrix(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

// Column `i` of the actor's matrix: its axis i.
static inline void GetAxis(UnkActor* actor, int i, base::math::Vector3* out) {
    const base::math::Matrix44& m = Matrix(actor);
    *out = base::math::Vector3(m.m[i], m.m[4 + i], m.m[8 + i]);
}

static inline CVector3D Position(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline f32 Dot(const base::math::Vector3& a, const base::math::Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline base::math::Vector3 Cross(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

static inline base::math::Vector3 ToVec3f(const CVector3D& v) {
    return base::math::Vector3(v.x, v.y, v.z);
}

// Turns the actor to `angles` (its virtual slot 0xd8).
static inline void SetAngles(UnkActor* actor, const base::math::Vector3& angles) {
    reinterpret_cast<void (*)(UnkActor*, const base::math::Vector3*, bool)>(actor->vtable[0xd8 / 8])(actor, &angles, true);
}

void fn_710110e82c(UnkSelf_l10e82c* self, UnkSource_l10e82c* source) {
    fn_7100e023e8(reinterpret_cast<UnkTU2553Manager_le023e8*>(g_unk_7101d47310),
                  reinterpret_cast<UnkTU2553ListedObject*>(self->owner));
    if (UnkMovement_l10e82c* movement = static_cast<UnkMovement_l10e82c*>(self->owner->field_0x218))
        movement->flags_0x1c08[1] = 0;

    base::math::Vector3 up;
    GetAxis(self->owner, 1, &up);
    base::math::Vector3 forward;
    GetAxis(self->owner, 2, &forward);

    if (UnkActor* target = fn_7100d7c990(self->owner)) {
        // How far the up axis leans along x: past 0.75 the facing is chosen along y.
        f32 lean = __builtin_fabsf(Dot(up, base::math::Vector3(1.0f, 0.0f, 0.0f)));
        switch (self->attack->kind) {
        case 1:
            if (lean > 0.75f)
                forward = base::math::Vector3(0.0f, target->field_0x54 >= self->owner->field_0x54 ? 1.0f : -1.0f, 0.0f);
            else
                forward = base::math::Vector3(target->field_0x44 >= self->owner->field_0x44 ? 1.0f : -1.0f, 0.0f, 0.0f);
            break;
        case 2:
            forward = ToVec3f(base::math::Normalized(Position(target) - Position(self->owner)));
            break;
        case 3:
            if (lean > 0.75f)
                forward = base::math::Vector3(0.0f, target->field_0x54 >= self->owner->field_0x54 ? -1.0f : 1.0f, 0.0f);
            else
                forward = base::math::Vector3(target->field_0x44 >= self->owner->field_0x44 ? -1.0f : 1.0f, 0.0f, 0.0f);
            break;
        case 4:
            forward = ToVec3f(base::math::Normalized(Position(self->owner) - Position(target)));
            break;
        }
    }

    base::math::Vector3 right = Cross(up, forward);
    forward = Cross(right, up);
    base::math::Matrix44 m;
    fn_71000769f0(&m, &right, &up, &forward, g_unk_710164cf5c);
    UnkActor* owner = self->owner;
    SetAngles(owner, fn_7100076acc(reinterpret_cast<const Transform*>(&m)));

    if (void* animation = self->owner->field_0x220) {
        if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8)) {
            if (UnkSendAction(animation, 0x3951592af38cb532, 0xf4061ff25a2163d6, 2, g_action_blend_time_zero,
                              g_anim_time_ref_start, base::global::timeline::AllLayers().bits)) {
                self->link.context = self;
                self->link.callback = fn_71004db7f8;
                self->link.Attach(static_cast<UnkWeakTarget*>(self->owner->field_0x220));
            }
            base::reflection::UnkReflTypeIdArg mask;
            mask.id = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, &g_unk_710164cf80, &mask.id, false, -1.0f);
            self->field_0x11e0 = 0;
        }
    }
    if (source)
        self->field_0x15d4 = source->field_0x14724;
}
