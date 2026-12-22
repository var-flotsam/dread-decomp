// Unit 259: sets a screen effect parameter by its id: five switches, or the start of the timed
// effect with a given description or the default one. Names and layouts are placeholders.
#include "types.h"

#define HIDDEN __attribute__((visibility("hidden")))

// How the timed effect runs (0x1c bytes).
struct UnkEffectDesc_l1d90f8 {
    f32 duration = 0.3f;
    f32 field_0x4 = 0.1f;
    f32 field_0x8 = 6.9f;
    f32 field_0xc = 0.875f;
    f32 field_0x10 = 0.14f;
    f32 field_0x14 = 0.015f;
    f32 field_0x18 = 0.0f;
};

// The two effects' state.
struct UnkEffectTimers_l1d90f8 {
    bool first_active;
    bool second_active;
    u8 pad_0x2[0x6];
    f32 first_time;   // 0x8
    f32 second_time;  // 0xc
    u8 pad_0x10[0x40];
    UnkEffectDesc_l1d90f8 desc;  // 0x50
};
static_assert(__builtin_offsetof(UnkEffectTimers_l1d90f8, desc) == 0x50, "UnkEffectTimers_l1d90f8 layout");

// The effect parameters the renderer reads, after a scale the second effect reads.
struct UnkEffectState_l1d90f8 {
    f32 scale;
    u8 pad_0x4[0x28];
    f32 field_0x2c;
    f32 field_0x30;
    u8 pad_0x34[0x8];
    f32 field_0x3c;
    u8 pad_0x40[0x20];
};

extern HIDDEN UnkEffectTimers_l1d90f8 g_unk_716e595f88;
extern HIDDEN UnkEffectState_l1d90f8 g_unk_7101a1e84c;
extern HIDDEN bool g_unk_7101a1e838;
extern HIDDEN bool g_unk_7101a1e83c;
extern HIDDEN bool g_unk_7101a1e840;
extern HIDDEN bool g_unk_7101a1e844;
extern HIDDEN bool g_unk_7101a1e848;

static inline void StartEffect(const UnkEffectDesc_l1d90f8& desc) {
    UnkEffectTimers_l1d90f8& s = g_unk_716e595f88;
    UnkEffectState_l1d90f8& e = g_unk_7101a1e84c;
    s.desc = desc;
    s.first_time = s.desc.duration;
    e.field_0x3c = s.desc.field_0x10;
    e.field_0x2c = s.desc.field_0x8;
    e.field_0x30 = s.desc.field_0xc;
}

static inline bool IsOn(const void* value) { return *static_cast<const f32*>(value) > 0.5f; }

void fn_71001d90f8(void* self, s64 id, const void* value) {
    switch (id) {
    case static_cast<s64>(0xede73d1953baf654): {
        const UnkEffectDesc_l1d90f8 desc;
        g_unk_7101a1e84c.scale = *static_cast<const f32*>(value);
        g_unk_716e595f88.second_time = 0.15f;
        StartEffect(desc);
        break;
    }
    case static_cast<s64>(0x9425d28bc42d531c):
        g_unk_7101a1e83c = IsOn(value);
        break;
    case static_cast<s64>(0x951be7e886df8ccb):
        g_unk_7101a1e840 = IsOn(value);
        break;
    case static_cast<s64>(0x9c4f904016c7fa77):
        g_unk_7101a1e844 = IsOn(value);
        break;
    case 0x098464e77967a19e:
        g_unk_7101a1e848 = IsOn(value);
        break;
    case 0x1bfe5fabd24ae2a0:
        g_unk_7101a1e838 = IsOn(value);
        break;
    case static_cast<s64>(0xe936254db735c615):
        if (value)
            StartEffect(*static_cast<const UnkEffectDesc_l1d90f8*>(value));
        break;
    }
}
