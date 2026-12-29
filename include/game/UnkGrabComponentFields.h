#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "game/GrabDescription.h"
#include "game/UnkTU1501.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkAnimationComponent;
struct UnkAudioComponent_acm;
struct UnkGrabComponentActor;
struct UnkGrabComponentFields;
struct UnkPlayerMovementD_b0204;
struct UnkSamusMovement_b45a2;
struct UnkScriptCaller;
struct UnkStruct_710024fa0c;

// A weak reference to an actor (game_s2/WeakHandle.h).
struct UnkGrabComponentActorRef : UnkRefObject {
    UnkGrabComponentActor* target;  // 0x10
};

// The actor's object at +0x240: fn_710113c304 calls its slot 0x348, fn_710113b8cc its slot 0x360.
struct UnkActorObject_0x240 {
    void** vtable;
    void vf_0x348() { reinterpret_cast<void (*)(UnkActorObject_0x240*)>(vtable[0x348 / 8])(this); }
    void vf_0x360() { reinterpret_cast<void (*)(UnkActorObject_0x240*)>(vtable[0x360 / 8])(this); }
};

// The actor's object at +0x208.
struct UnkActorObject_0x208 {
    void** vtable;
    u8 pad_0x8[0x22e4 - 0x8];
    u32 field_0x22e4;
    u8 pad_0x22e8[0x10];
    bool field_0x22f8;

    void Set_0x22f8(bool value) {
        if (field_0x22f8 != value) {
            field_0x22f8 = value;
            field_0x22e4 = 0;
            if (value)
                fn_71009e9acc(reinterpret_cast<UnkSamusMovement_b45a2*>(this));
        }
    }
    void vf_0x190(const base::math::Vector3* position) {
        reinterpret_cast<void (*)(UnkActorObject_0x208*, const base::math::Vector3*)>(vtable[0x190 / 8])(
            this, position);
    }
    void vf_0x1b0(const base::math::Vector3* position) {
        reinterpret_cast<void (*)(UnkActorObject_0x208*, const base::math::Vector3*)>(vtable[0x1b0 / 8])(
            this, position);
    }
};
static_assert(__builtin_offsetof(UnkActorObject_0x208, field_0x22f8) == 0x22f8, "UnkActorObject_0x208 layout");

// The actor's component at +0x1f0.
struct UnkActorObject_0x1f0 : base::reflection::ReflectedObject {
    void vf_0x1e8(bool on) { Slot<void (*)(UnkActorObject_0x1f0*, bool)>(0x1e8)(this, on); }
    void vf_0x208(const base::math::Vector3* direction) {
        Slot<void (*)(UnkActorObject_0x1f0*, const base::math::Vector3*)>(0x208)(this, direction);
    }
    void vf_0x288() { Slot<void (*)(UnkActorObject_0x1f0*)>(0x288)(this); }

    template <class Fn>
    Fn Slot(u32 offset) {
        return reinterpret_cast<Fn>((*reinterpret_cast<void***>(this))[offset / 8]);
    }
};

// The actor's object at +0x1c0.
struct UnkActorObject_0x1c0 {
    u8 pad_0x0[0x64];
    bool field_0x64;
    u8 pad_0x65[0x3];
    u32 field_0x68;
};

// The actor's object at +0x2f8.
struct UnkActorObject_0x2f8 {
    u8 pad_0x0[0x9c];
    f32 field_0x9c;
};

