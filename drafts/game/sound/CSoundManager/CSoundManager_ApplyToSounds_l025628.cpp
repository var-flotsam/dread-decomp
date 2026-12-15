// sound::CSoundManager unit (tools/tu_map.py, unit 2646): for the entry stored under an object's key, passes
// each live sound handle's sound to fn_7100105a80 with the two given floats.
// Names and layouts are placeholders.
#include "base/snd/UnkSound.h"
#include "types.h"

struct UnkSoundRecord_l025628 {
    UnkSound* sound;  // 0x0
    u64 serial;       // 0x8
};

struct UnkSoundRef_l025628 {
    UnkSoundRecord_l025628* record;  // 0x0
    u64 serial;                      // 0x8
};

struct UnkSoundSlot_l025628 {
    UnkSoundRef_l025628* refs;  // 0x0
    u32 count;                  // 0x8
    u8 pad_0xc[0x1c];
};

struct UnkSoundKeyed_l025628 {
    u8 pad_0x0[0x58];
    u64 key;  // 0x58
};

struct UnkSoundHolder_l025628 {
    u8 pad_0x0[0x68];
    UnkSoundSlot_l025628* values;  // 0x68
    u64* keys;                     // 0x70
    u32 count;                     // 0x78

    UnkSoundSlot_l025628* End() { return &values[count]; }
    UnkSoundSlot_l025628* Find(UnkSoundKeyed_l025628* owner) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == owner->key)
                return &values[i];
        return End();
    }
    bool Has(UnkSoundKeyed_l025628* owner) { return Find(owner) != End(); }
    UnkSoundSlot_l025628& At(UnkSoundKeyed_l025628* owner) {
        u64 i = 0;
        while (i < count && keys[i] != owner->key)
            ++i;
        return values[i];
    }
};

void fn_7101025628(UnkSoundHolder_l025628* self, UnkSoundKeyed_l025628* owner, f32 value, f32 limit) {
    if (!owner)
        return;
    if (!self->Has(owner))
        return;
    UnkSoundSlot_l025628& slot = self->At(owner);
    if (slot.count == 0)
        return;
    UnkSoundRef_l025628* end = slot.refs + slot.count;
    for (UnkSoundRef_l025628* r = slot.refs; r != end; ++r) {
        UnkSoundRecord_l025628* rec = r->record;
        if (rec && r->serial != (u64)-1 && rec->serial == r->serial && rec->sound)
            fn_7100105a80(rec->sound, value, limit);
    }
}
