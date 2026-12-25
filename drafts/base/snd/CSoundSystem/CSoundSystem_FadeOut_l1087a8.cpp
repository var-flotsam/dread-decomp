// base::snd::CSoundSystem (unit 103): collects the sounds of one group into a static list and fades
// out (0.2, fn_7100105a80) every one of them that is silent; true when any was faded.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/UnkSound.h"
#include "types.h"

// A reference to a sound with the serial it was taken with.
struct UnkSoundRef {
    UnkSound* sound;
    u64 serial;
};

#pragma pack(push, 4)
// One sound found: its reference and the serial it must still have.
struct UnkFoundSound {
    UnkSoundRef* ref;
    u64 serial;

    UnkSound* Get() const {
        if (!ref)
            return nullptr;
        return (ref->serial == serial) & (serial != (u64)-1) ? ref->sound : nullptr;
    }
};

// A fixed list of found sounds with its count in front.
struct UnkFoundSoundList {
    u32 count;
    UnkFoundSound items[64];

    UnkFoundSoundList() : count(0) {}
#if defined(SWITCH)
    ~UnkFoundSoundList() asm("fn_7100108a74");
#else
    ~UnkFoundSoundList();
#endif

    UnkFoundSound* begin() { return items; }
    UnkFoundSound* end() { return &items[count]; }
};
#pragma pack(pop)

struct UnkSoundGroupOwner {
    u8 pad_0x0[8];
    u8 field_0x8;
};

void fn_71000fee1c(void* group, u32 key, UnkFoundSoundList* out);

bool fn_71001087a8(UnkSoundGroupOwner* self, u32 key) {
    static UnkFoundSoundList s_found;
    s_found.count = 0;
    fn_71000fee1c(&self->field_0x8, key, &s_found);
    bool faded = false;
    u32 count = s_found.count;
    for (u32 i = 0; i < count; ++i) {
        UnkFoundSound& found = s_found.items[i];
        if (!(reinterpret_cast<const f32&>(found.ref->sound->field_0x8) <= 0.0f))
            continue;
        fn_7100105a80(found.Get(), 0.2f, 0.0f);
        faded = true;
    }
    return faded;
}
