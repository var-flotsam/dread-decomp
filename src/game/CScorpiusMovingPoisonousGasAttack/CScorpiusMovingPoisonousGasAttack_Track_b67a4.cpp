// CScorpiusMovingPoisonousGasAttack's unit (tools/tu_map.py): the track listener that
// CScorpiusMovingPoisonousGasAttack_b38.cpp's start links (context = the attack). On an event of kind 2
// whose source's descriptor (+0x8 -> +0x10 -> +0x38) is g_unk_7172703310, the owner's target (+0x298)
// gets a kind-5 parameter block (game_s2/UnkParams.h) facing along the third column of the owner's
// matrix. Always answers true.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkBlock_7101a25b10.h"
#include "game_s2/UnkParams.h"
#include "types.h"

extern __attribute__((visibility("hidden"))) void* g_unk_7172703310;

struct UnkGasTrackDesc_b67a4 {
    u8 pad_0x0[0x38];
    void* kind;  // 0x38
};

struct UnkGasTrackSource_b67a4 {
    u8 pad_0x0[0x10];
    UnkGasTrackDesc_b67a4* desc;  // 0x10
};

struct UnkGasTrackEvent_b67a4 {
    u32 type;
    u8 pad_0x4[4];
    UnkGasTrackSource_b67a4* source;  // 0x8
};

struct UnkGasTrackAttack_b67a4 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
};

bool CScorpiusMovingPoisonousGasAttack_OnEventSendFacingToTarget(UnkGasTrackAttack_b67a4* self, const UnkGasTrackEvent_b67a4* event) {
    if (event->type == 2 && event->source->desc->kind == g_unk_7172703310) {
        UnkActor* owner = self->owner;
        if (owner) {
            if (void* target = owner->field_0x298) {
                UnkBlock_7101a25b10 params;
                params.field_0x1c = 0;
                params.field_0x8.value = {};
                params.field_0x8.has_value = false;
                params.field_0x30 = 0;
                params.field_0x20 = nullptr;
                params.field_0x28 = nullptr;
                params.vtable = g_unk_7101a25b10 + 2;
                params.field_0x39 = 0;
                params.field_0x3b = 0;
                params.field_0x3d = 0;
                params.field_0x34 = 5;
                const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38));
                f32 x = m.m[2];
                f32 y = m.m[6];
                f32 z = m.m[10];
                params.field_0x8.value.x = x;
                params.field_0x8.value.y = y;
                params.field_0x8.value.z = z;
                params.field_0x8.has_value = true;
                fn_71006f4b0c(target, &params, 0);
            }
        }
    }
    return true;
}
