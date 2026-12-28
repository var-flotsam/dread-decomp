// CChozoWarriorXSpitAttack's unit: the spit's stream. Lengthens or shortens it, stretches its collider and its effect
// along it and, once it reaches the surface it is aimed at, starts the splash there (a sound, a round collider and
// two effects).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include <new>

#include "base/UnkAtExit.h"
#include "base/core/CAsset.h"
#include "base/UnkStrIdPathRecord_b48.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/UnkSound.h"
#include "game/CFXComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMat4f.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU133.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU284.h"
#include "game/UnkTU32.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;
using base::math::Matrix44;
using base::math::Vector3;

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

extern base::global::timeline::TLayers g_unk_7101d57cc8;  // no timeline layer, built on first use
extern u64 g_unk_7101d57cd0;                              // its guard

// NoLayers() and AllLayers() with the first one's guard named, so that the two can be told apart.
inline const base::global::timeline::TLayers& NoLayers_l483f20() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_7101d57cd0), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_7101d57cd0)) {
            g_unk_7101d57cc8.bits = 0;
            __cxa_guard_release(&g_unk_7101d57cd0);
        }
    }
    return g_unk_7101d57cc8;
}

extern base::global::timeline::TLayers g_unk_7101d57cb8;  // every timeline layer, built on first use
extern u64 g_unk_7101d57cc0;                              // its guard

inline const base::global::timeline::TLayers& AllLayers_l483f20() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_7101d57cc0), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_7101d57cc0)) {
            g_unk_7101d57cb8.bits = u8(~NoLayers_l483f20().bits);
            __cxa_guard_release(&g_unk_7101d57cc0);
        }
    }
    return g_unk_7101d57cb8;
}

extern UnkGameManagerIdTable g_unk_7101d552d0;  // the game's table of string ids, built on first use
extern u64 g_unk_7101d57848;                    // its guard
void DestroyIdTable_l483f20(void* table) asm("_ZN21UnkGameManagerIdTableD1Ev");  // its destructor, as a function

// GameManagerIdTable() with its guard named, so that it can be told from the other guards here.
inline UnkGameManagerIdTable& IdTable_l483f20() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_7101d57848), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_7101d57848)) {
            new (&g_unk_7101d552d0) UnkGameManagerIdTable();
            __cxa_atexit(DestroyIdTable_l483f20, &g_unk_7101d552d0, g_unk_7101a19000);
            __cxa_guard_release(&g_unk_7101d57848);
        }
    }
    return g_unk_7101d552d0;
}

struct UnkSelf_484910;
void fn_7100484910(UnkSelf_484910* self);  // Ends the spit.
char* fn_7100d687f4(char* shape, char* size);  // Sets a box's size.
base::math::Matrix44 fn_7100078d1c(f32 angle);  // The rotation about y.

// The names of the stream's and the splash's colliders, and the splash's sound.
extern const base::global::CStrId g_unk_71726cf1e0[] __attribute__((visibility("hidden")));
extern const CStrId g_unk_71726cf1e8 __attribute__((visibility("hidden")));
extern UnkStrIdPathRecord_b48 g_unk_71726cf1f0 __attribute__((visibility("hidden")));
// The actions that end one spit and the last one.
extern u64 g_unk_7101649888;
extern u64 g_unk_7101649890;

struct UnkSpitTunable_l483f20 {
    u8 pad_0x0[0x2c];
    f32 splash_radius;
};
extern UnkSpitTunable_l483f20 g_tunable_char_class_chozo_warrior_x_spit_attack;

// A box's size, passed by value through memory.
struct UnkBoxSize_l483f20 {
    f32 width;
    f32 height;

    UnkBoxSize_l483f20(f32 w, f32 h) : width(w), height(h) {}
    UnkBoxSize_l483f20(const UnkBoxSize_l483f20& o) : width(o.width), height(o.height) {}
};

struct UnkShape_l483f20 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();  // the shape's kind
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70(const Vector3* center);
    virtual void vf_0x78();
    virtual void vf_0x80();
    Matrix44 matrix;  // 0x8
    u8 pad_0x48[0x60];
};

struct UnkBoxShape_l483f20 : UnkShape_l483f20 {
    void SetSize(UnkBoxSize_l483f20 size) {
        fn_7100d687f4(reinterpret_cast<char*>(this), reinterpret_cast<char*>(&size));
    }
};

