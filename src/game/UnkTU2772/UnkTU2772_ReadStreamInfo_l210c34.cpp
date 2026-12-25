// nn::atk unit 2772: fills a stream sound's information (tracks, pitch, sends) from the sound archive's info
// block. Fields the file's version does not have yet get their defaults. Answers whether the id is a stream.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAtkNamedTable;
struct UnkAtkNamedRecord2;
struct UnkAtkBlockRefOwner;

enum : u32 {
    UnkAtkVersion_Sends_l210c34 = 0x20100,
    UnkAtkVersion_FileType_l210c34 = 0x20200,
};

// A reference to a block of the file, its offset counted from the start of the block that holds it.
struct UnkAtkRef_l210c34 {
    u16 type;
    u16 pad_0x2;
    s32 offset;
};

struct UnkAtkSend_l210c34 {
    u8 main;
    u8 fx[3];
};

struct UnkAtkChannelTable_l210c34 {
    u32 count;
    u8 items[1];
};

struct UnkAtkTrackBlock_l210c34 {
    u8 volume;
    u8 pan;
    u8 span;
    u8 flags;
    UnkAtkRef_l210c34 channels;  // 0x4
    UnkAtkRef_l210c34 send;      // 0xc
    u8 low_pass;                 // 0x14
    u8 biquad_type;              // 0x15
    u8 biquad_value;             // 0x16

    const UnkAtkChannelTable_l210c34& GetChannels() const {
        return *reinterpret_cast<const UnkAtkChannelTable_l210c34*>(reinterpret_cast<const u8*>(this) +
                                                                    channels.offset);
    }
    const UnkAtkSend_l210c34& GetSend() const {
        return *reinterpret_cast<const UnkAtkSend_l210c34*>(reinterpret_cast<const u8*>(this) + send.offset);
    }
};

struct UnkAtkTrackTable_l210c34 {
    u32 count;
    UnkAtkRef_l210c34 items[1];

    const UnkAtkTrackBlock_l210c34* Get(u32 index) const {
        if (index >= count)
            return nullptr;
        if (items[index].type != 0x220e)
            return nullptr;
        return reinterpret_cast<const UnkAtkTrackBlock_l210c34*>(reinterpret_cast<const u8*>(this) +
                                                                 items[index].offset);
    }
};

struct UnkAtkStreamBlock_l210c34 {
    u16 track_flags;
    u16 channel_count;
    u8 pad_0x4[0x8];
    f32 pitch;  // 0xc
    u8 pad_0x10[0x10];
    u32 file_type;  // 0x20
};

struct UnkAtkStreamExtra_l210c34 {
    u8 field_0x0;
    u8 field_0x1;
    u8 field_0x2;
};

struct UnkAtkTrackInfo_l210c34 {
    u8 volume;
    u8 pan;
    u8 span;
    u8 flags;
    u8 main_send;
    u8 fx_send[3];
    u8 low_pass;
    u8 biquad_type;
    u8 biquad_value;
    u8 channel_count;
    u8 channels[2];
};

struct UnkAtkStreamInfo_l210c34 {
    u16 track_flags;
    u16 channel_count;
    f32 pitch;
    u8 main_send;
    u8 fx_send[3];
    UnkAtkTrackInfo_l210c34 tracks[8];  // 0xc
    u32 field_0x7c;
    u32 field_0x80;
    u32 file_type;  // 0x84
};
static_assert(__builtin_offsetof(UnkAtkStreamInfo_l210c34, field_0x7c) == 0x7c, "field_0x7c offset");

struct UnkAtkInfoReader_l210c34 {
    u8 pad_0x0[0x8];
    u32 version;  // 0x8
    u8 pad_0xc[0x34];
    const UnkAtkNamedTable* table;  // 0x40
};

