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

struct UnkMsg_b152 {
    s16 id;
    u8 field_0x2;
    u8 pad_0x3[9];
    f32 field_0xc;
};

struct UnkAimTimeline_l3525a4 {
    void** vtable;
    void vf_0x2e8(UnkMsg_b152* a, bool* flag_a, UnkMsg_b152* b, bool* flag_b) {
        reinterpret_cast<void (*)(UnkAimTimeline_l3525a4*, UnkMsg_b152*, bool*, UnkMsg_b152*, bool*)>(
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

static inline s64 Id(u64 hash) {
    return static_cast<s64>(hash);
}

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

static inline bool Usable(const UnkMsg_b152& m) {
    return m.id != -1 && m.field_0x2 != 0xff && m.field_0xc < 62.0f;
}

bool fn_71003525a4(UnkAimTurn_l3525a4* self, ActionInsertRequest* request) {
    UnkAimCtrl_l3525a4* ctrl = self->ctrl;
    UnkInventory* inventory = ctrl->owner->inventory;
    if (!inventory || !fn_71011428bc(inventory, GetQualifiedId_l3525a4(g_unk_717275ac18))) {
        if (!reinterpret_cast<const UnkAimTunable_l3525a4*>(&g_unk_717270f910)->field_0x21)
            return false;
    }

    *request = ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                   base::global::timeline::AllLayers().bits);
    *self->state = 7;

    bool flipped;
    f32 angle;
    {
        base::math::Vector3 point = base::math::Vector3(0.0f, 0.0f, 0.0f);
        flipped = false;
        if (fn_71003451c8(ctrl, &point)) {
            UnkAimOwner_l3525a4* owner = ctrl->owner;
            f32 base_x = owner->matrix[3];
            f32 delta = point.x - base_x;
            const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->matrix));
            f32 facing = m.m[2];
            if (!(Sign(delta) == Sign(facing)))
                flipped = true;
        }
        angle = fn_7100345464(ctrl, flipped);
    }

    UnkMsg_b152 front;
    UnkMsg_b152 back;
    fn_71002878dc(&front);
    fn_71002878dc(&back);
    bool front_flag = false;
    bool back_flag = false;
    if (ctrl->owner->timeline)
        ctrl->owner->timeline->vf_0x2e8(&front, &front_flag, &back, &back_flag);

    if (flipped) {
        if (Usable(front)) {
            f32 limit = front.field_0xc + -62.0f;
            if (angle < limit)
                angle = limit;
        }
    } else {
        if (Usable(back)) {
            f32 limit = back.field_0xc + -62.0f;
            if (angle < limit)
                angle = limit;
        }
    }

    if (angle + 30.0f < 0.0f || angle - 30.0f > 0.0f) {
        if (f32* out = *self->angle_out)
            *out = angle;
        request->action = flipped ? Id(0xce302f5ecc6dd2da) : Id(0xf335a18d7b2cf40f);
    } else if (flipped) {
        request->action = Id(0x77524a2f49e86d76);
    } else {
        request->action = Id(0xe44e8c50e893562a);
        if (Usable(front)) {
            request->action = Id(0xaafccaf5fb3e9a4c);
        } else if (Usable(back)) {
            if (f32* out = *self->angle_out)
                *out = 62.0f - back.field_0xc;
            request->action = Id(0xf335a18d7b2cf40f);
        }
        *self->state = 6;
    }

    fn_7100287954(&back);
    fn_7100287954(&front);
    return true;
}