struct UnkCircleShape_l483f20 : UnkShape_l483f20 {
    f32 radius;  // 0xa8

    // Around the shape's own origin.
    void Set(f32 r) {
        matrix.m[3] = 0.0f;
        matrix.m[7] = 0.0f;
        matrix.m[11] = 0.0f;
        radius = r;
        vf_0x80();
    }
};
static_assert(__builtin_offsetof(UnkCircleShape_l483f20, radius) == 0xa8, "layout");

struct UnkCollider_l483f20 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    u8 pad_0x8[0x150];
    UnkShape_l483f20* shape;  // 0x158

    UnkBoxShape_l483f20* Box() {
        UnkShape_l483f20* s = shape;
        return s && s->vf_0x18() == 0x40 ? static_cast<UnkBoxShape_l483f20*>(s) : nullptr;
    }
    UnkCircleShape_l483f20* Circle() {
        UnkShape_l483f20* s = shape;
        return s && s->vf_0x18() == 2 ? static_cast<UnkCircleShape_l483f20*>(s) : nullptr;
    }
};

struct UnkColliders_l483f20 {
    void** vtable;

    UnkCollider_l483f20* Find(const CStrId* name) {
        return reinterpret_cast<UnkCollider_l483f20*>(
            fn_71008640a4(reinterpret_cast<UnkCollisionContainer*>(this), name));
    }
    UnkCollider_l483f20* Create(const CStrId* name, const CStrId* group, const CStrId& type_name, const CStrId* extra,
                                u32 kind) {
        using Fn = UnkCollider_l483f20* (*)(UnkColliders_l483f20*, const CStrId*, const CStrId*, const CStrId*,
                                            const CStrId*, u32, u32, u32, void*, s32, void*, s32, void*, s32, bool,
                                            bool, bool);
        return reinterpret_cast<Fn>(vtable[0x168 / 8])(this, name, group, &type_name, extra, kind, 0, 0, nullptr, -1,
                                                       nullptr, -1, nullptr, -1, false, false, true);
    }
};

struct UnkFxPart_l483f20 {
    u8 pad_0x0[0xb];
    u8 kind;
    u8 pad_0xc[0x1c];
    u8 node[1];  // 0x28
};

struct UnkOwner_l483f20 {
    u8 pad_0x0[0x38];
    Matrix44 matrix;  // 0x38
    u8 pad_0x78[0x1a8];
    void* animation;  // 0x220
    u8 pad_0x228[0x58];
    UnkWorld* effects;  // 0x280
    u8 pad_0x288[0x18];
    UnkColliders_l483f20* colliders;  // 0x2a0
};

struct UnkSoundRef_l483f20 {
    UnkSound* sound;
    s64 serial;
};
struct UnkSoundHandle_l483f20 {
    UnkSoundRef_l483f20* ref;
    s64 serial;

    bool Playing() const { return ref && ref->serial == serial && serial != -1 && ref->sound; }
};

struct UnkSpit_l483f20 {
    u8 pad_0x0[8];
    UnkOwner_l483f20* owner;
    u8 pad_0x10[0x44];
    s32 spits_left;       // 0x54
    f32 splash_time;      // 0x58
    f32 length;           // 0x5c
    f32 max_length;       // 0x60
    f32 speed;            // 0x64
    Vector3 dir;          // 0x68
    Vector3 start;        // 0x74
    Vector3 end;          // 0x80
    Vector3 normal;       // 0x8c
    UnkSoundHandle_l483f20 sound;  // 0x98
};
static_assert(__builtin_offsetof(UnkSpit_l483f20, sound) == 0x98, "layout");

// A string id released in one step (decrement and test together).
struct UnkSplashSoundId_l483f20 {
    StringPoolEntry* data;

    ~UnkSplashSoundId_l483f20() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};
struct UnkSplashSoundResource_l483f20 {
    base::core::CAsset* ptr;

    ~UnkSplashSoundResource_l483f20() {
        if (base::core::CAsset* p = ptr) {
            if (--p->ref_count == 0)
                fn_710001737c(p);
        }
    }
};
// The sound's name and path with the resource the path resolves to.
struct UnkSplashSound_l483f20 {
    UnkSplashSoundId_l483f20 id;
    UnkPathIdTwoStep path;
    UnkSplashSoundResource_l483f20 resource;

