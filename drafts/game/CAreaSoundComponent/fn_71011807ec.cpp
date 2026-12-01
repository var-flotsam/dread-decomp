// CAreaSoundComponent's unit: after the base step, starts the two area sounds whose paths are set. A path under
// "streams/" is played as a stream description, any other as a plain sound description; the second sound's
// stream is also faded in. Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/UnkStringPoolBody.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkPlayingHandle_ovb0074.h"
#include "game/UnkSoundRef.h"
#include "game/UnkTU101.h"
#include "game/UnkTU23.h"
#include "game/sound/UnkSoundDesc.h"
#include "game/sound/UnkSoundHandle.h"
#include "types.h"

using base::global::CStrId;
using base::global::UnkStringEntry;

using UnkPathMember_l1807ec = base::UnkStrIdMemberOf<g_file_path_pool>;

struct UnkStreamPath_l1807ec {
    base::global::StringPoolEntry* data;

    explicit UnkStreamPath_l1807ec(const CStrId& id) {
        UnkStringEntry* entry = reinterpret_cast<UnkStringEntry*>(id.data);
        ++entry->tail.field_0x44;
        fn_710001a270(reinterpret_cast<base::global::FilePathStrIdBase*>(this), entry->buffer, true);
    }
    ~UnkStreamPath_l1807ec() { reinterpret_cast<UnkPathMember_l1807ec*>(this)->~UnkPathMember_l1807ec(); }
    void operator=(const base::global::CFilePathStrId& other) { *reinterpret_cast<UnkPathMember_l1807ec*>(this) = *reinterpret_cast<const UnkPathMember_l1807ec*>(&other); }
};

struct UnkStreamName_l1807ec {
    base::global::StringPoolEntry* data;

    explicit UnkStreamName_l1807ec(const CStrId& id) : data(id.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkStreamName_l1807ec() {
        using base::UnkStrIdMember;
        reinterpret_cast<UnkStrIdMember*>(this)->~UnkStrIdMember();
    }
};

struct UnkStreamDesc_l1807ec {
    s32 group;
    UnkStreamPath_l1807ec path;  // 0x8
    UnkStreamName_l1807ec name;  // 0x10
    s32 direction;               // 0x18
    u32 field_0x1c;
    u32 field_0x20;
    u32 variant;                 // 0x24
    u32 field_0x28;
    f32 volume;                  // 0x2c
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;

