// behaviortree::CScorpiusRegereratingMaskAction unit: the track event handler. A started track event whose name
// holds a text sets the mode and wakes the AI; a stopped one for the mask track sends the animation request.
// Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CScorpiusAIComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_7172703bc0 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172703bc8 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172703bd0 __attribute__((visibility("hidden")));
char* fn_710069408c(char* p0);

struct UnkMaskEventInfo_l68d050 {
    u8 pad_0x0[0x14];
    u32 field_0x14;
    u8 pad_0x18[0x20];
    CStrId name;  // 0x38
};

struct UnkMaskEventRef_l68d050 {
    u8 pad_0x0[0x10];
    UnkMaskEventInfo_l68d050* info;
};

struct UnkMaskEventTrack_l68d050 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkMaskEvent_l68d050 {
    s32 kind;
    u8 pad_0x4[4];
    UnkMaskEventRef_l68d050* ref;
    UnkMaskEventTrack_l68d050* track;
};

struct UnkMaskAI_l68d050 : base::reflection::ReflectedObject {};

struct UnkMaskOwner_l68d050 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkMaskAI_l68d050* ai;  // 0x240
};

struct UnkMaskAction_l68d050 {
    u8 pad_0x0[0x18];
    UnkMaskOwner_l68d050* owner;  // 0x18
    u8 pad_0x20[0xc];
    s32 field_0x2c;
    u8 pad_0x30[4];
    s32 field_0x34;
};

// Whether the id's text holds the text of `part` (an empty id holds nothing).
static inline bool NameHas(const CStrId& name, const CStrId& part) {
    ++name.data->reads;
    if (name.data == &g_string_pool->empty)
        return false;
    const base::global::CRntString* str = &name.data->String();
    return CRntString_Contains(str, part.Text());
}

static inline UnkMaskAI_l68d050* AsScorpiusAI(UnkMaskAI_l68d050* ai) {
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100690c74()) ? ai : nullptr;
}

bool fn_710068d050(UnkMaskAction_l68d050* self, UnkMaskEvent_l68d050* event) {
    if (event->kind == 3) {
        if (NameHas(event->ref->info->name, g_unk_7172703bc8)) {
            if (UnkMaskAI_l68d050* ai = AsScorpiusAI(self->owner->ai)) {
                self->field_0x2c = 3;
                fn_710069408c(reinterpret_cast<char*>(ai));
            }
        }
    }
    if (event->kind == 1 && event->ref->info->field_0x14 == 0) {
        if (!NameHas(event->ref->info->name, g_unk_7172703bc8)) {
            UnkAnimationComponent* animation = self->owner->animation;
            if (fn_710117b348(animation, fn_7100c4b288())) {
                if (UnkMaskAI_l68d050* ai = AsScorpiusAI(self->owner->ai))
                    fn_710069409c(reinterpret_cast<UnkScorpiusAI_b59a4*>(ai), reinterpret_cast<const UnkScorpiusKey_b59a4*>(&g_unk_7172703bd0), false, -1.0f, -1.0f);
            }
        }
    }
    u64 hash = event->kind == 1 ? event->track->hash : 0;
    if (event->kind == 1 && hash == 0x722b01c64fe0ffe0 && event->ref->info->name.data == g_unk_7172703bc0.data) {
        UnkAnimationComponent* animation = self->owner->animation;
        if (fn_710117b348(animation, fn_7100c4b288())) {
            if (base::reflection::refl_EmitU32(animation, 0x853e6bd05d46ce98, hash, 0x102, &g_action_blend_time_default,
                                               &g_anim_time_ref_start)) {
                self->field_0x34 = 0;
                fn_7100692c8c(reinterpret_cast<CScorpiusAIComponent*>(AsScorpiusAI(self->owner->ai)), true, true);
            }
        }
    }
    return true;
}
