// Unit 2626: plays a voice stream on the player, unless one for the same file path is known already (then
// that handle is returned). Names and layouts are placeholders.
#include "base/UnkAtExit.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkTU2626.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::FilePathStrIdBase;

struct UnkStream_lfcd380;
CFilePathStrId fn_7100fcd380(UnkStream_lfcd380* self, bool localized);

// A file-path id built from a string.
struct UnkPathId_lfcdf00 : FilePathStrIdBase {
    explicit UnkPathId_lfcdf00(const CRntString& str) { fn_710001a270(this, str, true); }
    CFilePathStrId& Id() { return static_cast<CFilePathStrId&>(static_cast<FilePathStrIdBase&>(*this)); }
};

// The text of a string id, counting the read.
static inline const CRntString& Text(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// The description of a voice to play.
struct UnkVoiceDesc_lfcdf00 {
    u32 kind;
    UnkPathId_lfcdf00 path;  // 0x8
    CStrId name;             // 0x10
    u32 field_0x18;
    u32 field_0x1c;
    s32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;  // left unset by the constructor
    f32 volume;      // 0x2c
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;

    UnkVoiceDesc_lfcdf00()
        : kind(0), path(Text(CStrId::Empty())), name(CStrId::Empty()), field_0x18(1), field_0x1c(0), field_0x20(-1),
          field_0x24(0), volume(1.0f), field_0x30(0.0f), field_0x34(0.0f), field_0x38(-1.0f) {}
    ~UnkVoiceDesc_lfcdf00() asm("fn_7100d8ef0c");
};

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
    u64 IndexOf(u64 key) {
        u64 i = 0;
        for (; i < count; ++i)
            if (keys[i] == key)
                break;
        return i;
    }
    base::snd::SoundHandle& Get(u64 key) { return handles[IndexOf(key)]; }
};

base::snd::SoundHandle fn_7100fce18c(UnkVoicePlayer_lfcdf00* player, UnkVoiceDesc_lfcdf00* desc);

base::snd::SoundHandle fn_7100fcdf00(void* player, f32 volume, const CStrId& name, bool arg3) {
    UnkVoicePlayer_lfcdf00* voices = static_cast<UnkVoicePlayer_lfcdf00*>(player);
    CFilePathStrId path = fn_7100fcd380((UnkStream_lfcd380*)&name, arg3);
    u64 key = path.data->Key();
    if (voices->Find(key) == voices->End()) {
        static UnkVoiceDesc_lfcdf00 s_desc;
        s_desc.kind = 2;
        s_desc.path.Id() = path;
        s_desc.volume = volume;
        s_desc.field_0x18 = 1;
        return fn_7100fce18c(voices, &s_desc);
    }
    return voices->Get(key);
}
