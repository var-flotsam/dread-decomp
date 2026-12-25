// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "game/UnkTU56.h"
#include "base/UnkPooledStrId.h"

struct Unk2_71011ac570 {
    base::UnkPooledString field_0x0;      // 0x0
    Unk2_71011ac570* field_0x8;    // 0x8
};

struct UnkCharClass_71011ac570 {
    u8 pad_0x0[0x108];
    u32 field_0x108;                      // 0x108
    Unk2_71011ac570* field_0x110;  // 0x110
    Unk2_71011ac570* field_0x118;  // 0x118
    base::IAllocator* field_0x120;        // 0x120
    u32 field_0x128;                      // 0x128
};

// Appends a node holding another reference to the path's string to the list at +0x100.
static inline void AppendPath(UnkCharClass_71011ac570* self, const base::global::CFilePathStrId& id) {
    Unk2_71011ac570* node =
        static_cast<Unk2_71011ac570*>(self->field_0x120->Allocate(0x10, 8, self->field_0x128));
    if (!node)
        return;
    node->field_0x0.data = id.data;
    if (&g_file_path_pool->empty != node->field_0x0.data)
        ++node->field_0x0.data->ref_count;
    node->field_0x8 = nullptr;
    if (self->field_0x108 == 0) {
        self->field_0x110 = node;
        self->field_0x118 = node;
    } else {
        self->field_0x118->field_0x8 = node;
        node->field_0x8 = nullptr;
        self->field_0x118 = node;
    }
    ++self->field_0x108;
}

// Reads the class's paths from a file: a count, then one path and one byte per entry.
bool fn_71011ac570(UnkCharClass_71011ac570* self, base::global::CRntFile* file) {
    s32 count;
    CRntFile_Read(file, &count, 4, 1);
    for (s32 i = 0; i < count; ++i) {
        const char* path;
        CRntFile_ReadCString(file, &path);
        base::global::CFilePathStrId id(path, true);
        AppendPath(self, id);
        bool flag;
        CRntFile_Read(file, &flag, 1, 1);
    }
    return true;
}
