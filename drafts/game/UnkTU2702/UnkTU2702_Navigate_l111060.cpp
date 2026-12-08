// Unit 2702 (CAIComponent): when the owner's navigation follows a record of kind 2 or 4, flags the
// component, resets the owner's animation channels and hands the navigation a parameter block of that
// kind carrying two values of the component's settings. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAIComponent.h"
#include "game/behaviortree/CFlyingFollowPathAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

extern char g_unk_7101a264a8[];

// A value with a flag saying whether it is set.
struct UnkTU2702OptValue {
    u32 value;
    bool has;

    UnkTU2702OptValue() : has(false) {}
    void Set(u32 v) {
        value = v;
        has = true;
    }
};

struct UnkTU2702OptVector {
    base::math::Vector3 value;
    bool has;

    UnkTU2702OptVector() : value(0.0f, 0.0f, 0.0f), has(false) {}
};

struct UnkTU2702Flagged {
    u8 flag;
    u64 field_0x8;
    u64 field_0x10;
};

struct UnkTU2702Entry {
    u8 flag;
    u8 pad_0x1[7];
};

// The navigation request of the follow-path kind (vtable g_unk_7101a264d0).
struct UnkTU2702NavRequest {
    void* vtable;                                         // 0x0
    UnkTU2702OptVector field_0x8;                         // 0x8
    UnkTU2702OptValue field_0x18;                         // 0x18
    u64 field_0x20;                                       // 0x20
    u64 field_0x28;                                       // 0x28
    u8 field_0x30;                                        // 0x30
    u32 kind;                                             // 0x34
    u32 field_0x38;                                       // 0x38
    UnkTU2702OptValue field_0x3c[8];                      // 0x3c
    UnkTU2702OptVector field_0x7c;                        // 0x7c
    u8 pad_0x8c[4];
    u8 field_0x90;                                        // 0x90
    u8 pad_0x91;
    u8 field_0x92;                                        // 0x92
    u8 pad_0x93;
    u8 field_0x94;                                        // 0x94
    u8 pad_0x95[7];
    u8 field_0x9c;                                        // 0x9c
    u8 pad_0x9d;
    u8 field_0x9e;                                        // 0x9e
    UnkTU2702Flagged field_0xa0[2];                       // 0xa0
    u8 field_0xd0;                                        // 0xd0
    base::global::CRntVector<base::math::Vector3> points; // 0xd8
    u8 field_0x100;                                       // 0x100
    u8 pad_0x101;
    u8 field_0x102;                                       // 0x102
    u8 pad_0x103;
    u8 field_0x104;                                       // 0x104
    u8 pad_0x105;
    u8 field_0x106;                                       // 0x106
    u8 pad_0x107;

    UnkTU2702NavRequest()
        : vtable(g_unk_7101a264d0 + 0x10), field_0x20(0), field_0x28(0), field_0x30(0), kind(0),
          field_0x90(0), field_0x92(0), field_0x94(0), field_0x9c(0), field_0x9e(0), field_0xd0(0),
          points(15), field_0x100(0), field_0x102(0), field_0x104(0), field_0x106(0) {
        for (u32 i = 0; i < 2; i++) {
            field_0xa0[i].flag = 0;
            field_0xa0[i].field_0x8 = 0;
            field_0xa0[i].field_0x10 = 0;
        }
        kind = 2;
    }
    ~UnkTU2702NavRequest() {
        vtable = g_unk_7101a264d0 + 0x10;
        points.Free();
    }
};
static_assert(__builtin_offsetof(UnkTU2702NavRequest, field_0x7c) == 0x7c, "");
static_assert(__builtin_offsetof(UnkTU2702NavRequest, points) == 0xd8, "");
static_assert(sizeof(UnkTU2702NavRequest) == 0x108, "");

// The derived kind 4 (vtable g_unk_7101a264a8).
struct UnkTU2702NavRequest4 : UnkTU2702NavRequest {
    u8 pad_0x108[4];
    u8 field_0x10c;
    u8 pad_0x10d[7];
    u8 field_0x114;
    u8 pad_0x115;
    u8 field_0x116;
    u8 pad_0x117;
    u8 field_0x118;
    u8 pad_0x119;
    u8 field_0x11a;
    u8 pad_0x11b[5];
    u8 field_0x120;
    u8 pad_0x121[7];
    u8 field_0x128;
    u8 pad_0x129;
    u8 field_0x12a;
    u8 pad_0x12b[5];
    u8 field_0x130;
    u8 pad_0x131[7];
    u8 field_0x138;
    u8 pad_0x139;
    u8 field_0x13a;
    u8 pad_0x13b;
    u8 field_0x13c;
    u8 pad_0x13d[7];
    u8 field_0x144;
    u8 pad_0x145[7];
    u8 field_0x14c;
    u8 pad_0x14d;
    u8 field_0x14e;
    u8 pad_0x14f;
    UnkTU2702Entry field_0x150[5];

