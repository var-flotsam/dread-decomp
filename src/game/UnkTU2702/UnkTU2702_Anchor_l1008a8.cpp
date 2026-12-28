// Unit 2702 (hint CAIComponent): the point others aim at: the owner's position, the one its linked component
// keeps when asked for, or, when the settings or a CCharClassUseDCCenterTrack say so, the point the owner's
// component at +0x228 gives for the id table's key at +0xd60.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSluggerPos.h"
#include "game/UnkTU2702.h"
#include "reflected/CCharClassUseDCCenterTrack.h"
#include "types.h"

struct UnkAnchorLink_l1008a8 {
    u8 pad_0x0[0x290];
    f32 x;  // 0x290
    u8 pad_0x294[0xc];
    f32 y;  // 0x2a0
    u8 pad_0x2a4[0xc];
    f32 z;  // 0x2b0
};

struct UnkAnchorOwner_l1008a8 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1f8 - 0x68];
    UnkAnchorLink_l1008a8* link;  // 0x1f8
    u8 pad_0x200[0x220 - 0x200];
    UnkAnimationComponent* animation;  // 0x220
    void* model;                       // 0x228
};

struct UnkAnchorSettings_l1008a8 {
    u8 pad_0x0[0x40a];
    bool use_center;  // 0x40a
};

struct UnkAnchorAI_l1008a8 {
    u8 pad_0x0[0x30];
    UnkAnchorOwner_l1008a8* owner;  // 0x30
    u8 pad_0x38[0x1610 - 0x38];
    UnkAnchorSettings_l1008a8* settings;  // 0x1610
};

// Replaces the point with the one the owner's component gives for the id table's key, if it has one.
inline void AskModelCenter(const UnkAnchorOwner_l1008a8* owner, UnkSluggerPos* point) {
    UnkSluggerPos center(0.0f, 0.0f, 0.0f);
    if (void* model = owner->model) {
        u64 id = GameManagerIdTable().field_0xd60.data->Key();
        if (fn_710117364c(model, &id, reinterpret_cast<UnkGrappleAnswer_b50*>(&center)))
            *point = center;
    }
}

UnkSluggerPos fn_71011008a8(void* ai, u32 index) {
    UnkAnchorAI_l1008a8* self = static_cast<UnkAnchorAI_l1008a8*>(ai);
    UnkSluggerPos result(self->owner->x, self->owner->y, self->owner->z);
    if (index & 1) {
        if (UnkAnchorLink_l1008a8* link = self->owner->link)
            result = UnkSluggerPos(link->x, link->y, link->z);
    }
    if (self->settings->use_center) {
        AskModelCenter(self->owner, &result);
    } else {
        UnkAnimationComponent* animation = self->owner->animation;
        if (animation && fn_710117b348(animation, CCharClassUseDCCenterTrack::refl_GetClass()))
            AskModelCenter(self->owner, &result);
    }
    return result;
}
