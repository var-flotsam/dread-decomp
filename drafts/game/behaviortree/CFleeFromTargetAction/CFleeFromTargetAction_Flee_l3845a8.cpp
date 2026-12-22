// behaviortree::CFleeFromTargetAction's unit: the step that sends the owner to the flee point and, once it
// is there, plays the arrival request if the action has no name set. Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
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

struct UnkFleeSettings_l3845a8 {
    u8 pad_0x0[0xc5];
    bool field_0xc5;
};

struct UnkFleeAI_l3845a8 {
    u8 pad_0x0[0x1610];
    UnkFleeSettings_l3845a8* settings;  // 0x1610
};

struct UnkFleeCallback_l3845a8 {
    void* context;
    void* callback;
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

// A point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkFleePointTarget_l3845a8 {
    void** vtable;
    CVector3D point;
};

struct UnkFleeGotoParams_l3845a8 {
    void** vtable;
    f32 dir_x;  // 0x8
    f32 dir_y;
    f32 dir_z;
    bool field_0x14;
    u8 pad_0x15[0x3];
    f32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[0x3];
    UnkFleeCallback_l3845a8 callback;  // 0x20
    bool has_callback;                 // 0x30
    u8 pad_0x31[0x3];
    u32 field_0x34;
    f32 field_0x38;
    bool field_0x3c;
    bool field_0x3d;
    bool field_0x3e;
    bool field_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48[2];
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool field_0x88;

    UnkFleeGotoParams_l3845a8() {
        field_0x1c = false;
        field_0x3c = false;
        vtable = g_unk_7101a25b38 + 2;
        dir_x = 0.0f;
        dir_y = 0.0f;
        dir_z = 0.0f;
        field_0x14 = false;
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        field_0x58 = false;
        field_0x88 = false;
        field_0x34 = 1;
        value = base::reflection::refl_EmptyValue();
        field_0x48[0] = 0;
        field_0x48[1] = 0;
    }
    ~UnkFleeGotoParams_l3845a8() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    void SetValue(const CType* type, const void* object) {
        fn_71000a1c60(&value);
        fn_71000a18d4(&value, type, object, false);
    }
};

// The parameter block of kind 5 (game_s2/UnkParams.h), with the flag at +0x3a.
struct UnkFleeArrivalParams_l3845a8 {
    void** vtable;
    u8 field_0x8[13];
    u8 pad_0x15[3];
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u8 field_0x20[16];
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38;
    u8 field_0x39;
    u8 field_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

inline CVector3D UnkFleePosition_l3845a8(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

inline const CRntString& UnkReadFleeText_l3845a8(UnkFleeAction_l3845a8* self) {
    ++self->text->reads;
    return self->text->value;
}

inline bool UnkFleeTextIs_l3845a8(UnkFleeAction_l3845a8* self, const CRntString& text) {
    return UnkReadFleeText_l3845a8(self).key == text.key;
}

bool fn_71003845a8(UnkFleeAction_l3845a8* self) {
    const CVector3D position = UnkFleePosition_l3845a8(self->owner);
    const f32 dx = self->point.x - position.x;
    const f32 dy = self->point.y - position.y;
    const f32 dz = self->point.z - position.z;
    if (dx * dx + dy * dy + dz * dz <= self->distance * self->distance) {
        self->reached = true;
    }
    if (self->reached) {
        if (UnkFleeTextIs_l3845a8(self, CRntString(g_empty_text))) {
            UnkFleeArrivalParams_l3845a8 params;
            __builtin_memset(params.field_0x8, 0, 13);
            params.vtable = g_unk_7101a25b10 + 2;
            __builtin_memset(params.field_0x20, 0, 16);
            params.field_0x30 = 0;
            params.field_0x34 = 5;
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
        target.point = self->point;
        params.field_0x88 = true;
        params.SetValue(fn_7100701c54(), &target);
        params.field_0x40 = true;
        params.field_0x3c = true;
        params.field_0x3f = self->field_0x50;
        params.field_0x38 = self->distance;
        params.field_0x18 = 1.0f;
        params.field_0x1c = true;
        const bool allowed = !(self->ai && self->ai->settings) || self->ai->settings->field_0xc5;
        params.field_0x3e = true;
        params.field_0x3d = self->field_0x58 || allowed;
        fn_71006f4b0c(self->navigation, &params, 1);
        return true;
    }
    return false;
}
