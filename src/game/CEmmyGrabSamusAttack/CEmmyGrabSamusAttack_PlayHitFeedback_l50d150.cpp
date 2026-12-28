// CEmmyGrabSamusAttack's unit: the grab's hit feedback. Plays the unit's two hit sounds through the
// attack's owner, then the hit-voice vibration.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CEmmyGrabSamusAttack.h"
#include "game/UnkHandle.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkHandleTarget;
struct UnkEntityWithSound;
struct UnkRumbleParams;
UnkHandle fn_7100d7c650(UnkEntityWithSound* self, const UnkRumbleParams* params, bool a, bool b, bool c);

using base::global::CStrId;

// The unit's own path ids and string ids, in the order its initialiser (fn_71005113b0) builds them; the
// first two are the hit's sounds.
static CFilePathStrId s_kick_sound asm("g_unk_71726de580")("actors/samus/samus_kickattack_05.wav", true);
static CFilePathStrId s_melee_success_sound asm("g_unk_71726de588")("actors/emmy/melee_success_01.wav", true);
static CFilePathStrId s_blocking_end_effect asm("g_unk_71726de590")(
    "actors/characters/shared/fx/blockingattackend.bcptl", true);
static CStrId s_finger_node asm("g_unk_71726de598")("R01_Finger1_SKN", true);
static CStrId s_head_node asm("g_unk_71726de5a0")("C01_Head_SKN", true);
static CStrId s_attack_id asm("g_unk_71726de5a8")("EmmyGrabSamusAttack", true);
static CStrId s_tunnel_character asm("g_unk_71726de5b0")("Character_Tunnel", true);
static CStrId s_morphball_grab asm("g_unk_71726de5b8")("morphball_grab", true);
static CStrId s_tunnel_near asm("g_unk_71726de5c0")("TunnelNear", true);
static CStrId s_ignore_impact asm("g_unk_71726de5c8")("IgnoreImpactEmmyGrab", true);
static CStrId s_attack_id2 asm("g_unk_71726de5d0")("EmmyGrabSamusAttack", true);
static CFilePathStrId s_tutorial_camera asm("g_unk_71726de5d8")(
    "actors/characters/emmy/cameras/grabprotoemmytuto.bccam", true);

// Statics of this TU that aren't reconstructed: padding that puts the guarded statics below at their original
// offsets in the TU's merged globals (see layout_gap in gen_reflection.py): seven of 8 bytes before them, the larger
// ones after.
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x8];
alignas(8) char unk_statics_4[0x8];
alignas(8) char unk_statics_5[0x8];
alignas(8) char unk_statics_6[0x8];
alignas(8) char unk_statics_7[0x10];
alignas(8) char unk_statics_8[0x70];
alignas(8) char unk_statics_9[0x70];
alignas(8) char unk_statics_10[0x70];
alignas(8) char unk_statics_11[0x70];
alignas(8) char unk_statics_12[0x70];
alignas(8) char unk_statics_13[0x70];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's other statics around the guards and the sound description
void refl_UnkStaticsUse_710050d150(void** out) {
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
    out[14] = &unk_statics_anchor;
}

struct UnkRumbleWords_l50d150 {
    u32 x, y, z;
};

// What a rumble is played from (UnkRumbleParams), with its defaults.
struct UnkRumbleParams_l50d150 {
    CFilePathStrId path;
    u64 field_0x8;
    s32 field_0x10;
    UnkRumbleWords_l50d150 field_0x14;
    u64 field_0x20;
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    u16 field_0x40;

    UnkRumbleParams_l50d150()
        : path(g_empty_file_path_id), field_0x8(0), field_0x10(0x7fffffff),
          field_0x14(reinterpret_cast<const UnkRumbleWords_l50d150&>(g_unk_710164779c)), field_0x20(0),
          field_0x28(1.0f), field_0x2c(1.0f), field_0x30(0.5f), field_0x34(0.0f), field_0x38(0.0f),
          field_0x3c(1.0f), field_0x40(0) {}
};

struct UnkEmmyGrabAttack_l50d150 {
    u8 pad_0x0[0x8];
    UnkEntityWithSound* owner;  // 0x8
};

static inline void PlayHitSound(UnkEmmyGrabAttack_l50d150* attack, UnkSoundDesc& sound) {
    fn_7100d7c374(attack->owner, &sound, &g_empty_str_id, false, true, true);
}

// CLEANUP(steering): padding: the unit's other statics around the guards and the sound description
void fn_710050d150(UnkGrabAttack_A3_b68* self) {
    UnkEmmyGrabAttack_l50d150* attack = reinterpret_cast<UnkEmmyGrabAttack_l50d150*>(self);

    static UnkSoundDesc s_sound;
    s_sound.kind.field_0x0 = 0;
    s_sound.path = s_kick_sound;
    s_sound.field_0x38 = 0.0f;
    s_sound.field_0x6d = true;
    s_sound.field_0x4c = 0.0f;
    PlayHitSound(attack, s_sound);
    s_sound.path = s_melee_success_sound;
    PlayHitSound(attack, s_sound);

    static CFilePathStrId s_hitvoice("actors/emmy/emmy_hitvoice_01.bnvib", true);
    UnkRumbleParams_l50d150 params;
    params.field_0x10 = 3;
    params.path = s_hitvoice;
    params.field_0x28 = 2.0f;
    fn_7100d7c650(attack->owner, reinterpret_cast<const UnkRumbleParams*>(&params), false, true, true);
}