    explicit UnkSplashSound_l483f20(const UnkStrIdPathRecord_b48* other) {
        fn_7100027464(reinterpret_cast<UnkStrIdPathRecord_b48*>(this), other);
    }
    inline ~UnkSplashSound_l483f20() { fn_7100027044(reinterpret_cast<base::core::CAssetLink*>(this)); }
};

// Not static: the compiler would load a static helper's reference arguments ahead of the call (base/math/CVectorOps.h).
inline Vector3 Scaled_l483f20(const Vector3& v, f32 s) { return Vector3(v.x * s, v.y * s, v.z * s); }
inline Vector3 Sum_l483f20(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Vector3 Difference_l483f20(const Vector3& a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline Vector3 Cross_l483f20(const Vector3& a, const Vector3& b) {
    return Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

inline f32 Clamp_l483f20(const f32& v, const f32& lo, const f32& hi) { return v <= lo ? lo : v >= hi ? hi : v; }

static inline f32 Lerp_l483f20(f32 a, f32 b, f32 k) {
    const f32 rest = (1.0f - k) * a;
    return k * b + rest;
}

// Half the stream, as a vector.
inline Vector3 Half_l483f20(const UnkSpit_l483f20* self) {
    return Scaled_l483f20(Scaled_l483f20(self->dir, self->length), 0.5f);
}

static inline Vector3 Transformed_l483f20(const Matrix44& m, const Vector3& point) {
    return TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&m), &point);
}

static inline Vector3 Angles_l483f20(const Matrix44& m) { return fn_7100076acc(reinterpret_cast<const Transform*>(&m)); }

// The effect part of the given name when the kind check takes it.
static inline UnkFxPart_l483f20* FindModel_l483f20(UnkWorld* effects, u64 name) {
    auto* part = reinterpret_cast<UnkFxPart_l483f20*>(fn_7101152b90(effects, name));
    if (part)
        part = fn_710114e680(reinterpret_cast<UnkObject*>(effects), part->kind) ? part : nullptr;
    return part;
}
static inline UnkFxPart_l483f20* FindParticles_l483f20(UnkWorld* effects, u64 name) {
    auto* part = reinterpret_cast<UnkFxPart_l483f20*>(fn_7101152b90(effects, name));
    if (part)
        part = fn_710114e668(reinterpret_cast<UnkObject*>(effects), part->kind) ? part : nullptr;
    return part;
}

struct UnkSpitAttack;

// NON_MATCHING(minor): two float products of the half-stream vector and the guards' cold blocks come in another order.
void fn_7100483f20(UnkSpitAttack* attack, f32 dt) {
    auto* self = reinterpret_cast<UnkSpit_l483f20*>(attack);
    UnkColliders_l483f20* colliders = self->owner->colliders;
    Vector3 center(0.0f, 0.0f, 0.0f);
    if (!colliders || !colliders->Find(&g_unk_71726cf1e0[0]))
        return;
    if (colliders->Find(&g_unk_71726cf1e8))
        self->splash_time += dt;
    if (self->splash_time > 0.8f && self->speed > 0.0f) {
        self->speed = -self->speed;
        return;
    }
    UnkCollider_l483f20* stream = colliders->Find(&g_unk_71726cf1e0[0]);
    if (!stream)
        return;

    UnkBoxShape_l483f20* box = stream->Box();
    self->length += self->speed * dt;
    self->length = Clamp_l483f20(self->length, 0.0f, self->max_length);
    if (self->speed >= 0.0f)
        center = Sum_l483f20(Half_l483f20(self), self->start);
    else
        center = Difference_l483f20(self->end, Half_l483f20(self));
    if (self->speed < 0.0f && self->length <= 0.0f) {
        const u64 action = --self->spits_left != 0 ? g_unk_7101649888 : g_unk_7101649890;
        UnkSendAction(self->owner->animation, action, 0xf4061ff25a2163d6, 2, AllLayers_l483f20().bits);
        fn_7100484910(reinterpret_cast<UnkSelf_484910*>(self));
        return;
    }

    {
        Matrix44 inverse = fn_7100078314(&fn_710002614c(&self->owner->matrix));
        Vector3 local = Transformed_l483f20(inverse, center);
        box->vf_0x70(&local);
    }
    box->SetSize(UnkBoxSize_l483f20(self->length, 50.0f));
    stream->vf_0x48();

    const f32 part = self->length / self->max_length;
    const f32 bulge = expf((part - 0.2f) * ((part - 0.2f) * -100.0f));
    UnkWorld* effects = self->owner->effects;
    if (effects) {
        const f32 square = part * part;
        const f32 scale = 2.0f * bulge + Lerp_l483f20(0.1f, square, square);
        UnkFxPart_l483f20* model = FindModel_l483f20(effects, 0x8db4647a121a9a23);
        fn_7100145e94(reinterpret_cast<UnkSwitchObject*>(model), true);
        {
            Vector3 position = Difference_l483f20(center, Half_l483f20(self));
            fn_7100145f28(reinterpret_cast<UnkSwitchObject*>(model), &position);
        }
        {
            Vector3 size(self->length / 190.0f, scale * 50.0f / 30.0f, scale * 50.0f / 30.0f);
            fn_7100207be8(reinterpret_cast<UnkXformNode*>(model->node), &size);
        }
        UnkMat4f rotation = fn_7100079c60(&self->dir, &static_cast<const Vector3&>(Vector3(0.0f, 1.0f, 0.0f)));
        Matrix44 quarter = fn_7100078d1c(-1.57079637f);
        fn_7100077bbc(&rotation);
        Matrix44& turned = reinterpret_cast<Matrix44&>(rotation);
        base::math::CopyMatrix(&turned, fn_71000127c8(turned, quarter));
        const Vector3& angles = Angles_l483f20(turned);
        fn_7100145f3c(reinterpret_cast<UnkSwitchObject*>(model), &angles);
    }

    if (self->length >= self->max_length) {
        if (!self->sound.Playing()) {
            UnkSplashSound_l483f20 sound(&g_unk_71726cf1f0);
            using Play = UnkSoundHandle_l483f20 (*)(UnkEntityWithSound*, void*, void*, void*, bool);
            self->sound = reinterpret_cast<Play>(&fn_7100d7c42c)(reinterpret_cast<UnkEntityWithSound*>(self->owner),
                                                                 &sound, &self->end, nullptr, false);
        }
        if (self->owner->colliders->Find(&g_unk_71726cf1e8))
            return;
        UnkCollider_l483f20* splash = self->owner->colliders->Create(
            &g_unk_71726cf1e8, &g_unk_71726cf1e8, CStrId(), &IdTable_l483f20().field_0x9f0, 0x100);
        if (!splash)
            return;
        const f32 radius = g_tunable_char_class_chozo_warrior_x_spit_attack.splash_radius;
        splash->Circle()->Set(radius);
        UnkCircleShape_l483f20* circle = splash->Circle();
        {
            Matrix44 inverse = fn_7100078314(&fn_710002614c(&self->owner->matrix));
            Vector3 local = Transformed_l483f20(inverse, self->end);
            circle->vf_0x70(&local);
        }
        splash->vf_0x48();
        fn_7100d35a98(reinterpret_cast<UnkEntry*>(splash), true);
        if (!effects)
            return;
        UnkFxPart_l483f20* model = FindModel_l483f20(effects, 0x8f81a6f5f469556b);
        Vector3 up = self->normal;
        Vector3 forward(0.0f, 0.0f, 1.0f);
        Vector3 side = Cross_l483f20(up, forward);
        Matrix44 frame;
        fn_71000769f0(&frame, &side, &up, &forward, &self->end);
        fn_7100145f28(reinterpret_cast<UnkSwitchObject*>(model), &self->end);
        fn_7100145f3c(reinterpret_cast<UnkSwitchObject*>(model),
                      &static_cast<const Vector3&>(Angles_l483f20(frame)));
        fn_7100145e94(reinterpret_cast<UnkSwitchObject*>(model), true);
        UnkFxPart_l483f20* particles = FindParticles_l483f20(effects, 0x99b1c49dad0a0ac2);
        fn_7100146d84(reinterpret_cast<UnkFxObject_ovb0041*>(particles), &self->end);
        fn_7100146d98(reinterpret_cast<UnkFxObject_ovb0041*>(particles),
                      &static_cast<const Vector3&>(Angles_l483f20(frame)));
        fn_7100146e60(reinterpret_cast<UnkSwitchObject*>(particles), true);
    }
}
