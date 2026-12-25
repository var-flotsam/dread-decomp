// Unit 2702 (CAIComponent): when the component allows it (its virtual at +0x440 and its settings' flag) and the
// owner's navigation follows a target of kind 2 or 4, sets the component's flag, switches the owner's animation
// channels and hands the navigation a request of that kind. Undone by fn_71011113d8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <atomic>

#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAIComponent.h"
#include "game/behaviortree/CFlyingFollowPathAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

// A value with a flag saying whether it is set.
struct UnkTU2702OptValue {
    u32 value;
    bool has = false;

    void Set(u32 v) {
        value = v;
        has = true;
    }
};

// What every navigation request asks for: optional values, each followed by whether it is set. It sits behind
// the request's vtable; the offsets are the request's.
struct UnkTU2702NavOptions {
    base::math::Vector3 field_0x8{0.0f, 0.0f, 0.0f};
    bool has_0x14 = false;
    UnkTU2702OptValue field_0x18;
    u64 field_0x20 = 0;  // a callback's object and function
    u64 field_0x28 = 0;
    bool has_0x30 = false;
    u32 kind = 0;  // 0x34
    u32 field_0x38;

    UnkTU2702NavOptions() {}
};

// The navigation request of the follow-path kind.
struct UnkTU2702NavRequest : UnkTU2702NavOptions {  // vtable g_unk_7101a264d0
    virtual void vf_0x0();
    UnkTU2702OptValue field_0x3c[8];
    base::math::Vector3 field_0x7c{0.0f, 0.0f, 0.0f};
    bool has_0x88 = false;
    u32 field_0x8c;
    bool has_0x90 = false;
    bool field_0x91;
    bool has_0x92 = false;
    bool field_0x93;
    bool has_0x94 = false;
    u32 field_0x98;
    bool has_0x9c = false;
    bool field_0x9d;
    bool has_0x9e = false;
    bool field_0x9f;
    bool has_0xa0 = false;
    u64 field_0xa8 = 0;  // a callback's object and function
    u64 field_0xb0 = 0;
    bool has_0xb8 = false;
    u64 field_0xc0 = 0;  // a callback's object and function
    u64 field_0xc8 = 0;
    bool has_0xd0 = false;
    base::global::CRntVector<base::math::Vector3> points{15};  // 0xd8
    bool field_0x100 = false;
    bool field_0x101;
    bool has_0x102 = false;
    bool field_0x103;
    bool has_0x104 = false;
    bool field_0x105;
    bool has_0x106 = false;

    UnkTU2702NavRequest() {}
    ~UnkTU2702NavRequest() { points.Free(); }
};
static_assert(__builtin_offsetof(UnkTU2702NavRequest, kind) == 0x34, "");
static_assert(__builtin_offsetof(UnkTU2702NavRequest, field_0x7c) == 0x7c, "");
static_assert(__builtin_offsetof(UnkTU2702NavRequest, has_0xa0) == 0xa0, "");
static_assert(__builtin_offsetof(UnkTU2702NavRequest, field_0xa8) == 0xa8, "");
static_assert(__builtin_offsetof(UnkTU2702NavRequest, points) == 0xd8, "");
static_assert(sizeof(UnkTU2702NavRequest) == 0x108, "");

// The request of the derived kind.
struct UnkTU2702NavRequest4 : UnkTU2702NavRequest {  // vtable g_unk_7101a264a8
    virtual void vf_0x0();
    u32 field_0x108;
    bool has_0x10c = false;
    u32 field_0x110;
    bool has_0x114 = false;
    bool field_0x115;
    bool has_0x116 = false;
    bool field_0x117;
    bool has_0x118 = false;
    bool field_0x119;
    bool has_0x11a = false;
    u32 field_0x11c;
    bool has_0x120 = false;
    u32 field_0x124;
    bool has_0x128 = false;
    bool field_0x129;
    bool has_0x12a = false;
    u32 field_0x12c;
    bool has_0x130 = false;
    u32 field_0x134;
    bool has_0x138 = false;
    bool field_0x139;
    bool has_0x13a = false;
    bool field_0x13b;
    bool has_0x13c = false;
    u32 field_0x140;
    bool has_0x144 = false;
    u32 field_0x148;
    bool has_0x14c = false;
    bool field_0x14d;
    bool has_0x14e = false;
    bool field_0x14f;
    bool has_0x150 = false;
    u32 field_0x154;
    bool has_0x158 = false;
    u32 field_0x15c;
    bool has_0x160 = false;
    u32 field_0x164;
    bool has_0x168 = false;
    u32 field_0x16c;
    bool has_0x170 = false;

