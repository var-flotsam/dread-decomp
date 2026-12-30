// build-flags: debug-info
// Unit 2702 (hint CAIComponent): the AI component's base handler of its owner's death. Notes where it died and
// the direction the blow came from, plays the death timelines that fit the damage (or lets the drop handler take
// over), and takes the owner off the manager's list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CActorComponent.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CCoreXAIComponent.h"
#include "game/CDropComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CFXComponent.h"
#include "game/CFrozenComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkRefl_fn_710110d9ec;
struct UnkRefl_fn_710110dac8;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710110d9ec>(void*);
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710110dac8>(void*);

struct UnkDeathAI_l10dba4;
struct UnkDeathMessage_l10dba4;
struct UnkDredhedTarget_b67a2;
bool fn_710110dba4(UnkDeathAI_l10dba4* self, const UnkDeathMessage_l10dba4* message);
void fn_7101176be4(UnkDredhedTarget_b67a2* target);
void fn_7100daa4fc(char* manager, char* actor);

extern const f32 g_unk_710164cf5c[3] __attribute__((visibility("hidden")));  // the origin
extern CStrId g_unk_7172a06330 __attribute__((visibility("hidden")));        // the death angle's name
extern const u64 g_unk_710164cf68;                                           // the timeline of an ordinary death

constexpr u64 kNoTimeline = ~0ull;

struct UnkDeathMessage_l10cca4 {
    u8 pad_0x0[8];
    WeakHandle* killer;  // 0x8
    u8 pad_0x10[0x5c];
    Vector3 position;   // 0x6c
    Vector3 direction;  // 0x78
    u8 pad_0x84[0x10];
    u32 set;  // 0x94: which of the fields above are set (8: position, 0x20: direction)
    u8 pad_0x98[0x1c];
    u32 flags;         // 0xb4
    CStrId damage_id;  // 0xb8
};
static_assert(__builtin_offsetof(UnkDeathMessage_l10cca4, damage_id) == 0xb8, "layout");

struct UnkDeathParams_l10cca4 {
    f32 values[4];
};

struct UnkDeathTuning_l10cca4 {
    u8 pad_0x0[0x4b4];
    UnkDeathParams_l10cca4 still;   // 0x4b4
    UnkDeathParams_l10cca4 pushed;  // 0x4c4
};

struct UnkDeathAnim_l10cca4;
struct UnkDeathShapes_l10cca4;

// The dying actor.
struct UnkDeathOwner_l10cca4 {
    u8 pad_0x0[0x38];
    Transform xform;
    u8 pad_0x94[0x218 - 0x94];
    UnkEffectSink* movement;  // 0x218
    UnkDeathAnim_l10cca4* anim;
    UnkDeathShapes_l10cca4* shapes;
    u8 pad_0x230[0x280 - 0x230];
    void* effects;  // 0x280
    u8 pad_0x288[0x2a0 - 0x288];
    UnkStruct_7100861148* collision;  // 0x2a0
    u8 pad_0x2a8[0x2c8 - 0x2a8];
    UnkFrostbiteComponent* frostbite;  // 0x2c8
    u8 pad_0x2d0[0x2e8 - 0x2d0];
    UnkTimelineComponent* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkDeathOwner_l10cca4, timeline) == 0x2e8, "layout");

