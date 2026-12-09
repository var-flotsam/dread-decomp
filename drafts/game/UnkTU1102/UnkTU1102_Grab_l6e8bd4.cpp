// CXParasiteAIComponent's unit (tools/tu_map.py 1102): refreshes the parasite's flag from the blackboard and,
// when the parasite is free and its target's bounds reach the owner, drops its effect part, sends the owner
// a fixed request and switches to mode 7. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/CVector.h"
#include "game/CBlackboard.h"
#include "game/CCharacterMovement.h"
#include "game/CFXComponent.h"
#include "game/UnkActor.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU1102.h"
#include "game/UnkXParasiteAI.h"
#include "game/UnkXParasiteMode_A3_b75.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

struct UnkPropertyName;
extern UnkPropertyName g_unk_717270b8d8 __attribute__((visibility("hidden")));  // the property in it

struct UnkWorld;
struct UnkPart;
struct UnkRinkaControl_ruc;

struct UnkXParasiteKeyed_8208 {
    u8 pad_0x0[0x30];
    u64 key;  // 0x30
};
extern UnkXParasiteKeyed_8208* g_unk_717270b910[2] __attribute__((visibility("hidden")));

struct UnkXParasitePartHandle_8208 {
    u8 pad_0x0[0xb];
    u8 field_0xb;
};

bool fn_710010d08c(char* p0, char* p1, f32 f0);

// The component's settings (+0x146c8) and the float at +0x146fc, which UnkXParasiteAI does not name yet.
struct UnkXParasiteSettings_l6e8bd4 {
    u8 pad_0x0[0x50c];
    f32 reach;  // 0x50c
};

struct UnkXParasiteView_l6e8bd4 {
    u8 pad_0x0[0x146c8];
    UnkXParasiteSettings_l6e8bd4* settings;  // 0x146c8
    u8 pad_0x146d0[0x146fc - 0x146d0];
    f32 progress;  // 0x146fc
};

// The target's shape as far as this function reads it: its bounds, refreshed (vtable slot 0x98) when dirty.
struct UnkXParasiteBox_l6e8bd4 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};

struct UnkXParasiteTargetShape_l6e8bd4 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkXParasiteBox_l6e8bd4 bounds;  // 0x40
    u8 pad_0x50[0x10];
    bool dirty;  // 0x60
    void Refresh() { reinterpret_cast<void (*)(UnkXParasiteTargetShape_l6e8bd4*)>(vtable[0x98 / 8])(this); }
};

void fn_71006e8bd4(UnkXParasiteAI* self) {
    UnkXParasiteView_l6e8bd4* view = reinterpret_cast<UnkXParasiteView_l6e8bd4*>(self);
    {
        bool flag = self->field_0x146e8;
        if (CBlackboard::CSection* section = fn_7101047270(&self->blackboard, g_unk_71726b7cb8))
            fn_710006d11c(section, reinterpret_cast<const base::global::CStrId*>(&g_unk_717270b8d8), &flag);
        fn_71006ea3fc(self, flag);
    }
    if (!self->field_0x146e8 || self->field_0x146e9)
        return;
    if (self->field_0x14798 && self->field_0x14798->target)
        return;
    switch (self->state) {
    case 6:
        break;
    case 7:
        return;
    default:
        if (!(view->progress >= 0.3f))
            return;
        break;
    }
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target)
        return;
    auto* shape = reinterpret_cast<UnkXParasiteTargetShape_l6e8bd4*>(
        fn_7100976588(reinterpret_cast<UnkFlagged*>(target->field_0x1f8)));
    if (shape->dirty)
        shape->Refresh();
    UnkXParasiteBox_l6e8bd4 box;
    box.min_x = shape->bounds.min_x;
    box.min_y = shape->bounds.min_y;
    box.max_x = shape->bounds.max_x;
    box.max_y = shape->bounds.max_y;
    base::math::CVector2D point;
    base::math::CVector3D position = {self->owner->field_0x44, self->owner->field_0x54, self->owner->field_0x64};
    fn_710007b430(&point, &position);
    if (!fn_710010d08c(reinterpret_cast<char*>(&box), reinterpret_cast<char*>(&point), view->settings->reach))
        return;
    if (self->field_0x14724 != 4) {
        if (void* control = self->owner->field_0x280) {
            UnkPart* part = fn_7101152b90(static_cast<UnkWorld*>(control), g_unk_717270b910[0]->key);
            if (part && fn_710114e668(reinterpret_cast<UnkObject*>(control),
                                      reinterpret_cast<UnkXParasitePartHandle_8208*>(part)->field_0xb)) {
                fn_7100146e60(reinterpret_cast<UnkSwitchObject*>(part), false);
                fn_710115596c(static_cast<UnkRinkaControl_ruc*>(control), part);
            }
        }
    }
    if (void* animation = self->owner->field_0x220) {
        base::reflection::UnkReflTypeIdArg request;
        request.id = 0;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, 0x2f08979f49e7fa95, 0xf4061ff25a2163d6, &request,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
    }
    UnkXParasiteMode_A3_b75 mode;
    mode.kind = 7;
    fn_71006e9384(self, &mode);
}
