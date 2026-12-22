// base::snd::CSoundSystem (unit 103): collects the sounds of one group and fades out every one of them
// that has no time left; true when any was faded. Names and layouts are placeholders.
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "types.h"

using base::snd::SoundHandle;

// The sound a handle is on, null once it is gone.
inline UnkSound* SoundHandle::Get() const {
    return ref && (ref->serial == serial) & (serial != -1) ? ref->object : nullptr;
}

struct UnkSoundSystemPlayView_ovb0074;
struct UnkSoundSystemVoices;
struct UnkSoundHandleList;

void fn_71000fee1c(UnkSoundSystemVoices* self, s32 group, UnkSoundHandleList* out);

// The list fn_71000fee1c fills: a count, then room for the handles right after it.
struct UnkFoundSounds_l1087a8 {
    u32 count;
    u8 storage[8 * sizeof(SoundHandle)];

    UnkFoundSounds_l1087a8() : count(0) {}
#if defined(SWITCH)
    ~UnkFoundSounds_l1087a8() asm("fn_7100108a74");
#else
    ~UnkFoundSounds_l1087a8();
#endif

    SoundHandle* begin() { return reinterpret_cast<SoundHandle*>(storage); }
    SoundHandle* end() { return begin() + count; }
};

// CLEANUP(steering): offset-cast: the view's voices, passed at their offset
bool fn_71001087a8(UnkSoundSystemPlayView_ovb0074* self, u32 group) {
    static UnkFoundSounds_l1087a8 s_found;
    s_found.count = 0;
    fn_71000fee1c(reinterpret_cast<UnkSoundSystemVoices*>(reinterpret_cast<u8*>(self) + 8), group,
                  reinterpret_cast<UnkSoundHandleList*>(&s_found));
    if (s_found.count == 0)
        return false;
    bool faded = false;
    for (const SoundHandle& handle : s_found) {
        if (reinterpret_cast<const f32&>(handle.ref->object->field_0x8) <= 0.0f) {
            fn_7100105a80(handle.Get(), 0.2f, 0.0f);
            faded = true;
        }
    }
    return faded;
}
