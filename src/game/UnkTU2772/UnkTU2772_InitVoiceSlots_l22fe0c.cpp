// nn::atk unit 2772: lays out the low-level voice pool in a caller's buffer (free list, index table, then
// the 64-byte aligned voices), constructs every voice and marks every index unused.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "types.h"

struct UnkAtkAdpcmParam_l22fe0c {
    u16 coefs[16];
};

struct UnkAtkVoiceParam_l22fe0c {
    f32 values[30];
};

struct alignas(0x40) UnkAtkLowVoice_l22fe0c {
    UnkAtkLowVoice_l22fe0c()
        : field_0x28(false), field_0x29(false) {
        adpcm = UnkAtkAdpcmParam_l22fe0c();
        voice = nullptr;
        param = UnkAtkVoiceParam_l22fe0c();
        priority = 0;
        state = 1;
        sample_rate = 32000;
        format = 1;
        position = 0;
        output = nullptr;
        waves = nullptr;
        last_wave = nullptr;
        field_0xd8 = nullptr;
        field_0xe0 = nullptr;
        node_id = 0;
    }

    UnkAtkAdpcmParam_l22fe0c adpcm;  // 0x0
    void* voice;                     // 0x20
    bool field_0x28;
    bool field_0x29;
    UnkAtkVoiceParam_l22fe0c param;  // 0x2c
    s32 priority;                    // 0xa4
    s32 state;                       // 0xa8
    s32 sample_rate;                 // 0xac
    s32 format;                      // 0xb0
    s64 position;                    // 0xb8
    void* output;                    // 0xc0
    void* waves;                     // 0xc8
    void* last_wave;                 // 0xd0
    void* field_0xd8;
    void* field_0xe0;
    u32 node_id;                     // 0xe8
};
static_assert(sizeof(UnkAtkLowVoice_l22fe0c) == 0x100, "voice size");

struct UnkAtkLowVoicePool_l22fe0c {
    UnkAtkLowVoice_l22fe0c* voices;
    UnkAtkLowVoice_l22fe0c** free_list;  // 0x8
    s32 next_free;                       // 0x10
    s32* indices;                        // 0x18
    s32 count;                           // 0x20
};

static inline u8* AlignUp(u8* p, u64 alignment) {
    return reinterpret_cast<u8*>((reinterpret_cast<u64>(p) + alignment - 1) & ~(alignment - 1));
}

void fn_710122fe0c(UnkAtkLowVoicePool_l22fe0c* self, s32 count, void* buffer, u64 buffer_size) {
    self->count = count;
    u8* cur = static_cast<u8*>(buffer);
    self->free_list = reinterpret_cast<UnkAtkLowVoice_l22fe0c**>(cur);
    cur += count * sizeof(UnkAtkLowVoice_l22fe0c*);
    self->indices = reinterpret_cast<s32*>(cur);
    cur += count * sizeof(s32);
    cur = AlignUp(cur, alignof(UnkAtkLowVoice_l22fe0c));
    self->voices = reinterpret_cast<UnkAtkLowVoice_l22fe0c*>(cur);
    for (s32 i = 0; i < self->count; ++i) {
        self->free_list[i] = new (cur) UnkAtkLowVoice_l22fe0c();
        cur += sizeof(UnkAtkLowVoice_l22fe0c);
    }
    for (s32 i = 0; i < self->count; ++i)
        self->indices[i] = -1;
    self->next_free = 0;
}
