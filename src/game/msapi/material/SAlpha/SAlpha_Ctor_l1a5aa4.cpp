// msapi::material::SAlpha's unit (tools/tu_map.py unit 229): a constructor over the base object
// (fn_7100023838): three empty string ids, an index of -1, an empty file path, and scales of one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::StringPoolEntry;

extern void* g_unk_7101a1e328[];

struct UnkMaterialDef_l1a5aa4 {
    void** vtable;
    StringPoolEntry* ids[3];  // 0x8
    s32 index;  // 0x20
    u8 pad_0x24[4];
    StringPoolEntry* path;  // 0x28
    u8 pad_0x30[0x28];
    f32 field_0x58;
    u8 pad_0x5c[4];
    f32 field_0x60;
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
    u32 field_0x70;
    u8 pad_0x74[4];
    u64 field_0x78;
    u64 field_0x80;
};
static_assert(__builtin_offsetof(UnkMaterialDef_l1a5aa4, field_0x80) == 0x80, "layout");

static inline void MakeEmpty(StringPoolEntry** id) {
    *id = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    *id = &g_string_pool->empty;
}

static inline void MakeEmptyPath(StringPoolEntry** id) {
    *id = nullptr;
    if (!g_file_path_pool)
        base::global::EnsureFilePathPool();
    *id = &g_file_path_pool->empty;
}

void fn_71001a5aa4(UnkMaterialDef_l1a5aa4* self) {
    fn_7100023838(self);
    self->vtable = g_unk_7101a1e328 + 2;
    MakeEmpty(&self->ids[0]);
    MakeEmpty(&self->ids[1]);
    MakeEmpty(&self->ids[2]);
    self->index = -1;
    MakeEmptyPath(&self->path);
    self->field_0x58 = 16.0f;
    self->field_0x60 = 1.0f;
    self->field_0x64 = 1.0f;
    self->field_0x68 = 0.0f;
    self->field_0x6c = 0.0f;
    self->field_0x70 = 0;
    self->field_0x78 = 0;
    self->field_0x80 = 0;
}
