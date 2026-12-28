// UnkTU811 (CEmmyAIComponent's unit): reacts to two messages named by the game's id table. The first
// enters state 1, sends an action to the entity's animation, plays a sound and starts an effect; the
// second clears a flag and starts another effect.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/UnkAtExit.h"
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/CFXComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

using UnkPathMember_l551588 = base::UnkStrIdMemberOf<g_file_path_pool>;
static UnkPathMember_l551588 s_path_l551588 asm("g_unk_71726e2048");

// The near and far distances of a sound, set as one.
struct UnkSoundRange_l551588 {
    f32 near;
    f32 far;
};

// The range this sound plays with.
static const UnkSoundRange_l551588 kRange_l551588 = {100.0f, 5000.0f};

// game/sound/UnkSoundDesc.h's layout, with its distances (+0x3c) as one range.
struct UnkRangedSoundDesc_l551588 {
    UnkSoundKind kind;
    UnkSoundKind field_0x8;
    u32 field_0x10;
    u32 field_0x14;  // left unset by the constructor
    CStrId name;          // 0x18
    CFilePathStrId path;  // 0x20
    f32 position[3];      // 0x28
    f32 field_0x34;
    f32 field_0x38;
    UnkSoundRange_l551588 range;  // 0x3c
    f32 field_0x44;
    f32 field_0x48;
    f32 field_0x4c;
    f32 field_0x50;
    f32 field_0x54;
    f32 field_0x58;
    f32 field_0x5c;
    f32 field_0x60;
    f32 field_0x64;
    f32 field_0x68;
    bool field_0x6c;
    bool field_0x6d;
    bool field_0x6e;

    UnkRangedSoundDesc_l551588()
        : kind{0, 0}, field_0x8{0, 0}, field_0x10(0), name(CStrId::Empty()), path(g_empty_file_path_id),
          position{0.0f, 0.0f, 0.0f}, field_0x34(-1.0f), field_0x38(1.0f), range{500.0f, 2000.0f},
          field_0x44(1.0f), field_0x48(0.0f), field_0x4c(0.0f), field_0x50(0.0f), field_0x54(-1.0f),
          field_0x58(-1.0f), field_0x5c(-1.0f), field_0x60(0.5f), field_0x64(5.0f), field_0x68(10.0f),
          field_0x6c(false), field_0x6d(false), field_0x6e(false) {}
    ~UnkRangedSoundDesc_l551588() asm("fn_710034e0b8");
};
static_assert(sizeof(UnkRangedSoundDesc_l551588) == 0x70, "layout");

