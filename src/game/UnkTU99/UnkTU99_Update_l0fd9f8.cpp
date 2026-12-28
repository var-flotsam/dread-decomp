// Unit 99 (CTunableSoundSystemATK): updates the sound a handle names from its description: the values at
// +0x2c and +0x30 (fn_7100105d34, and fn_7100105c00 when the sound's flag at +0x11b is set), the value at
// +0x38 (fn_7100106038) and the string id at +0x10.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "game/UnkPlayingHandle_ovb0074.h"
#include "game/UnkTU101.h"
#include "types.h"

struct UnkSoundDesc_ovb0074;

// The parts of the description this function reads.
struct UnkPlayDesc_fd9f8 {
    u8 pad_0x0[0x10];
    base::UnkStrIdMember field_0x10;
    u8 pad_0x18[0x2c - 0x18];
    f32 field_0x2c;
    f32 field_0x30;
    u8 pad_0x34[4];
    f32 field_0x38;
};

struct UnkPlayingSound_ovb0074 {
    u8 pad_0x0[0xd8];
    u32 variant;  // 0xd8
    u8 pad_0xdc[0x11b - 0xdc];
    bool field_0x11b;
};

// The playing sound's string id.
struct UnkPlayId_fd9f8 {
    u8 pad_0x0[0x88];
    base::UnkStrIdMember field_0x88;
};

struct UnkVoiceState_l106038;
void fn_7100106038(UnkVoiceState_l106038* self, f32 delay);

// The sound a handle's reference holds, whatever its serial, or null.
static inline UnkPlayingSound_ovb0074* Held(const UnkPlayingHandle_ovb0074& handle) {
    return handle.ref ? handle.ref->sound : nullptr;
}

// The sound a handle names while its serial is still the reference's, or null.
static inline UnkPlayingSound_ovb0074* Playing(const UnkPlayingHandle_ovb0074& handle) {
    return handle.ref && (handle.serial != ~0ull) & (handle.ref->serial == handle.serial) ? handle.ref->sound : nullptr;
}

void fn_71000fd9f8(void* member, UnkPlayingHandle_ovb0074 handle, UnkSoundDesc_ovb0074* desc) {
    const UnkPlayDesc_fd9f8* d = reinterpret_cast<const UnkPlayDesc_fd9f8*>(desc);
    fn_7100105d34(reinterpret_cast<UnkInterp_7100105d34*>(Playing(handle)), d->field_0x2c, false, d->field_0x30);
    if (Held(handle)->field_0x11b)
        fn_7100105c00(Playing(handle), d->field_0x30);
    fn_7100106038(reinterpret_cast<UnkVoiceState_l106038*>(Playing(handle)), d->field_0x38);
    reinterpret_cast<UnkPlayId_fd9f8*>(Held(handle))->field_0x88 = d->field_0x10;
}