    UnkTU2702NavRequest4() {}
};
static_assert(__builtin_offsetof(UnkTU2702NavRequest4, has_0x10c) == 0x10c, "");
static_assert(__builtin_offsetof(UnkTU2702NavRequest4, has_0x170) == 0x170, "");
static_assert(sizeof(UnkTU2702NavRequest4) == 0x178, "");

// What the navigation follows; its kind says how.
struct UnkTU2702NavState {
    u8 pad_0x0[0x10];
    u32 kind;
};

// The counted handle target through which the navigation holds it; the object is at +0x10.
struct UnkTU2702NavTarget : base::RefCounted {
    std::atomic<UnkTU2702NavState*> object;

    UnkTU2702NavState* Get() const { return object.load(std::memory_order_relaxed); }
};

struct UnkTU2702Owner {
    u8 pad_0x0[0x220];
    UnkActorTarget* animation;  // 0x220
    u8 pad_0x228[0x298 - 0x228];
    UnkNavigation* navigation;  // 0x298
};

struct UnkTU2702Settings {
    u8 pad_0x0[0x49d];
    bool field_0x49d;
    u8 pad_0x49e[2];
    u32 field_0x4a0;
    u32 field_0x4a4;
    u32 field_0x4a8;
    u32 field_0x4ac;
};

struct UnkTU2702Component;
struct UnkTU2702ComponentVtbl {
    void* pad_0x0[0x440 / 8];
    bool (*vf_0x440)(UnkTU2702Component* self);
};

struct UnkTU2702Component {
    UnkTU2702ComponentVtbl* vtable;
    u8 pad_0x8[0x28];
    UnkTU2702Owner* owner;  // 0x30
    u8 pad_0x38[0x1610 - 0x38];
    UnkTU2702Settings* settings;  // 0x1610
    u8 pad_0x1618[0x14688 - 0x1618];
    bool field_0x14688;
};
static_assert(__builtin_offsetof(UnkTU2702Component, field_0x14688) == 0x14688, "");

// The handle target of what the navigation follows, or null.
static inline UnkTU2702NavTarget* CurrentTarget(UnkNavigation* navigation) {
    UnkTU2702NavTarget** slot = static_cast<UnkTU2702NavTarget**>(navigation->field_0xb0);
    return slot ? *slot : nullptr;
}

void fn_7101111060(UnkTU2702Component* self) {
    UnkNavigation* navigation = self->owner->navigation;
    if (navigation == nullptr || !self->vtable->vf_0x440(self) || !self->settings->field_0x49d) {
        return;
    }
    UnkTU2702NavTarget* target = CurrentTarget(navigation);
    if (target == nullptr || (target->Get()->kind != 2 && target->Get()->kind != 4)) {
        return;
    }

    self->field_0x14688 = true;
    UnkActorTarget* animation = self->owner->animation;
    if (animation != nullptr &&
        !fn_7101178e6c(reinterpret_cast<UnkTakumakuComponent*>(animation), 12)) {
        fn_710117662c(animation, 12, 0, false, true, -1.0f);
        fn_7101178e08(animation, 11, false, true, -1.0f);
        fn_7101178e08(animation, 6, false, true, -1.0f);
    }

    target = CurrentTarget(navigation);
    if (target != nullptr && target->Get()->kind == 2) {
        UnkTU2702NavRequest request;
        request.kind = 2;
        UnkTU2702Settings* settings = self->settings;
        request.field_0x18.Set(settings->field_0x4a0);
        request.field_0x3c[4].Set(settings->field_0x4a4);
        fn_71006f4b0c(navigation, &request, 0);
    } else {
        UnkTU2702NavRequest4 request;
        request.kind = 4;
        UnkTU2702Settings* settings = self->settings;
        request.field_0x18.Set(settings->field_0x4a0);
        request.field_0x3c[4].Set(settings->field_0x4a4);
        fn_71006f4b0c(navigation, &request, 0);
    }
}
