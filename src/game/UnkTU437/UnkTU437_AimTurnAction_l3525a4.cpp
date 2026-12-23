// Unit 437 (aim component): picks the turn action for the aim and fills the animation request for it,
// keeping the aim's state at 7 while turning by a large angle. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "game/CAutofocusAimCameraCtrlTunable.h"
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU363.h"
#include "game/UnkTU1730.h"
#include "types.h"

// A probe result, constructed by fn_71002878dc and destroyed by fn_7100287954.
struct UnkProbe_l3525a4 {
    s16 id;
    u8 field_0x2;
    u8 pad_0x3[9];
    f32 field_0xc;

    UnkProbe_l3525a4() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkProbe_l3525a4() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
    bool IsValid() const { return id != -1 && field_0x2 != 0xff; }
};

struct UnkAimTimeline_l3525a4 {
    void** vtable;
    void vf_0x2e8(UnkProbe_l3525a4* a, bool* flag_a, UnkProbe_l3525a4* b, bool* flag_b) {
        reinterpret_cast<void (*)(UnkAimTimeline_l3525a4*, UnkProbe_l3525a4*, bool*, UnkProbe_l3525a4*, bool*)>(
            vtable[0x2e8 / 8])(this, a, flag_a, b, flag_b);
    }
};

struct UnkAimOwner_l3525a4 {
    u8 pad_0x0[0x38];
    f32 matrix[16];  // 0x38
    u8 pad_0x78[0x190];
    UnkAimTimeline_l3525a4* timeline;  // 0x208
    u8 pad_0x210[0x60];
    UnkInventory* inventory;  // 0x270
};
static_assert(__builtin_offsetof(UnkAimOwner_l3525a4, timeline) == 0x208, "timeline");
static_assert(__builtin_offsetof(UnkAimOwner_l3525a4, inventory) == 0x270, "inventory");

struct UnkAimCtrl_l3525a4 {
    u8 pad_0x0[0x30];
    UnkAimOwner_l3525a4* owner;  // 0x30
};

struct UnkAimTunable_l3525a4 {
    u8 pad_0x0[0x21];
    bool field_0x21;
};

struct UnkAimTurn_l3525a4 {
    UnkAimCtrl_l3525a4* ctrl;  // 0x0
    s32* state;                // 0x8
    f32** angle_out;           // 0x10
};

bool fn_71003451c8(UnkAimCtrl_l3525a4* ctrl, base::math::Vector3* point);
f32 fn_7100345464(UnkAimCtrl_l3525a4* ctrl, bool flipped);

static inline const CGameBBPropID& GetQualifiedId_l3525a4(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline s64 Id_l3525a4(u64 hash) {
    return static_cast<s64>(hash);
}

static inline f32 Sign_l3525a4(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

static inline base::math::Vector3 Position_l3525a4(const UnkAimOwner_l3525a4* owner) {
    return base::math::Vector3(owner->matrix[3], owner->matrix[7], owner->matrix[11]);
}

// Whether the point is on the other side of the owner from the way it faces.
static inline bool IsBehind_l3525a4(const UnkAimOwner_l3525a4* owner, const base::math::Vector3& point) {
    const base::math::Vector3 position = Position_l3525a4(owner);
    const base::math::Vector3 target = point;
    f32 delta = target.x - position.x;
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->matrix));
    f32 facing = m.m[2];
    return Sign_l3525a4(delta) != Sign_l3525a4(facing);
}

static inline void Limit_l3525a4(f32& angle, const UnkProbe_l3525a4& probe) {
    if (probe.IsValid() && probe.field_0xc < 62.0f) {
        const f32 limit = probe.field_0xc - 62.0f;
        if (angle < limit)
            angle = limit;
    }
}

bool fn_71003525a4(UnkAimTurn_l3525a4* self, ActionInsertRequest* request) {
    UnkAimCtrl_l3525a4* ctrl = self->ctrl;
    UnkInventory* inventory = ctrl->owner->inventory;
    if (!inventory || !fn_71011428bc(inventory, GetQualifiedId_l3525a4(g_unk_717275ac18))) {
        if (!reinterpret_cast<const UnkAimTunable_l3525a4*>(&g_tunable_autofocus_aim_camera_ctrl)->field_0x21)
            return false;
    }

    *request = ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                   base::global::timeline::AllLayers().bits);
    *self->state = 7;

    bool flipped;
    f32 angle;
    {
        base::math::Vector3 point = base::math::Vector3(0.0f, 0.0f, 0.0f);
        if (fn_71003451c8(ctrl, &point) && IsBehind_l3525a4(ctrl->owner, point))
            flipped = true;
        else
            flipped = false;
        angle = fn_7100345464(ctrl, flipped);
    }

    UnkProbe_l3525a4 front;
    UnkProbe_l3525a4 back;
    bool front_flag = false;
    bool back_flag = false;
    if (ctrl->owner->timeline)
        ctrl->owner->timeline->vf_0x2e8(&front, &front_flag, &back, &back_flag);

    if (flipped)
        Limit_l3525a4(angle, front);
    else
        Limit_l3525a4(angle, back);

    if (angle + 30.0f >= 0.0f && angle - 30.0f <= 0.0f) {
        if (flipped) {
            request->action = Id_l3525a4(0x77524a2f49e86d76);
            return true;
        }
        request->action = Id_l3525a4(0xe44e8c50e893562a);
        if (front.IsValid() && front.field_0xc < 62.0f) {
            request->action = Id_l3525a4(0xaafccaf5fb3e9a4c);
        } else if (back.IsValid() && back.field_0xc < 62.0f) {
            if (f32* out = *self->angle_out)
                *out = 62.0f - back.field_0xc;
            request->action = Id_l3525a4(0xf335a18d7b2cf40f);
        }
        *self->state = 6;
    } else {
        if (f32* out = *self->angle_out)
            *out = angle;
        request->action = flipped ? Id_l3525a4(0xce302f5ecc6dd2da) : Id_l3525a4(0xf335a18d7b2cf40f);
    }

    return true;
}
