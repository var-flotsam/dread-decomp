// Unit 2626: plays a voice stream on the player, unless one for the same file path is known already (then
// that handle is returned).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkPlayingHandle_ovb0074.h"
#include "game/UnkTU2626.h"
#include "game/sound/UnkVoiceDesc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

struct UnkStream_lfcd380;

// As fn_7100fcd380.cpp declares it: a file-path id returned in memory.
struct UnkPathId_lfcd380 {
    base::global::FilePathStrIdBase id;
    explicit UnkPathId_lfcd380(const CRntString& str) { fn_710001a270(&id, str, true); }
    UnkPathId_lfcd380(const UnkPathId_lfcd380& other);
};
UnkPathId_lfcd380 fn_7100fcd380(UnkStream_lfcd380* self, bool localized);

// The returned id, released when done with.
struct UnkPathHolder_lfcdf00 {
    UnkPathId_lfcd380 path;
    ~UnkPathHolder_lfcdf00() { Id().~CFilePathStrId(); }
    CFilePathStrId& Id() { return reinterpret_cast<CFilePathStrId&>(path.id); }
};

// Statics of this unit that are not reconstructed: padding that puts the description at its original
// offset from its guard (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x30];
alignas(8) char unk_statics_1[0x30];
char unk_statics_anchor;
}  // namespace
void refl_UnkStaticsUse_7100fcdf00(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = &unk_statics_anchor;
}

// The voices playing, a handle per file-path key.
struct UnkVoicePlayer_lfcdf00 {
    u8 pad_0x0[0x10];
    base::snd::SoundHandle* handles;  // 0x10
    u64* keys;                        // 0x18
    u32 count;                        // 0x20

    base::snd::SoundHandle* Find(u64 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &handles[i];
        return &handles[count];
    }
    base::snd::SoundHandle* End() { return handles + count; }
    bool Has(u64 key) { return Find(key) != End(); }
    u64 IndexOf(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return i;
        return count;
    }
    base::snd::SoundHandle& Get(u64 key) { return handles[IndexOf(key)]; }
};

// As UnkTU2626_PlaySound_lfce18c.cpp declares them.
struct UnkSoundPlayer_lfce18c;
struct UnkSoundDesc_lfce18c;
UnkPlayingHandle_ovb0074 fn_7100fce18c(UnkSoundPlayer_lfce18c* self, UnkSoundDesc_lfce18c* desc);

// CLEANUP(steering): padding: the unit's statics between the guard and the description
base::snd::SoundHandle fn_7100fcdf00(void* player, f32 volume, const CStrId& name, bool arg3) {
    UnkVoicePlayer_lfcdf00* voices = static_cast<UnkVoicePlayer_lfcdf00*>(player);
    UnkPathHolder_lfcdf00 path{fn_7100fcd380((UnkStream_lfcd380*)&name, arg3)};
    u64 key = path.Id().data->Key();
    if (voices->Has(key))
        return voices->Get(key);
    static UnkVoiceDesc_lfcdf00 s_desc;
    s_desc.kind = 2;
    s_desc.path.Id() = path.Id();
    s_desc.volume = volume;
    s_desc.field_0x18 = 1;
    UnkPlayingHandle_ovb0074 handle = fn_7100fce18c(reinterpret_cast<UnkSoundPlayer_lfce18c*>(voices),
                                                    reinterpret_cast<UnkSoundDesc_lfce18c*>(&s_desc));
    return reinterpret_cast<const base::snd::SoundHandle&>(handle);
}