    UnkStreamDesc_l1807ec()
        : group(0), path(base::global::CStrId::Empty()), name(base::global::CStrId::Empty()),
          direction(1), field_0x1c(0), field_0x20(0xffffffff), variant(0), volume(1.0f), field_0x30(0.0f),
          field_0x34(0.0f), field_0x38(-1.0f) {}
    ~UnkStreamDesc_l1807ec();  // fn_7100d8ef0c
};

struct UnkSoundSystemPlayView_ovb0074;
struct UnkSoundDesc_ovb0074;
struct UnkSoundRequest_b50;
struct UnkVoiceState_ovb0176;
void fn_7100105e40(UnkVoiceState_ovb0176* self, f32 a, f32 b);

struct UnkAreaSoundOwner_l1807ec {
    u8 pad_0x0[0x1b5];
    u8 field_0x1b5;
};

struct UnkAreaSound_l1807ec {
    u8 pad_0x0[0x30];
    UnkAreaSoundOwner_l1807ec* owner;  // 0x30
    u8 pad_0x38[0x9b8 - 0x38];
    s32 mode;                          // 0x9b8
    u8 pad_0x9bc[0xad0 - 0x9bc];
    u8 field_0xad0[8];
    UnkSoundHandle handle_a;           // 0xad8
    UnkSoundHandle handle_b;           // 0xae8
    u8 pad_0xaf8[0xb08 - 0xaf8];
    base::global::CFilePathStrId path_a;     // 0xb08
    base::global::CFilePathStrId path_b;     // 0xb10
    u8 pad_0xb18[0xb2c - 0xb18];
    s32 field_0xb2c;
    u8 pad_0xb30[4];
    f32 field_0xb34;
    f32 field_0xb38;
    f32 field_0xb3c;
    f32 field_0xb40;
    f32 field_0xb44;
    f32 field_0xb48;
    f32 field_0xb4c;
    f32 field_0xb50;
    f32 field_0xb54;
};
static_assert(__builtin_offsetof(UnkAreaSound_l1807ec, handle_a) == 0xad8, "layout");
static_assert(__builtin_offsetof(UnkAreaSound_l1807ec, handle_b) == 0xae8, "layout");
static_assert(__builtin_offsetof(UnkAreaSound_l1807ec, path_a) == 0xb08, "layout");
static_assert(__builtin_offsetof(UnkAreaSound_l1807ec, field_0xb54) == 0xb54, "layout");

void fn_71007181ec(UnkAreaSound_l1807ec* self);

// The sound a handle names while it is still the one the handle was made for.
inline UnkSound* SoundOf_l1807ec(const UnkSoundHandle& handle) {
    if (handle.ref && handle.ref->serial == handle.serial && handle.serial != -1)
        return handle.ref->object;
    return nullptr;
}

static inline UnkSoundHandle PlayStream_l1807ec(UnkStreamDesc_l1807ec* desc) {
    UnkPlayingHandle_ovb0074 h = CSoundSystem_PlayOrRestartSound(
        reinterpret_cast<UnkSoundSystemPlayView_ovb0074*>(g_unk_7101d4d820), reinterpret_cast<UnkSoundDesc_ovb0074*>(desc));
    UnkSoundHandle out;
    out.ref = reinterpret_cast<UnkSoundRef*>(h.ref);
    out.serial = h.serial;
    return out;
}

static inline bool IsStream_l1807ec(const base::global::CFilePathStrId& path) {
    ++reinterpret_cast<UnkStringEntry*>(path.data)->tail.field_0x44;
    return CRntString_Contains(&reinterpret_cast<UnkStringEntry*>(path.data)->buffer, "streams/");
}

void fn_71011807ec(UnkAreaSound_l1807ec* self) {
    fn_71007181ec(self);
    if (self->owner->field_0x1b5 || self->mode != 1)
        return;

    if (self->path_a.data != &g_file_path_pool->empty) {
        if (IsStream_l1807ec(self->path_a)) {
            static UnkStreamDesc_l1807ec s_desc;
            s_desc.group = 5;
            s_desc.path = self->path_a;
            s_desc.volume = self->field_0xb34;
            s_desc.field_0x30 = self->field_0xb3c;
            s_desc.field_0x34 = self->field_0xb40;
            self->handle_a = PlayStream_l1807ec(&s_desc);
        } else {
            static UnkSoundDesc s_desc;
            s_desc.kind.field_0x0 = 5;
            s_desc.path = self->path_a;
            if (self->field_0xb2c == 1) {
                s_desc.field_0x6d = true;
                s_desc.field_0x3c = 500.0f;
                s_desc.field_0x40 = 2000.0f;
            }
            s_desc.field_0x38 = self->field_0xb34;
            s_desc.field_0x44 = self->field_0xb38;
            s_desc.field_0x4c = self->field_0xb3c;
            s_desc.field_0x50 = self->field_0xb40;
            s_desc.field_0x6c = false;
            self->handle_a = fn_71001080b0(g_unk_7101d4d820, reinterpret_cast<const UnkSoundRequest_b50*>(&s_desc));
        }
        if (UnkSound* sound = SoundOf_l1807ec(self->handle_a))
            fn_7100106024(sound, &self->field_0xad0);
    }

    if (self->path_b.data == &g_file_path_pool->empty)
        return;
    if (SoundOf_l1807ec(self->handle_b) != SoundOf_l1807ec(g_unk_7108b6c460))
        return;

    if (IsStream_l1807ec(self->path_b)) {
        static UnkStreamDesc_l1807ec s_desc;
        s_desc.group = 5;
        s_desc.path = self->path_b;
        s_desc.volume = self->field_0xb44;
        s_desc.field_0x30 = self->field_0xb50;
        s_desc.field_0x34 = self->field_0xb54;
        s_desc.direction = -1;
        self->handle_b = PlayStream_l1807ec(&s_desc);
        if (UnkSound* sound = SoundOf_l1807ec(self->handle_b)) {
            fn_7100106024(sound, &self->field_0xad0);
            fn_7100105da8(reinterpret_cast<UnkInterp_7100105d34*>(SoundOf_l1807ec(self->handle_b)), self->field_0xb48, 0.2f);
            fn_7100105e40(reinterpret_cast<UnkVoiceState_ovb0176*>(SoundOf_l1807ec(self->handle_b)), self->field_0xb4c, 0.2f);
        }
    } else {
        static UnkSoundDesc s_desc;
        s_desc.kind.field_0x0 = 5;
        s_desc.path = self->path_b;
        s_desc.field_0x38 = self->field_0xb44;
        s_desc.field_0x44 = self->field_0xb48;
        s_desc.field_0x48 = self->field_0xb4c;
        s_desc.field_0x4c = self->field_0xb50;
        s_desc.field_0x50 = self->field_0xb54;
        s_desc.field_0x6c = true;
        self->handle_b = fn_71001080b0(g_unk_7101d4d820, reinterpret_cast<const UnkSoundRequest_b50*>(&s_desc));
        if (UnkSound* sound = SoundOf_l1807ec(self->handle_b))
            fn_7100106024(sound, &self->field_0xad0);
    }
}