struct UnkDeathAI_l10cca4 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkDeathOwner_l10cca4* owner;  // 0x30
    u8 pad_0x38[0x11a8];
    bool field_0x11e0;
    u8 pad_0x11e1[0x42f];
    UnkDeathTuning_l10cca4* tuning;  // 0x1610
    u8 pad_0x1618[0x184];
    bool effect_shown;  // 0x179c
    u8 pad_0x179d[0x12e97];
    Vector3 position;               // 0x14634: where it died
    Vector3 offset;                 // 0x14640: from the owner to there
    Vector3 direction;              // 0x1464c: along the blow
    UnkDeathParams_l10cca4 params;  // 0x14658
    u32 field_0x14668;
    u8 pad_0x1466c[0x2c];
    bool emmy_damage;  // 0x14698

    // vtable slot 0x408: the direction the owner faces.
    Vector3 vf_0x408() {
        return reinterpret_cast<Vector3 (*)(UnkDeathAI_l10cca4*)>(vtable[0x408 / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkDeathAI_l10cca4, tuning) == 0x1610, "layout");
static_assert(__builtin_offsetof(UnkDeathAI_l10cca4, position) == 0x14634, "layout");
static_assert(__builtin_offsetof(UnkDeathAI_l10cca4, emmy_damage) == 0x14698, "layout");

// What fn_710110dac8 finds on the killer.
struct UnkKillerPart_l10cca4 {
    u8 pad_0x0[0x620];
    u8 field_0x620;
};

// The effect the component keeps on its owner.
struct UnkDeathEffect_l10cca4 {
    u8 pad_0x0[0xb];
    u8 kind;
};

struct UnkDeathAnim_l10cca4 {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

// The owner's shape at +0x228, down to the switch the death turns off.
struct UnkDeathBody_l10cca4 {
    u8 pad_0x0[0x35c];
    bool enabled;
};
struct UnkDeathShape_l10cca4 {
    u8 pad_0x0[0x138];
    UnkDeathBody_l10cca4* body;
};
struct UnkDeathShapes_l10cca4 {
    u8 pad_0x0[0x50];
    UnkDeathShape_l10cca4* shape;
};

// A direction that may be unset: its value and flag.
struct UnkOptVec3Data_l10cca4 {
    Vector3 value;
    bool set;
};
struct UnkOptVec3_l10cca4 : UnkOptVec3Data_l10cca4 {
    UnkOptVec3_l10cca4() : UnkOptVec3Data_l10cca4() {}
};

// The block handed to the movement (fn_71010c7e6c); the vtable tells the kinds apart.
struct UnkStopParams_l10cca4 {
    void** vtable;
    u32 field_0x8;
    bool field_0xc;
    u8 pad_0xd[7];
    bool field_0x14;
    UnkOptVec3_l10cca4 field_0x18;
    UnkOptVec3_l10cca4 field_0x28;
    u32 field_0x38;
    bool field_0x3c;
    bool field_0x3d;

    UnkStopParams_l10cca4() : field_0xc(false), field_0x14(false), field_0x18(), field_0x28() {
        vtable = g_unk_7101a2e208 + 2;
        field_0x3d = false;
        field_0x38 = 3;
    }
};
static_assert(__builtin_offsetof(UnkStopParams_l10cca4, field_0x38) == 0x38, "layout");

static inline UnkManager_71726af468* GetManager() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return g_unk_71726af468;
}

static inline Vector3 Minus(const Vector3& a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline Vector3 Negated(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

template <class V>
static inline Vector3 Normalized(const V& v) {
    f32 inv = 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    return Vector3(v.x * inv, v.y * inv, v.z * inv);
}

static inline Vector3 Direction(const UnkDeathAI_l10cca4* self) {
    const Vector3 to = self->owner->xform.GetTranslation();
    const Vector3& from = self->position;
    f32 x = to.x - from.x;
    f32 y = to.y - from.y;
    f32 z = to.z - from.z;
    f32 inv = 1.0f / (sqrtf(x * x + y * y + z * z) + 0.0001f);
    return Vector3(x * inv, y * inv, z * inv);
}

static inline bool Near(f32 a, f32 b) {
    return a - 0.1f <= b && a + 0.1f >= b;
}

inline bool IsStill_l10cca4(const UnkKraidCreatureVec& v) {
    return Near(v.x, 0.0f) && Near(v.y, 0.0f) && Near(v.z, 0.0f);
}

// The address of a temporary, for the callees that take their matrix by pointer.
template <class T>
static inline const T* AddressOf(const T& value) {
    return &value;
}

static inline Vector3 Position(const UnkDeathOwner_l10cca4* actor) {
    return actor->xform.GetTranslation();
}

static inline void* Target(const WeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

static inline bool HasTarget(const WeakHandle* handle) {
    return handle && handle->target;
}

// Whether the killer has a part of the class fn_710110dac8 finds, with its flag set.
static inline bool IsFlaggedKiller(const WeakHandle* handle) {
    if (handle && handle->target) {
        if (auto* part = reinterpret_cast<UnkKillerPart_l10cca4*>(
                base::reflection::refl_FindTyped<UnkRefl_fn_710110dac8>(handle->target)))
            return part->field_0x620 != 0;
    }
    return false;
}

static inline void Play(UnkTimelineComponent* timeline, const u64* id) {
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &mask.id, false, -1.0f);
}

// Switches the owner's shape off and takes it off the manager's list.
static inline void Retire(UnkDeathAI_l10cca4* self) {
    if (UnkDeathShapes_l10cca4* shapes = self->owner->shapes) {
        if (shapes->shape)
            shapes->shape->body->enabled = false;
    }
    fn_7100daa4fc(reinterpret_cast<char*>(GetManager()), reinterpret_cast<char*>(self->owner));
}

static inline void DropShattered(UnkDeathAI_l10cca4* self, bool handled, bool shatters) {
    if (!handled && shatters) {
        if (char* drop = fn_71004dad10(reinterpret_cast<UnkActor*>(self->owner)))
            fn_71007c21e8(drop, drop + 0x40, nullptr);
        fn_7100d7b054(self->owner, 0.5f);
    }
}

// CLEANUP(steering): barrier: keeps the address of the owner in a register from the first load on
void fn_710110cca4(void* self_, void* message_) {
    auto* self = static_cast<UnkDeathAI_l10cca4*>(self_);
    auto* message = static_cast<const UnkDeathMessage_l10cca4*>(message_);

    self->field_0x11e0 = false;
    fn_7100d7add4(reinterpret_cast<UnkActor_7101105e44*>(self->owner), false);
    if (self->effect_shown) {
        self->effect_shown = false;
        void* effects = self->owner->effects;
        auto* effect = reinterpret_cast<UnkDeathEffect_l10cca4*>(
            fn_7101152b90(static_cast<UnkWorld*>(effects),
                          reinterpret_cast<const base::global::StringPoolEntry*>(g_unk_7172a062e0)->Key()));
        if (effect && fn_710114e668(static_cast<UnkObject*>(effects), effect->kind)) {
            fn_7100146e60(reinterpret_cast<UnkSwitchObject*>(effect), false);
            fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(effect), false);
            fn_710115596c(static_cast<UnkRinkaControl_ruc*>(effects), effect);
        }
    }

    // Keeps the address of the owner in a register.
    asm("" : : "r"(&self->owner));
    self->field_0x14668 = 0;
    self->position = !(message->set & 8) ? Position(self->owner) : message->position;
    self->position.z = self->owner->xform.m[2][3];
    Vector3 center = Position(self->owner);
    self->direction = Vector3(0.0f, 0.0f, 0.0f);
    f32 dx = self->position.x - center.x;
    f32 dy = self->position.y - center.y;
    f32 dz = self->position.z - center.z;
    self->offset.x = dx;
    self->offset.y = dy;
    self->offset.z = dz;
    self->params = self->tuning->still;

    u64 timeline_id = kNoTimeline;
    u64 hit_id = kNoTimeline;
    bool shatters = false;
    bool frozen = false;
    if (self->owner->frostbite && fn_71007f9f20(self->owner->frostbite) && !fn_71007f9fd0(self->owner->frostbite)) {
        frozen = true;
        shatters = base::reflection::refl_FindTyped<UnkRefl_fn_710110d9ec>(self->owner) != nullptr;
    }

    bool ordinary = false;
    if (HasTarget(message->killer)) {
        static const CStrId s_emmy_damage("fDamageEmmyDefault", true);
        if (message->damage_id == s_emmy_damage)
            self->emmy_damage = true;
        timeline_id = 0x7531238cb72381d8;
        if (message->set & 0x20)
            self->direction = message->direction;

        // The direction of the blow, and the timeline of the hit that goes with it.
        u32 flags = message->flags;
        if (flags & 4) {
            if (!IsStill_l10cca4(fn_7100d7be08(Target(message->killer))))
                self->direction = Normalized(fn_7100d7be08(Target(message->killer)));
        } else if (flags & 0x40800) {
            hit_id = 0x93567fb5a0b35e9c;
            if ((flags & 0x40000) && !IsStill_l10cca4(fn_7100d7be08(Target(message->killer)))) {
                self->direction = Normalized(fn_7100d7be08(Target(message->killer)));
                self->params = self->tuning->pushed;
            } else {
                self->direction = Direction(self);
            }
        } else if (flags & 0x2008000) {
            if (flags & 0x2000000)
                hit_id = 0x2c8ff81259bc84f0;
            else if (flags & 0x8000)
                hit_id = 0xb5b26506f5225b78;
            if (!IsStill_l10cca4(fn_7100d7be08(Target(message->killer))))
                self->direction = Normalized(fn_7100d7be08(Target(message->killer)));
            else
                self->direction = Direction(self);
            self->params = self->tuning->pushed;
        } else if (flags & 0x800040) {
            self->direction = Normalized(Minus(
                Position(self->owner), Position(reinterpret_cast<const UnkDeathOwner_l10cca4*>(
                                           fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner))))));
            self->params = self->tuning->pushed;
        }

        bool flagged = (message->flags & 2) && IsFlaggedKiller(message->killer);
        ordinary = !(frozen || flagged);
        if (!ordinary) {
            if (shatters)
                timeline_id = kNoTimeline;
            else
                timeline_id = 0xec8c15aaa6b641de;
        }
    }

    bool handled = false;
    UnkTimelineComponent* timeline = self->owner->timeline;
    if (!timeline) {
        handled = fn_710110dba4(reinterpret_cast<UnkDeathAI_l10dba4*>(self),
                                reinterpret_cast<const UnkDeathMessage_l10dba4*>(message));
    } else {
        if (hit_id != kNoTimeline)
            Play(timeline, &hit_id);
        if (fn_710110dba4(reinterpret_cast<UnkDeathAI_l10dba4*>(self),
                          reinterpret_cast<const UnkDeathMessage_l10dba4*>(message))) {
            handled = true;
        } else {
            if (fn_7100a2c13c(timeline, &timeline_id)) {
                Play(timeline, &timeline_id);
                if (ordinary)
                    Play(timeline, &g_unk_710164cf68);
                if (UnkDeathAnim_l10cca4* anim = self->owner->anim) {
                    fn_7101176be4(reinterpret_cast<UnkDredhedTarget_b67a2*>(anim));
                    // The angle of the blow, in the frame the owner faces along.
                    const base::math::Matrix44& xform = self->owner->xform.GetMatrix();
                    Vector3 up(xform.m[1], xform.m[5], xform.m[9]);
                    Vector3 forward = self->vf_0x408();
                    Vector3 side(up.y * forward.z - up.z * forward.y, up.z * forward.x - up.x * forward.z,
                                 up.x * forward.y - up.y * forward.x);
                    base::math::Matrix44 frame;
                    fn_71000769f0(&frame, &side, &up, &forward, g_unk_710164cf5c);
                    Vector3 local = TransformPointByMatrixWithPerspectiveDivide(
                        reinterpret_cast<const UnkMat4f*>(AddressOf(fn_7100078314(&frame))),
                        AddressOf(Negated(self->direction)));
                    f32 angle = atan2f(local.y, local.z) * 180.0f / 3.14159265358979323846;
                    fn_710033187c(&anim->bag, g_unk_7172a06330, angle);
                }
                if (self->owner->collision)
                    fn_7100861148(self->owner->collision);
                if (UnkEffectSink* movement = self->owner->movement) {
                    UnkStopParams_l10cca4 params;
                    fn_71010c7e6c(movement, &params, 1);
                }
            } else if (UnkEffectSink* movement = self->owner->movement) {
                fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(movement), false);
            }
        }
    }
    DropShattered(self, handled, shatters);
    Retire(self);
}
