// nn::atk unit 2772: takes in a loaded group file: registers the files it embeds, then links the items it
// lists; a group whose first file is not embedded has its items loaded one by one instead.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkLoader.h"
#include "game/UnkTU2772.h"
#include "types.h"

// The reader of a group file.
struct UnkAtkGroupReader_l21224c {
    const u32* info;  // 0x0: the number of files first
    u8 pad_0x8[0x10];
};

// Where a group's file is: its id and, when the group embeds it, its data.
struct UnkAtkGroupFile_l21224c {
    u32 file_id;
    u32 size;
    void* data;  // 0x8
};

// An item the group lists and what to load of it.
struct UnkAtkGroupItem_l21224c {
    u32 id;
    u32 flags;
};

void fn_710120eee4(UnkAtkGroupReader_l21224c* reader, void* data);
bool fn_710120efbc(UnkAtkGroupReader_l21224c* reader, UnkAtkGroupFile_l21224c* out, u32 index);
u32 fn_710120f00c(UnkAtkGroupReader_l21224c* reader);
bool fn_710120f024(UnkAtkGroupReader_l21224c* reader, UnkAtkGroupItem_l21224c* out, u32 index);

struct UnkAtkIdRange {
    u32 first;
    u32 last;
    u64 field_0x8;

    UnkAtkIdRange() : first(0xffffffff), last(0xffffffff), field_0x8(0) {}
};

bool fn_7101206f40(UnkAtkArchive* archive, u32 id, UnkAtkIdRange* out);

struct UnkAtkGroupEntry_b0150 {
    u32 id;
    u32 index;
};

struct UnkAtkGroup_b0150 {
    u32 count;  // 0x0
    UnkAtkGroupEntry_b0150 entries[1];  // 0x4
};

struct UnkAtkCursor_b0150 {
    u8 pad_0x0[0x18];
};

bool fn_7101211438(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg);
void fn_71012124d8(UnkAtkLoader* self, u32 id, void* arg);
void fn_71012126dc(UnkAtkLoaderObject_b0148* self, s32 key, void* out);

// Links the first entry of a bank's file.
static inline void LinkBank(UnkAtkLoader* self, u32 id, void* arg) {
    if (id == 0xffffffff)
        return;
    alignas(8) u32 file_id = 0xffffffff;
    if (!fn_7101206e60(self->archive, &file_id, id))
        return;
    void* data = self->Find(file_id);
    if (!data)
        return;
    UnkAtkCursor_b0150 cursor;
    fn_7101215788(&cursor, data);
    UnkAtkGroup_b0150* group = fn_7101215a38(&cursor);
    if (group && group->count)
        fn_710121279c(reinterpret_cast<UnkAtkLoaderObject_b0148*>(self), group->entries[0].id, arg);
}

bool fn_710121224c(UnkAtkLoader* self, void* data, void* heap, void* arg) {
    UnkAtkGroupReader_l21224c reader;
    fn_710120eee4(&reader, data);
    const u32 file_count = *reader.info;
    bool embedded = true;
    for (u32 i = 0; i < file_count; ++i) {
        UnkAtkGroupFile_l21224c file;
        if (!fn_710120efbc(&reader, &file, i))
            return false;
        if (file.data) {
            self->Register(file.file_id, file.data);
        } else if (i == 0) {
            embedded = false;
            break;
        }
    }

    if (!embedded) {
        const u32 count = fn_710120f00c(&reader);
        for (u32 i = 0; i < count; ++i) {
            UnkAtkGroupItem_l21224c item;
            if (!fn_710120f024(&reader, &item, i))
                continue;
            if (!fn_7101211438(self, item.id, heap, item.flags, arg))
                return false;
        }
        return true;
    }

    const u32 count = fn_710120f00c(&reader);
    for (u32 i = 0; i < count; ++i) {
        UnkAtkGroupItem_l21224c item;
        if (!fn_710120f024(&reader, &item, i) || !(item.flags & 8))
            continue;
        switch (item.id >> 24) {
        case 1:
            if (fn_7101206a60(self->archive, item.id) == 1)
                fn_71012124d8(self, item.id, heap);
            break;
        case 2: {
            UnkAtkIdRange range;
            if (!fn_7101206f40(self->archive, item.id, &range) || range.first == 0xffffffff)
                break;
            switch (fn_7101206a60(self->archive, range.first)) {
            case 1:
                for (u32 id = range.first; id <= range.last; ++id)
                    fn_71012124d8(self, id, heap);
                break;
            case 3:
                fn_71012126dc(reinterpret_cast<UnkAtkLoaderObject_b0148*>(self), range.first, heap);
                break;
            }
            break;
        }
        case 3:
            LinkBank(self, item.id, heap);
            break;
        }
    }
    return true;
}
