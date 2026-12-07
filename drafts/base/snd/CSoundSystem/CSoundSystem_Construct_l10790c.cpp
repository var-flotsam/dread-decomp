// base::snd::CSoundSystem's unit: constructor. Sets the vtable, constructs the member at +0x8 and fills the
// trailing settings block (volumes of 1.0, zeroed counters, defaults). Names and layouts are placeholders.
#include "types.h"

struct UnkSoundSystemATK;
void fn_71000f68bc(UnkSoundSystemATK* object);

extern char g_unk_7101a1bd38[];

struct UnkSoundSystem_l10790c {
    void* vtable;
    char member[0x400890 - 0x8];  // 0x8
    f32 volumes[8];               // 0x400890
    u64 zeroed_0x4008b0[4];       // 0x4008b0
    u64 zeroed_0x4008d0[4];       // 0x4008d0
    u32 field_0x4008f0;
    u32 field_0x4008f4;
    u32 field_0x4008f8;
    u32 field_0x4008fc;
    u32 field_0x400900;
    u32 field_0x400904;
    u32 field_0x400908;
    u32 field_0x40090c;
    u8 flags[8];                  // 0x400910
    u64 field_0x400918;
};

void fn_710010790c(UnkSoundSystem_l10790c* s) {
    s->vtable = g_unk_7101a1bd38 + 0x10;
    fn_71000f68bc(reinterpret_cast<UnkSoundSystemATK*>(s->member));
    for (int i = 4; i < 8; i++)
        s->volumes[i] = 1.0f;
    for (int i = 0; i < 3; i++)
        s->volumes[i] = 1.0f;
    s->volumes[3] = 0.6f;
    for (int i = 0; i < 4; i++)
        s->zeroed_0x4008d0[i] = 0;
    s->field_0x4008f0 = 4;
    s->field_0x4008f4 = 6;
    s->field_0x4008f8 = 4;
    s->field_0x400904 = 8;
    s->field_0x400908 = 4;
    s->field_0x40090c = 2;
    s->field_0x4008fc = 0;
    s->field_0x400900 = 0;
    for (int i = 0; i < 8; i++)
        s->flags[i] = 1;
    s->field_0x400918 = 0;
    for (int i = 0; i < 4; i++)
        s->zeroed_0x4008b0[i] = 0;
}
