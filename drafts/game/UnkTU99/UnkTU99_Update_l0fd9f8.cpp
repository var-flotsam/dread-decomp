// Unit 99 (CTunableSoundSystemATK): updates a playing sound from its description: the volume fade
// (fn_7100105d34 with +0x2c and +0x30, fn_7100105c00 with +0x30 when its flag at +0x11b is set), the
// value at +0x38 (fn_7100106038) and the string id at +0x10. Names and layouts are placeholders.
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

// The parts of the playing sound this function touches.
struct UnkPlayState_fd9f8 {
    u8 pad_0x0[0x88];
    base::UnkStrIdMember field_0x88;
    u8 pad_0x90[0x11b - 0x90];
    bool field_0x11b;
};

void fn_7100106038(UnkPlayingSound_ovb0074* sound, f32 value);

static inline UnkPlayState_fd9f8* State(UnkPlayingSound_ovb0074* sound) {
    return reinterpret_cast<UnkPlayState_fd9f8*>(sound);
}

// The sound `ref` names while its serial is still `serial`, else null.
inline UnkPlayingSound_ovb0074* Playing_fd9f8(UnkPlayingRef_ovb0074* ref, u64 serial) {
    return ref && ref->serial == serial && serial != ~0ull ? ref->sound : nullptr;
}

void fn_71000fd9f8(void* member, UnkPlayingRef_ovb0074* ref, u64 serial, UnkSoundDesc_ovb0074* desc) {
    const UnkPlayDesc_fd9f8* d = reinterpret_cast<const UnkPlayDesc_fd9f8*>(desc);
    fn_7100105d34(reinterpret_cast<UnkInterp_7100105d34*>(Playing_fd9f8(ref, serial)), d->field_0x2c, false,
                  d->field_0x30);
    if (State(Playing_fd9f8(ref, serial))->field_0x11b)
        fn_7100105c00(Playing_fd9f8(ref, serial), d->field_0x30);
    fn_7100106038(Playing_fd9f8(ref, serial), d->field_0x38);
    State(ref->sound)->field_0x88 = d->field_0x10;
}
