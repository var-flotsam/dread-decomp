// UnkTU2727 (main menu script unit): starts a sound (group 7, volume 1.4) unless the one already
// started through this object is still playing; the handle is kept at +0x440.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkTU23.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

using UnkPathMember_l191198 = base::UnkStrIdMemberOf<g_file_path_pool>;

struct UnkStreamPath_l191198 {
    base::global::StringPoolEntry* data;

    explicit UnkStreamPath_l191198(const CStrId& id) {
        StringPoolEntry* entry = id.data;
        ++entry->reads;
        fn_710001a270(reinterpret_cast<base::global::FilePathStrIdBase*>(this), entry->string, true);
    }
    ~UnkStreamPath_l191198() { reinterpret_cast<UnkPathMember_l191198*>(this)->~UnkPathMember_l191198(); }
    void operator=(const UnkPathMember_l191198& other) { *reinterpret_cast<UnkPathMember_l191198*>(this) = other; }
};

struct UnkStreamName_l191198 {
    base::global::StringPoolEntry* data;

    explicit UnkStreamName_l191198(const CStrId& id) : data(id.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkStreamName_l191198() {
        using base::UnkStrIdMember;
        reinterpret_cast<UnkStrIdMember*>(this)->~UnkStrIdMember();
    }
};

struct UnkMenuSoundDesc_l191198 {
    s32 group;
    UnkStreamPath_l191198 path;  // 0x8
    UnkStreamName_l191198 name;  // 0x10
    s32 direction;               // 0x18
    u32 field_0x1c;
    u32 field_0x20;
    u32 variant;                 // 0x24
    u32 field_0x28;
    f32 volume;                  // 0x2c
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;

    UnkMenuSoundDesc_l191198()
        : group(0), path(base::global::CStrId::Empty()), name(base::global::CStrId::Empty()),
          direction(1), field_0x1c(0), field_0x20(0xffffffff), variant(0), volume(1.0f), field_0x30(0.0f),
          field_0x34(0.0f), field_0x38(-1.0f) {}
};

struct UnkSoundSystemPlayView_ovb0074;
struct UnkSoundDesc_ovb0074;
struct UnkPlayingRef_l191198 {
    void* sound;
    u64 serial;
};
struct UnkPlayingHandle_ovb0074 {
    UnkPlayingRef_l191198* ref;
    u64 serial;
};
struct UnkSoundMgr;
__attribute__((visibility("hidden"))) extern UnkPathMember_l191198 g_unk_7172a0b9c0;

struct UnkMenuSoundOwner_l191198 {
    u8 pad_0x0[0x440];
    UnkPlayingHandle_ovb0074 handle;  // 0x440
};

void fn_7101191198(UnkMenuSoundOwner_l191198* self, f32 value) {
    UnkPlayingRef_l191198* ref = self->handle.ref;
    if (ref && ref->serial == self->handle.serial && self->handle.serial != ~0ull && ref->sound)
        return;
    UnkMenuSoundDesc_l191198 desc;
    desc.group = 7;
    desc.path = g_unk_7172a0b9c0;
    desc.direction = -1;
    desc.volume = 1.4f;
    desc.field_0x30 = 1.0f;
    desc.field_0x38 = value;
    self->handle = CSoundSystem_PlayOrRestartSound(reinterpret_cast<UnkSoundSystemPlayView_ovb0074*>(g_unk_7101d4d820),
                                 reinterpret_cast<UnkSoundDesc_ovb0074*>(&desc));
}