    UnkTU2702NavRequest4() {
        vtable = g_unk_7101a264a8 + 0x10;
        field_0x10c = 0;
        field_0x114 = 0;
        field_0x116 = 0;
        field_0x118 = 0;
        field_0x11a = 0;
        field_0x120 = 0;
        field_0x128 = 0;
        field_0x12a = 0;
        field_0x130 = 0;
        field_0x138 = 0;
        field_0x13a = 0;
        field_0x13c = 0;
        field_0x144 = 0;
        field_0x14c = 0;
        field_0x14e = 0;
        kind = 4;
        for (u32 i = 0; i < 5; i++) {
            field_0x150[i].flag = 0;
        }
    }
};
static_assert(sizeof(UnkTU2702NavRequest4) == 0x178, "");

// The record the navigation follows: +0x10 of its state is its kind.
struct UnkTU2702NavState {
    u8 pad_0x0[0x10];
    u32 kind;
};

struct UnkTU2702NavRecord {
    u8 pad_0x0[0x10];
    UnkTU2702NavState* state;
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
};

struct UnkTU2702Component;

struct UnkTU2702ComponentVtable {
    void* pad_0x0[0x440 / 8];
    bool (*vf_0x440)(UnkTU2702Component* self);
};

struct UnkTU2702Component {
    UnkTU2702ComponentVtable* vtable;
    u8 pad_0x8[0x28];
    UnkTU2702Owner* owner;  // 0x30
    u8 pad_0x38[0x1610 - 0x38];
    UnkTU2702Settings* settings;  // 0x1610
    u8 pad_0x1618[0x14688 - 0x1618];
    bool field_0x14688;
};
static_assert(__builtin_offsetof(UnkTU2702Component, field_0x14688) == 0x14688, "");

// The first record the navigation follows, or null.
static inline UnkTU2702NavRecord* CurrentRecord(UnkNavigation* navigation) {
    UnkTU2702NavRecord** list = static_cast<UnkTU2702NavRecord**>(navigation->field_0xb0);
    if (list == nullptr) {
        return nullptr;
    }
    return *list;
}

// Whether the navigation follows a record of the given kind.
static inline bool IsFollowing(UnkNavigation* navigation, u32 kind) {
    UnkTU2702NavRecord* record = CurrentRecord(navigation);
    return record != nullptr && record->state->kind == kind;
}

void fn_7101111060(UnkTU2702Component* self) {
    UnkNavigation* navigation = self->owner->navigation;
    if (navigation == nullptr || !self->vtable->vf_0x440(self) || !self->settings->field_0x49d) {
        return;
    }
    UnkTU2702NavRecord* record = CurrentRecord(navigation);
    if (record == nullptr) {
        return;
    }
    if (record->state->kind != 2) {
        if (record->state->kind != 4) {
            return;
        }
    }

    self->field_0x14688 = true;
    UnkActorTarget* animation = self->owner->animation;
    if (animation != nullptr &&
        !fn_7101178e6c(reinterpret_cast<UnkTakumakuComponent*>(animation), 12)) {
        fn_710117662c(animation, 12, 0, false, true, -1.0f);
        fn_7101178e08(animation, 11, false, true, -1.0f);
        fn_7101178e08(animation, 6, false, true, -1.0f);
    }

    if (IsFollowing(navigation, 2)) {
        UnkTU2702NavRequest request;
        UnkTU2702Settings* settings = self->settings;
        request.field_0x18.Set(settings->field_0x4a0);
        request.field_0x3c[4].Set(settings->field_0x4a4);
        fn_71006f4b0c(navigation, &request, 0);
    } else {
        UnkTU2702NavRequest4 request;
        UnkTU2702Settings* settings = self->settings;
        request.field_0x18.Set(settings->field_0x4a0);
        request.field_0x3c[4].Set(settings->field_0x4a4);
        fn_71006f4b0c(navigation, &request, 0);
    }
}