struct UnkGrabComponentActor {
    void** vtable;
    u8 pad_0x8[0x28];
    base::global::CStrId name;  // 0x30
    Transform xform;            // 0x38
    u8 pad_0x94[0x1c0 - 0x94];
    UnkActorObject_0x1c0* field_0x1c0;
    u8 pad_0x1c8[0x18];
    UnkScriptCaller* script;  // 0x1e0
    u8 pad_0x1e8[0x8];
    UnkActorObject_0x1f0* field_0x1f0;
    u8 pad_0x1f8[0x8];
    UnkPlayerMovementD_b0204* field_0x200;
    UnkActorObject_0x208* field_0x208;
    u8 pad_0x210[0x10];
    UnkAnimationComponent* field_0x220;
    char* field_0x228;
    u8 pad_0x230[0x8];
    UnkStruct_710024fa0c* field_0x238;
    UnkActorObject_0x240* field_0x240;
    u8 pad_0x248[0x18];
    UnkGrabComponentFields* grab;  // 0x260
    u8 pad_0x268[0x18];
    char* field_0x280;
    u8 pad_0x288[0x20];
    char* field_0x2a8;
    char* field_0x2b0;
    UnkAudioComponent_acm* field_0x2b8;
    u8 pad_0x2c0[0x38];
    UnkActorObject_0x2f8* field_0x2f8;
    u8 pad_0x300[0xb0];
    bool field_0x3b0;
    u8 pad_0x3b1[0xf];
    bool field_0x3c0;

    void vf_0xd0(const base::math::Vector3* position, bool flag) {
        reinterpret_cast<void (*)(UnkGrabComponentActor*, const base::math::Vector3*, bool)>(vtable[0xd0 / 8])(this, position, flag);
    }
    void vf_0xd8(const base::math::Vector3* angle, bool flag) {
        reinterpret_cast<void (*)(UnkGrabComponentActor*, const base::math::Vector3*, bool)>(vtable[0xd8 / 8])(this, angle, flag);
    }
};
static_assert(__builtin_offsetof(UnkGrabComponentActor, field_0x2f8) == 0x2f8, "UnkGrabComponentActor layout");
static_assert(__builtin_offsetof(UnkGrabComponentActor, field_0x3c0) == 0x3c0, "UnkGrabComponentActor layout");

// What the component is grabbing or grabbed by, and how.
struct UnkGrabBlock_0xe8 {
    s32 field_0x0;
    UnkGrabComponentActorRef* field_0x8;  // 0x8
    GrabDescription field_0x10;
    u64 field_0x98;
    u32 field_0xa0;

    void Clear() {
        field_0x0 = 0;
        ResetRef(&field_0x8);
        field_0x98 = 0;
        field_0xa0 = 0;
    }
};

struct UnkGrabBlock_0x190 {
    u32 field_0x0;
    f32 time;                   // 0x4
    base::math::Vector3 start;  // 0x8
    f32 duration;               // 0x14
};

struct UnkGrabBlock_0x1ac {
    base::math::Vector3 field_0x0;
    base::math::Vector3 field_0xc;
    f32 field_0x18;

    void Reset() {
        field_0x0 = base::math::Vector3(0.0f, 0.0f, 0.0f);
        field_0xc = base::math::Vector3(1.0f, 1.0f, 1.0f);
        field_0x18 = 0.0f;
    }
};

struct UnkGrabComponentFields {
    void** vtable;
    u8 pad_0x8[0x8];
    base::reflection::ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x18];
    UnkGrabComponentActor* owner;  // 0x30
    u8 pad_0x38[0x88];
    f32 field_0xc0;
    u8 pad_0xc4[0x4];
    UnkGrabComponentActorRef* grabber;  // 0xc8
    UnkGrabComponentActorRef* grabbed;  // 0xd0
    u8 pad_0xd8[0x8];
    bool field_0xe0;
    UnkGrabBlock_0xe8 field_0xe8;
    UnkGrabBlock_0x190 field_0x190;
    u32 field_0x1a8;
    UnkGrabBlock_0x1ac field_0x1ac;
    u8 pad_0x1c8[0x8];
    base::global::CStrId field_0x1d0;
    bool field_0x1d8;
};
static_assert(__builtin_offsetof(UnkGrabComponentFields, field_0x190) == 0x190, "UnkGrabComponentFields layout");
static_assert(__builtin_offsetof(UnkGrabComponentFields, field_0x1d8) == 0x1d8, "UnkGrabComponentFields layout");
