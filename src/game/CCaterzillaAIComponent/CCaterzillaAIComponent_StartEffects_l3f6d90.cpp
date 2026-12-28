// CCaterzillaAIComponent's unit: when the owner has an effect sink (+0x218), sends it an effect block and a
// kind-6 block to the owner's +0x298, stores the owner's matrix column at +0x146e0 and a flag at +0x146e8;
// then, when the flag at +0x146dc is set, gives the owner's timeline an id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CEnemyMovement.h"
#include "game/UnkEffectParams_b0117.h"
#include "game/UnkTU1122.h"
#include "game/UnkTU55.h"
#include "game/UnkTimelineCalls.h"
#include "game/behaviortree/CGoToSideAction.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkTimelineKey_3f6d90;
extern UnkTimelineKey_3f6d90 g_unk_71016493b0;  // reached through the GOT

struct UnkMovement_3f6d90 {
    void** vtable;
    u8 pad_0x8[0xf1];
    u8 field_0xf9;
};

struct UnkOwner_3f6d90 {
    u8 pad_0x0[0x38];
    u8 field_0x38[0x1b8];
    UnkMovement_3f6d90* field_0x1f0;
    u8 pad_0x1f8[0x20];
    void* field_0x218;
    u8 pad_0x220[0x78];
    void* field_0x298;
    u8 pad_0x2a0[0x48];
    UnkTimelineComponent* field_0x2e8;
};

struct UnkSinkState_3f6d90 {
    u8 pad_0x0[0x89];
    u8 field_0x89;
    u8 pad_0x8a[0x124 - 0x8a];
    u8 field_0x124;
};

struct UnkKind6_3f6d90 {
    void** vtable;
    u8 field_0x8[13];
    u8 pad_0x15[3];
    f32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u8 field_0x20[16];
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 field_0x38;
    u8 field_0x39;
};

struct UnkVec3 {
    u32 x;
    u32 y;
    u32 z;
};

struct UnkCaterzilla_3f6d90 {
    u8 pad_0x0[0x30];
    UnkOwner_3f6d90* owner;
    u8 pad_0x38[0x146a4];
    u8 field_0x146dc;
    u8 pad_0x146dd[3];
    u8 field_0x146e0[4];
    u8 pad_0x146e4[4];
    u8 field_0x146e8;
};

static inline bool Differs_3f6d90(void* sink) {
    UnkSinkState_3f6d90* state =
        fn_71010cc3a4(sink) == 1
            ? reinterpret_cast<UnkSinkState_3f6d90*>(&static_cast<UnkMovement_l702ec4*>(sink)->state)
            : nullptr;
    return (state->field_0x124 != 0) ^ (state->field_0x89 != 0);
}

static inline u32 AsU32(const f32& value) {
    u32 bits;
    __builtin_memcpy(&bits, &value, 4);
    return bits;
}

void fn_71003f6d90(UnkCaterzilla_3f6d90* self) {
    void* sink = self->owner->field_0x218;
    if (sink) {
        UnkEffectParams_b0117 effect;
        effect.field_0xc = 0;
        effect.field_0x14 = 0;
        __builtin_memset(effect.field_0x18, 0, 13);
        __builtin_memset(effect.field_0x28, 0, 13);
        effect.vtable = g_unk_7101a24db8 + 2;
        effect.field_0x3d = 0;
        effect.field_0x41 = 0;
        effect.field_0x52 = 0;
        __builtin_memset(effect.field_0x44, 0, 13);
        effect.field_0x38 = 1;
        effect.field_0x3e = 1;
        effect.field_0x3f = 1;
        fn_71010c7e6c(static_cast<UnkEffectSink*>(sink), &effect, 1);
        UnkMovement_3f6d90* movement = self->owner->field_0x1f0;
        if (movement->field_0xf9) {
            movement->field_0xf9 = 0;
            reinterpret_cast<void (*)(UnkMovement_3f6d90*)>(movement->vtable[0x260 / 8])(movement);
        }
        UnkKind6_3f6d90 params;
        __builtin_memset(params.field_0x8, 0, 13);
        params.field_0x30 = 0;
        __builtin_memset(params.field_0x20, 0, 16);
        params.vtable = g_unk_7101a25fb0 + 2;
        params.field_0x34 = 6;
        params.field_0x38 = Differs_3f6d90(sink);
        params.field_0x39 = 1;
        params.field_0x18 = 1.0f;
        params.field_0x1c = 1;
        fn_71006f4b0c(self->owner->field_0x298, &params, 1);
        const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        u32 x = AsU32(m.m[1]);
        u32 y = AsU32(m.m[5]);
        u32 z = AsU32(m.m[9]);
        UnkVec3 v = {x, y, z};
        fn_710007b444(self->field_0x146e0, &v);
        self->field_0x146e8 = Differs_3f6d90(sink);
    }
    if (!self->field_0x146dc)
        return;
    UnkTimelineComponent* timeline = self->owner->field_0x2e8;
    if (!timeline)
        return;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, reinterpret_cast<const u64*>(&g_unk_71016493b0), &mask.id, false, -1.0f);
}
