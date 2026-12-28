// CAreaSoundComponent's unit (tools/tu_map.py unit 2721): the two functions that start the component's sounds
// after the base step. They share one file because the two function-local static descriptors of each are
// placed in .bss in the order the functions follow each other in the original's unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/math/CVector.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/CAreaSoundComponent.h"
#include "game/UnkPlayingHandle_ovb0074.h"
#include "game/UnkTU101.h"
#include "game/UnkTU23.h"
#include "game/sound/UnkSoundDesc.h"
#include "../../game_s7/PropertyBagS7.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;

using UnkPathMember_l1807ec = base::UnkStrIdMemberOf<g_file_path_pool>;

// What the sound system plays as a stream (the shape of UnkSoundDesc_ovb0074): its path and its name.
struct UnkStreamPath_l1807ec {
    base::global::StringPoolEntry* data;

    explicit UnkStreamPath_l1807ec(const CStrId& id) {
        StringPoolEntry* entry = id.data;
        ++entry->reads;
        fn_710001a270(reinterpret_cast<base::global::FilePathStrIdBase*>(this), entry->string, true);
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
    base::snd::SoundHandle handle_a;           // 0xad8
    base::snd::SoundHandle handle_b;           // 0xae8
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
inline UnkSound* SoundOf_l1807ec(const base::snd::SoundHandle& handle) {
    if (handle.ref && handle.ref->serial == handle.serial && handle.serial != -1)
        return handle.ref->object;
    return nullptr;
}

static inline base::snd::SoundHandle PlayStream_l1807ec(UnkStreamDesc_l1807ec* desc) {
    UnkPlayingHandle_ovb0074 h = CSoundSystem_PlayOrRestartSound(
        reinterpret_cast<UnkSoundSystemPlayView_ovb0074*>(g_unk_7101d4d820), reinterpret_cast<UnkSoundDesc_ovb0074*>(desc));
    base::snd::SoundHandle out;
    out.ref = reinterpret_cast<base::snd::SoundSlot*>(h.ref);
    out.serial = h.serial;
    return out;
}

static inline bool IsStream_l1807ec(const base::global::CFilePathStrId& path) {
    ++reinterpret_cast<StringPoolEntry*>(path.data)->reads;
    return CRntString_Contains(&reinterpret_cast<StringPoolEntry*>(path.data)->string, "streams/");
}

// After the base step, starts the two area sounds whose paths are set. A path under "streams/" is played as a
// stream description, any other as a plain sound description; the second sound's stream is also faded in.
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

// The file path of a string id's text.
struct UnkAreaStreamPath_l181094 {
    base::global::StringPoolEntry* data;

    explicit UnkAreaStreamPath_l181094(const CStrId& id) {
        StringPoolEntry* entry = id.data;
        ++entry->reads;
        fn_710001a270(reinterpret_cast<base::global::FilePathStrIdBase*>(this), entry->string, true);
    }
    void operator=(const CFilePathStrId& other) { *reinterpret_cast<CFilePathStrId*>(this) = other; }
};

// A string id copied from another (retained).
struct UnkAreaStreamName_l181094 {
    base::global::StringPoolEntry* data;

    explicit UnkAreaStreamName_l181094(const CStrId& id) : data(id.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
};

// What the sound system plays as a stream (the shape of UnkSoundDesc_ovb0074).
struct UnkAreaStreamDesc_l181094 {
    s32 group;
    UnkAreaStreamPath_l181094 path;  // 0x8
    UnkAreaStreamName_l181094 name;  // 0x10
    s32 direction;                   // 0x18
    u32 field_0x1c;
    u32 field_0x20;
    u32 variant;  // 0x24
    u32 field_0x28;
    f32 volume;  // 0x2c
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;

    UnkAreaStreamDesc_l181094()
        : group(0), path(g_empty_str_id), name(g_empty_str_id), direction(1), field_0x1c(0),
          field_0x20(0xffffffff), variant(0), volume(1.0f), field_0x30(0.0f), field_0x34(0.0f),
          field_0x38(-1.0f) {}
    ~UnkAreaStreamDesc_l181094();  // fn_7100d8ef0c
};

struct UnkAreaSoundOwner_l181094 {
    u8 pad_0x0[0x1b5];
    u8 disabled;  // 0x1b5
};

struct UnkAreaSound_l181094 {
    u8 pad_0x0[0x30];
    UnkAreaSoundOwner_l181094* owner;  // 0x30
    u8 pad_0x38[0x9b8 - 0x38];
    u32 field_0x9b8;
    u8 pad_0x9bc[0xad0 - 0x9bc];
    void* listener;              // 0xad0
    base::snd::SoundHandle handles[3];   // 0xad8
    CFilePathStrId paths[3];     // 0xb08
    u32 field_0xb20;
    u32 field_0xb24;
    u32 field_0xb28;
    u32 field_0xb2c;
    u32 mode;  // 0xb30: 1 when the sound plays where the component is
    u8 pad_0xb34[0xb54 - 0xb34];
    f32 fade;  // 0xb54
    f32 volume;  // 0xb58
    f32 field_0xb5c;
    f32 field_0xb60;
    f32 field_0xb64;
};

// The text of a file path; its use count goes up first (as a shared name's, game_s7/PropertyBagS7.h).
static inline const CRntString* PathText(const CFilePathStrId& path) {
    ++reinterpret_cast<UnkBagName*>(path.data)->use_count;
    return &reinterpret_cast<StringPoolEntry*>(path.data)->string;
}

// As src/game/CAreaMusicComponent/CAreaMusicComponent_b52.cpp declares it.

// After the base step, unless the owner is disabled (+0x1b5) or the component is busy (+0x9b8), plays the
// component's sound path: a path under "streams/" as a stream (group 5, fn_7100108620), anything else as a
// sound (kind 5, fn_71001080b0), placed at `position` when the component is positional; then fades out and
// forgets the previous sound.
void fn_7101181094(UnkAreaSound_l181094* self, void* arg, const base::math::CVector3D* position) {
    fn_7100718388(self, arg);
    if (self->owner->disabled || self->field_0x9b8)
        return;

    if (self->paths[2].data != &g_file_path_pool->empty) {
        if (CRntString_Contains(PathText(self->paths[2]), "streams/")) {
            static UnkAreaStreamDesc_l181094 s_stream;
            s_stream.group = 5;
            s_stream.path = self->paths[2];
            s_stream.volume = self->volume;
            s_stream.field_0x30 = self->field_0xb60;
            s_stream.field_0x34 = self->field_0xb64;
            UnkPlayingHandle_ovb0074 playing =
                CSoundSystem_PlayOrRestartSound(reinterpret_cast<UnkSoundSystemPlayView_ovb0074*>(g_unk_7101d4d820),
                              reinterpret_cast<UnkSoundDesc_ovb0074*>(&s_stream));
            self->handles[2].ref = reinterpret_cast<base::snd::SoundSlot*>(playing.ref);
            self->handles[2].serial = playing.serial;
        } else {
            static UnkSoundDesc s_sound;
            s_sound.kind.field_0x0 = 5;
            s_sound.path = self->paths[2];
            if (position && self->mode == 1) {
                s_sound.field_0x6d = true;
                s_sound.field_0x3c = 500.0f;
                s_sound.field_0x40 = 2000.0f;
                s_sound.position[0] = position->x;
                s_sound.position[1] = position->y;
                s_sound.position[2] = position->z;
            }
            s_sound.field_0x38 = self->volume;
            s_sound.field_0x44 = self->field_0xb5c;
            s_sound.field_0x4c = self->field_0xb60;
            s_sound.field_0x50 = self->field_0xb64;
            self->handles[2] = fn_71001080b0(g_unk_7101d4d820, reinterpret_cast<const UnkSoundRequest_b50*>(&s_sound));
        }
        if (UnkSound* sound = SoundOf_l1807ec(self->handles[2]))
            fn_7100106024(reinterpret_cast<UnkSound*>(sound), &self->listener);
    }

    if (UnkSound* sound = SoundOf_l1807ec(self->handles[1])) {
        fn_7100105a80(sound, self->fade, 0.0f);
        self->handles[1] = g_unk_7108b6c460;
    }
}
