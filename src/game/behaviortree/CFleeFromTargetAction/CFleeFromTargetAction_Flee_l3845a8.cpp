// behaviortree::CFleeFromTargetAction's unit: sends the owner to the flee point and, once it is there, stops the
// navigation if the action's text is empty. Returns whether a request was sent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkActor.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CRntString;
using base::math::CVector3D;
using base::reflection::CType;
using base::reflection::UnkReflValue;

extern void* g_unk_7101a25b60[];

// The text value the action reads, with its read count.
struct UnkFleeText_l3845a8 {
    u8 pad_0x0[0x10];
    CRntString value;  // 0x10
    u8 pad_0x40[0x4];
    u32 reads;  // 0x44
};

struct UnkFleeCharClass_l3845a8 {
    u8 pad_0x0[0xc5];
    u8 field_0xc5;
};

struct UnkFleeAI_l3845a8 {
    u8 pad_0x0[0x1610];
    UnkFleeCharClass_l3845a8* char_class;  // 0x1610
};

struct UnkFleeCallback_l3845a8 {
    void* context;
    void* function;
};

struct UnkFleeAction_l3845a8 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkFleeAI_l3845a8* ai;  // 0x30
    void* navigation;       // 0x38
    f32 distance;           // 0x40
    u8 pad_0x44[0xc];
    bool field_0x50;
    u8 pad_0x51[0x7];
    bool field_0x58;
    u8 pad_0x59[0x7];
    UnkFleeCallback_l3845a8 on_arrival;  // 0x60
    CVector3D point;                     // 0x70
    bool reached;                        // 0x7c
    u8 pad_0x7d[0x3];
    UnkFleeText_l3845a8* text;  // 0x80
};

// The target of a goto-point request: a point (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkFleePointTarget_l3845a8 {
    void** vtable;
    f32 x;
    f32 y;
    f32 z;
};

// The goto-point request block handed to fn_71006f4b0c (the vtable-0x7101a25b38 kind).
struct UnkFleeGotoParams_l3845a8 {
    void** vtable;
    u8 field_0x8[13];
    u8 pad_0x15[0x3];
    f32 speed;       // 0x18
    bool has_speed;  // 0x1c
    u8 pad_0x1d[0x3];
    UnkFleeCallback_l3845a8 callback;  // 0x20
    bool has_callback;                 // 0x30
    u8 pad_0x31[0x3];
    u32 field_0x34;
    f32 distance;       // 0x38
    bool has_distance;  // 0x3c
    u8 field_0x3d;
    bool field_0x3e;
    bool field_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48;
    u64 field_0x50;
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool has_value;      // 0x88

    UnkFleeGotoParams_l3845a8() {
        has_speed = false;
        has_distance = false;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        __builtin_memset(field_0x8, 0, 13);
        field_0x6a = false;
        field_0x58 = false;
        value = base::reflection::refl_EmptyValue();
        has_value = false;
        field_0x34 = 1;
        field_0x48 = 0;
        field_0x50 = 0;
    }
    ~UnkFleeGotoParams_l3845a8() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    // Replaces the value with a copy of the object.
    void SetValue(const CType* type, const void* object) {
        fn_71000a1c60(&value);
        fn_71000a18d4(&value, type, object, false);
    }
};

// The parameter block of kind 5 (game_s2/UnkParams.h), with the flag at +0x3a.
struct UnkFleeStopParams_l3845a8 {
    void** vtable;
    CVector3D field_0x8;
    u8 field_0x14;
    u8 pad_0x15[3];
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    UnkFleeCallback_l3845a8 field_0x20;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    u8 pad_0x38;
    u8 field_0x39;
    u8 field_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

static inline const CRntString& ReadText(UnkFleeAction_l3845a8* self) {
    ++self->text->reads;
    return self->text->value;
}

static inline bool TextIs(UnkFleeAction_l3845a8* self, const CRntString& text) {
    return ReadText(self).key == text.key;
}

static inline bool HasArrived(const UnkFleeAction_l3845a8* self) {
    const UnkActor* owner = self->owner;
    return DistanceSq(self->point, CVector3D{owner->field_0x44, owner->field_0x54, owner->field_0x64}) <=
           self->distance * self->distance;
}

struct UnkFleeFromTarget_l3849ec;  // the action, as its update sees it

// CLEANUP(steering): fixed-store: the parameter block built inline, its first members zeroed in one run
bool fn_71003845a8(UnkFleeFromTarget_l3849ec* action) {
    auto* self = reinterpret_cast<UnkFleeAction_l3845a8*>(action);
    if (HasArrived(self))
        self->reached = true;

    if (self->reached) {
        if (TextIs(self, CRntString(g_empty_text))) {
            UnkFleeStopParams_l3845a8 params;
            params.field_0x8 = {};
            params.field_0x14 = 0;
            params.field_0x20.context = nullptr;
            params.field_0x20.function = nullptr;
            params.field_0x30 = 0;
            params.vtable = g_unk_7101a25b10 + 2;
            params.kind = 5;
            params.field_0x39 = 0;
            params.field_0x3d = 0;
            params.field_0x18 = 0;
            params.field_0x1c = 1;
            params.field_0x3a = 1;
            params.field_0x3b = 1;
            fn_71006f4b0c(self->navigation, &params, 1);
            return true;
        }
    } else if (self->navigation && self->ai) {
        UnkFleeGotoParams_l3845a8 params;
        params.callback = self->on_arrival;
        params.has_callback = true;
        UnkFleePointTarget_l3845a8 target;
        target.vtable = g_unk_7101a25b60 + 2;
        target.x = self->point.x;
        target.y = self->point.y;
        target.z = self->point.z;
        params.has_value = true;
        params.SetValue(fn_7100701c54(), &target);
        bool field_0x50 = self->field_0x50;
        f32 distance = self->distance;
        UnkFleeAI_l3845a8* ai = self->ai;
        params.field_0x3f = field_0x50;
        params.field_0x40 = true;
        params.distance = distance;
        params.has_distance = true;
        params.speed = 1.0f;
        params.has_speed = true;
        u8 allowed = ai && ai->char_class ? ai->char_class->field_0xc5 : 1;
        params.field_0x3d = self->field_0x58 ? 1 : allowed;
        params.field_0x3e = true;
        fn_71006f4b0c(self->navigation, &params, 1);
        return true;
    }
    return false;
}
