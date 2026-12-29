// CWaterPlatformUsableComponent unit: the update. With the player inside the platform's area every Emmy gets the
// block (and is stopped while busy), otherwise it is taken back.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CComponent.h"
#include "game/CWaterPlatformUsableComponent.h"
#include "game/UnkActor.h"
#include "game/UnkEmmyRegistry_b55.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

char* fn_7100545560(char* p0);

struct UnkEmmy_laa5800 {
    u8 pad_0x0[0x29418];
    u8 timer[0xb0e];  // 0x29418
    bool field_0x29f26;
};
static_assert(__builtin_offsetof(UnkEmmy_laa5800, field_0x29f26) == 0x29f26, "layout");

struct UnkEmmyEntry_laa5800 {
    u8 pad_0x0[0x10];
    UnkEmmy_laa5800* emmy;
};

struct UnkWaterPlatform_laa5800 {
    u8 pad_0x0[0x5c5];
    bool field_0x5c5;
    u8 pad_0x5c6[2];
    u8 block[0x40];  // 0x5c8
    CVector2D area_min;  // 0x608
    CVector2D area_max;  // 0x610
};
static_assert(__builtin_offsetof(UnkWaterPlatform_laa5800, area_min) == 0x608, "layout");

static inline CVector3D UnkTranslation(const UnkActor* actor) {
    CVector3D v;
    v.x = actor->field_0x44;
    v.y = actor->field_0x54;
    v.z = actor->field_0x64;
    return v;
}

void fn_7100aa5800(UnkWaterPlatform_laa5800* self) {
    fn_71010c4234(reinterpret_cast<char*>(self));
    if (self->field_0x5c5)
        return;
    bool inside = false;
    if (auto* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310))) {
        CVector2D point;
        fn_710007b430(&point, &static_cast<const CVector3D&>(UnkTranslation(player)));
        if (point.x >= self->area_min.x && point.x <= self->area_max.x && point.y >= self->area_min.y &&
            point.y <= self->area_max.y)
            inside = true;
    }
    UnkEmmyList_b55& list = g_unk_71726af0a8->field_0x8;
    UnkEmmyEntry_laa5800** items = reinterpret_cast<UnkEmmyEntry_laa5800**>(list.storage);
    for (UnkEmmyEntry_laa5800 **it = items, **end = items + list.count; it != end; ++it) {
        UnkEmmyEntry_laa5800* entry = *it;
        UnkEmmy_laa5800* emmy = entry ? entry->emmy : nullptr;
        if (inside) {
            fn_710110f97c(emmy, self->block);
            if ((fn_710002fb70(emmy->timer) || emmy->field_0x29f26) &&
                !fn_7100aa5980(reinterpret_cast<UnkWaterPlatform_A5_b73*>(self)))
                fn_7100545560(reinterpret_cast<char*>(emmy));
        } else {
            fn_710110fae4(emmy, self->block);
        }
    }
}
