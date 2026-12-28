// A constructor in the CCharClassFanComponent unit: the base constructor fn_71011acd10, the
// vtable, cleared members and two empty file-path string ids at +0x50 and +0x58 (the shape of
// fn_710037d138, on the file-path pool).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CCharClassComponent.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkStruct_71008bca30;
extern void* g_unk_7101a7b560[];

struct UnkFanDef {
    void** vtable;
    u8 pad_0x8[0x50];
    bool field_0x58;
    u8 pad_0x59[0x7];
    u64 field_0x60;
    StringPoolEntry* field_0x68;
};

void fn_710087f474(UnkFanDef* self) {
    fn_71011acd10(reinterpret_cast<UnkStruct_71008bca30*>(self));
    self->field_0x58 = true;
    self->field_0x60 = 0;
    self->vtable = g_unk_7101a7b560 + 2;
    if (!g_file_path_pool)
        base::global::EnsureFilePathPool();
    self->field_0x60 = (u64)&g_file_path_pool->empty;
    self->field_0x68 = nullptr;
    if (!g_file_path_pool)
        base::global::EnsureFilePathPool();
    self->field_0x68 = &g_file_path_pool->empty;
}
