// Unit 259: sets a screen effect parameter by its id: five switches, or the start of the timed
// effect with a given description or the default one. Names and layouts are placeholders.
#include "game/UnkTU259Effects.h"
#include "types.h"

#define HIDDEN __attribute__((visibility("hidden")))

extern HIDDEN bool g_unk_7101a1e838;
extern HIDDEN bool g_unk_7101a1e83c;
extern HIDDEN bool g_unk_7101a1e840;
extern HIDDEN bool g_unk_7101a1e844;
extern HIDDEN bool g_unk_7101a1e848;

static inline void StartEffect(const UnkEffectDesc_l1d90f8& desc) {
    UnkEffectTimers& s = g_unk_716e595f88;
    UnkEffectState& e = g_unk_7101a1e84c;
    s.desc = desc;
    s.first_time = s.desc.duration;
    e.params.field_0x38 = s.desc.field_0x10;
    e.params.field_0x28 = s.desc.field_0x8;
    e.params.field_0x2c = s.desc.field_0xc;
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