const UnkAtkNamedRecord2* fn_710120fc5c(const UnkAtkNamedTable* table, const char* name);
u32 fn_710120ff8c(const UnkAtkNamedRecord2* record);
const UnkAtkStreamBlock_l210c34* fn_710120ffbc(const UnkAtkNamedRecord2* record);
const UnkAtkTrackTable_l210c34* fn_7101210480(const UnkAtkStreamBlock_l210c34* block);
const void* fn_71012104a0(const UnkAtkBlockRefOwner* self);
const UnkAtkSend_l210c34* fn_71012104cc(const UnkAtkStreamBlock_l210c34* block);

static inline u32 Min(u32 a, u32 b) {
    return a < b ? a : b;
}

bool fn_7101210c34(const UnkAtkInfoReader_l210c34* self, const char* name, UnkAtkStreamInfo_l210c34* info) {
    const UnkAtkNamedRecord2* record = fn_710120fc5c(self->table, name);
    if (record == nullptr)
        return false;
    if (fn_710120ff8c(record) != 2)
        return false;

    const UnkAtkStreamBlock_l210c34* block = fn_710120ffbc(record);
    info->track_flags = block->track_flags;
    info->channel_count = block->channel_count;

    const UnkAtkStreamExtra_l210c34* extra =
        static_cast<const UnkAtkStreamExtra_l210c34*>(fn_71012104a0(reinterpret_cast<const UnkAtkBlockRefOwner*>(block)));
    if (extra != nullptr) {
        info->field_0x7c = extra->field_0x0;
        info->field_0x80 = extra->field_0x2;
    } else {
        info->field_0x7c = 1;
        info->field_0x80 = 0;
    }

    if (self->version >= UnkAtkVersion_Sends_l210c34) {
        info->pitch = block->pitch;
        UnkAtkSend_l210c34 send = *fn_71012104cc(block);
        info->main_send = send.main;
        for (s32 i = 0; i < 3; ++i)
            info->fx_send[i] = send.fx[i];
    } else {
        info->pitch = 1.0f;
        info->main_send = 0x7f;
        for (s32 i = 0; i < 3; ++i)
            info->fx_send[i] = 0;
    }
    const bool has_file_type = self->version >= UnkAtkVersion_FileType_l210c34;
    const u32 file_type = block->file_type;
    info->file_type = has_file_type ? file_type : static_cast<u32>(-1);

    const UnkAtkTrackTable_l210c34* tracks = fn_7101210480(block);
    if (tracks == nullptr)
        return true;

    const u32 track_count = tracks->count;
    for (u32 i = 0; i < 8 && i < track_count; ++i) {
        const UnkAtkTrackBlock_l210c34* track = tracks->Get(i);
        info->tracks[i].volume = track->volume;
        info->tracks[i].pan = track->pan;
        info->tracks[i].span = track->span;
        info->tracks[i].flags = track->flags;
        info->tracks[i].channel_count = track->GetChannels().count;
        if (self->version >= UnkAtkVersion_Sends_l210c34) {
            UnkAtkSend_l210c34 send = track->GetSend();
            info->tracks[i].main_send = send.main;
            for (s32 j = 0; j < 3; ++j)
                info->tracks[i].fx_send[j] = send.fx[j];
        } else {
            info->tracks[i].main_send = 0x7f;
            for (s32 j = 0; j < 3; ++j)
                info->tracks[i].fx_send[j] = 0;
        }
        if (self->version >= UnkAtkVersion_Sends_l210c34) {
            info->tracks[i].low_pass = track->low_pass;
            info->tracks[i].biquad_type = track->biquad_type;
            info->tracks[i].biquad_value = track->biquad_value;
        } else {
            info->tracks[i].low_pass = 0x40;
            info->tracks[i].biquad_type = 0;
            info->tracks[i].biquad_value = 0;
        }
        const u32 channel_count = Min(info->tracks[i].channel_count, 2);
        for (u32 j = 0; j < channel_count; ++j)
            info->tracks[i].channels[j] = track->GetChannels().items[j];
    }
    return true;
}