namespace {
alignas(8) char unk_statics_0[8];
alignas(8) char unk_statics_1[8];
alignas(8) char unk_statics_2[8];
alignas(8) char unk_statics_3[8];
alignas(8) char unk_statics_4[8];
alignas(8) char unk_statics_5[8];
alignas(8) char unk_statics_6[8];
alignas(8) char unk_statics_7[8];
alignas(8) char unk_statics_8[8];
alignas(8) char unk_statics_9[8];
alignas(8) char unk_statics_10[8];
alignas(8) char unk_statics_11[8];
alignas(8) char unk_statics_12[8];
alignas(8) char unk_statics_13[8];
alignas(8) char unk_statics_14[8];
alignas(8) char unk_statics_15[8];
alignas(8) char unk_statics_16[8];
alignas(8) char unk_statics_17[8];
alignas(8) char unk_statics_18[8];
alignas(8) char unk_statics_19[8];
alignas(8) char unk_statics_20[8];
alignas(8) char unk_statics_21[8];
alignas(8) char unk_statics_22[8];
alignas(8) char unk_statics_23[8];
alignas(8) char unk_statics_24[8];
alignas(8) char unk_statics_25[8];
alignas(8) char unk_statics_26[8];
alignas(8) char unk_statics_27[8];
alignas(8) char unk_statics_28[8];
alignas(8) char unk_statics_29[8];
alignas(8) char unk_statics_30[8];
alignas(8) char unk_statics_31[8];
alignas(8) char unk_statics_32[8];
alignas(8) char unk_statics_33[8];
alignas(8) char unk_statics_34[8];
alignas(8) char unk_statics_35[8];
alignas(8) char unk_statics_36[8];
alignas(8) char unk_statics_37[8];
alignas(8) char unk_statics_38[8];
alignas(8) char unk_statics_39[8];
alignas(8) char unk_statics_40[0x38];
alignas(8) char unk_statics_41[0x70];
alignas(8) char unk_statics_42[0x70];
alignas(8) char unk_statics_43[0x70];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: stands in for the unit's unwritten statics between the sound statics
void refl_UnkStaticsUse_7100551588(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = unk_statics_7;
    out[8] = unk_statics_8;
    out[9] = unk_statics_9;
    out[10] = unk_statics_10;
    out[11] = unk_statics_11;
    out[12] = unk_statics_12;
    out[13] = unk_statics_13;
    out[14] = unk_statics_14;
    out[15] = unk_statics_15;
    out[16] = unk_statics_16;
    out[17] = unk_statics_17;
    out[18] = unk_statics_18;
    out[19] = unk_statics_19;
    out[20] = unk_statics_20;
    out[21] = unk_statics_21;
    out[22] = unk_statics_22;
    out[23] = unk_statics_23;
    out[24] = unk_statics_24;
    out[25] = unk_statics_25;
    out[26] = unk_statics_26;
    out[27] = unk_statics_27;
    out[28] = unk_statics_28;
    out[29] = unk_statics_29;
    out[30] = unk_statics_30;
    out[31] = unk_statics_31;
    out[32] = unk_statics_32;
    out[33] = unk_statics_33;
    out[34] = unk_statics_34;
    out[35] = unk_statics_35;
    out[36] = unk_statics_36;
    out[37] = unk_statics_37;
    out[38] = unk_statics_38;
    out[39] = unk_statics_39;
    out[40] = unk_statics_40;
    out[41] = unk_statics_41;
    out[42] = unk_statics_42;
    out[43] = unk_statics_43;
    out[44] = &unk_statics_anchor;
}

struct UnkEntity_l551588 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
    u8 pad_0x228[0x280 - 0x228];
    UnkWorld* world;  // 0x280
};

struct UnkEmmyAI_l551588;
struct UnkEmmyAIVtable_l551588 {
    u8 pad_0x0[0x850];
    void (*vf_0x850)(UnkEmmyAI_l551588* self);
};

struct UnkEmmyAI_l551588 {
    UnkEmmyAIVtable_l551588* vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkEntity_l551588* entity;  // 0x30
    u8 pad_0x38[0x29ef0 - 0x38];
    s32 state;  // 0x29ef0
    u8 pad_0x29ef4[0x1];
    bool field_0x29ef5;
    u8 pad_0x29ef6[0x2a6f0 - 0x29ef6];
    bool field_0x2a6f0;
};
static_assert(__builtin_offsetof(UnkEmmyAI_l551588, field_0x2a6f0) == 0x2a6f0, "layout");

// CLEANUP(steering): padding: stands in for the unit's unwritten statics between the sound statics
bool fn_7100551588(UnkEmmyAI_l551588* self, const CStrId* message) {
    if (*message == GameManagerIdTable().field_0x18c0) {
        if (self->state != 1) {
            self->state = 1;
            self->vtable->vf_0x850(self);
        }
        if (void* animation = self->entity->animation)
            UnkSpitSend(animation, 0x76df0a29ce276deaull, 0x7c5476647f60cdaaull);
        static UnkRangedSoundDesc_l551588 s_sound;
        s_sound.kind.field_0x0 = 6;
        s_sound.path = reinterpret_cast<const CFilePathStrId&>(s_path_l551588);
        s_sound.field_0x38 = 2.0f;
        s_sound.field_0x6d = true;
        s_sound.kind.field_0x4 = 0;
        s_sound.range = kRange_l551588;
        s_sound.field_0x44 = 1.0f;
        fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(self->entity), &s_sound, &CStrId::Empty(), false, true,
                      true);
        fn_710114fe8c(self->entity->world, 0xe83eac0c8c30776cull, 0, 0);
    }
    if (*message == GameManagerIdTable().field_0x970) {
        self->field_0x29ef5 = false;
        fn_710114fe8c(self->entity->world, 0xaf057066b81fccd4ull, 0, 0);
    }
    self->field_0x2a6f0 = false;
    return false;
}
