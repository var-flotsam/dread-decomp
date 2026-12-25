// nn::atk unit: looks up a sound by name in the archive's info table and, when it is a wave sound,
// fills the caller's info from its record and up to eight track records.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAtkNamedTable;
struct UnkAtkNamedRecord2;
struct UnkAtkBlockRefOwner;
const UnkAtkNamedRecord2* fn_710120fc5c(const UnkAtkNamedTable* table, const char* name);
u32 fn_710120ff8c(const UnkAtkNamedRecord2* record);
const void* fn_71012104a0(const UnkAtkBlockRefOwner* self);
char* fn_710120ffbc(char* p0);
char* fn_7101210480(char* p0);
char* fn_71012104cc(char* p0);

// A typed offset inside the binary file, counted from the start of the block that holds it.
struct UnkAtkRef_l210c34 {
    u16 typeId;
    u16 pad_0x2;
    s32 offset;
};

template <typename T>
inline const T* Resolve(const void* base, s32 offset) {
    return reinterpret_cast<const T*>(static_cast<const u8*>(base) + offset);
}

struct UnkAtkByteTable_l210c34 {
    u32 count;
    u8 items[1];
};

struct UnkAtkTrackFile_l210c34 {
    u8 field_0x0[4];
    UnkAtkRef_l210c34 channels;
    UnkAtkRef_l210c34 volume;
    u8 field_0x14[3];

    const UnkAtkByteTable_l210c34* GetChannels() const {
        return Resolve<UnkAtkByteTable_l210c34>(this, channels.offset);
    }
};

struct UnkAtkRefTable_l210c34 {
    u32 count;
    UnkAtkRef_l210c34 items[1];

    const UnkAtkTrackFile_l210c34* GetTrack(u32 index) const {
        if (index < count && items[index].typeId == 0x220e)
            return Resolve<UnkAtkTrackFile_l210c34>(this, items[index].offset);
        return nullptr;
    }
};

struct UnkAtkSoundFile_l210c34 {
    u16 field_0x0;
    u16 field_0x2;
    u8 pad_0x4[8];
    f32 field_0xc;
    u8 pad_0x10[0x10];
    s32 field_0x20;
};

struct UnkAtkPair_l210c34 {
    u8 first;
    u8 second;
};

struct UnkAtkTriple_l210c34 {
    u8 first;
    u8 second;
    u8 third;
};

struct UnkAtkSoundParam_l210c34 {
    u8 volume;
    UnkAtkPair_l210c34 field_0x1;
    u8 field_0x3;
};

struct UnkAtkTrackParam_l210c34 {
    u8 volume;
    UnkAtkTriple_l210c34 field_0x1;
};

struct UnkAtkTrackInfo_l210c34 {
    u8 field_0x0[4];
    UnkAtkTrackParam_l210c34 param;
    u8 field_0x8[3];
    u8 channelCount;
    u8 channels[2];
};

struct UnkAtkSoundInfo_l210c34 {
    u16 field_0x0;
    u16 field_0x2;
    f32 field_0x4;
    UnkAtkSoundParam_l210c34 param;
    UnkAtkTrackInfo_l210c34 tracks[8];
    u32 field_0x7c;
    u32 field_0x80;
    s32 field_0x84;
};
static_assert(__builtin_offsetof(UnkAtkSoundInfo_l210c34, field_0x7c) == 0x7c, "field_0x7c offset");

struct UnkAtkArchiveReader_l210c34 {
    u8 pad_0x0[8];
    u32 version;
    u8 pad_0xc[0x34];
    const UnkAtkNamedTable* table;
};
static_assert(__builtin_offsetof(UnkAtkArchiveReader_l210c34, table) == 0x40, "table offset");

bool fn_7101210c34(UnkAtkArchiveReader_l210c34* self, const char* name, UnkAtkSoundInfo_l210c34* out) {
    const UnkAtkNamedRecord2* record = fn_710120fc5c(self->table, name);
    if (record == nullptr || fn_710120ff8c(record) != 2)
        return false;

    char* fileData = fn_710120ffbc(reinterpret_cast<char*>(const_cast<UnkAtkNamedRecord2*>(record)));
    const UnkAtkSoundFile_l210c34* file = reinterpret_cast<const UnkAtkSoundFile_l210c34*>(fileData);
    out->field_0x0 = file->field_0x0;
    out->field_0x2 = file->field_0x2;

    const u8* extra = static_cast<const u8*>(fn_71012104a0(reinterpret_cast<const UnkAtkBlockRefOwner*>(file)));
    if (extra != nullptr) {
        out->field_0x7c = extra[0];
        out->field_0x80 = extra[2];
    } else {
        out->field_0x7c = 1;
        out->field_0x80 = 0;
    }

    if (self->version >= 0x20100) {
        out->field_0x4 = file->field_0xc;
        const UnkAtkSoundParam_l210c34 param =
            *reinterpret_cast<const UnkAtkSoundParam_l210c34*>(fn_71012104cc(fileData));
        out->param.volume = param.volume;
        out->param.field_0x3 = param.field_0x3;
        out->param.field_0x1 = param.field_0x1;
    } else {
        out->field_0x4 = 1.0f;
        out->param.volume = 0x7f;
        out->param.field_0x1 = UnkAtkPair_l210c34();
        out->param.field_0x3 = 0;
    }

    out->field_0x84 = self->version >= 0x20200 ? file->field_0x20 : -1;

    const UnkAtkRefTable_l210c34* tracks = reinterpret_cast<const UnkAtkRefTable_l210c34*>(fn_7101210480(fileData));
    if (tracks == nullptr)
        return true;

    const u32 trackCount = tracks->count;
    for (u64 i = 0; i < trackCount && i < 8; i++) {
        const UnkAtkTrackFile_l210c34* track = tracks->GetTrack(i);
        UnkAtkTrackInfo_l210c34& info = out->tracks[i];
        info.field_0x0[0] = track->field_0x0[0];
        info.field_0x0[1] = track->field_0x0[1];
        info.field_0x0[2] = track->field_0x0[2];
        info.field_0x0[3] = track->field_0x0[3];

        const UnkAtkByteTable_l210c34* channels = track->GetChannels();
        info.channelCount = channels->count;

        if (self->version >= 0x20100) {
            const UnkAtkTrackParam_l210c34 param = *Resolve<UnkAtkTrackParam_l210c34>(track, track->volume.offset);
            info.param.volume = param.volume;
            info.param.field_0x1 = param.field_0x1;
        } else {
            info.param.volume = 0x7f;
            info.param.field_0x1 = UnkAtkTriple_l210c34();
        }

        if (self->version >= 0x20100) {
            info.field_0x8[0] = track->field_0x14[0];
            info.field_0x8[1] = track->field_0x14[1];
            info.field_0x8[2] = track->field_0x14[2];
        } else {
            info.field_0x8[0] = 0x40;
            info.field_0x8[1] = 0;
            info.field_0x8[2] = 0;
        }

        const u8 count = static_cast<u8>(channels->count);
        const u32 channelCount = count < 2 ? count : 2;
        for (u64 c = 0; c < channelCount; c++)
            info.channels[c] = track->GetChannels()->items[c];
    }
    return true;
}
