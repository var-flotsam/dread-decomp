// UnkTU2704 (CSpawnPointComponent's unit): reads a spawn point's generation settings from a sectioned file:
// three string ids, the "Generate" flag and a name, which the file gives as a text or builds from the two ids.
// Names and layouts are placeholders.
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU56.h"
#include "game/UnkTU57.h"
#include "../../../src/game_aca57c/UnkBufferString.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CRntString;
using base::global::CStrId;

struct UnkSectionRecord_l127144 {
    u64 position;
    u64 key;
    u32 type;
    u32 pad_0x14;
};

struct UnkSectionReader_l127144 {
    UnkSectionRecord_l127144* records;
    u32 count;
    u8 pad_0xc[0x28 - 0xc];
    CRntFile file;

    UnkSectionRecord_l127144* End() { return records + count; }
    UnkSectionRecord_l127144* Find(u64 key) {
        for (u32 i = 0; i < count; ++i)
            if (records[i].key == key)
                return &records[i];
        return End();
    }
    // The record of that name when it has that type, else null.
    UnkSectionRecord_l127144* FindTyped(const CStrId& name, u32 type) {
        UnkSectionRecord_l127144* r = Find(name.data->Key());
        return (r != End() && r->type == type) ? r : nullptr;
    }
};

struct UnkSpawnGenerate_l127144 {
    u64 field_0x0;
    CStrId field_0x8;
    CStrId name;  // 0x10
    CStrId field_0x18;
    bool generate;  // 0x20
};

void fn_710112bce8(UnkSectionReader_l127144* reader, const CStrId* id, void* dest, bool flag);

void fn_7101127144(UnkSpawnGenerate_l127144* self, UnkSectionReader_l127144* reader) {
    fn_710112bce8(reader, &GameManagerIdTable().field_0x2140, &self->field_0x0, true);
    fn_710112bce8(reader, &GameManagerIdTable().field_0x2150, &self->field_0x8, true);
    fn_710112bce8(reader, &GameManagerIdTable().field_0xaa8, &self->field_0x18, true);
    {
        CStrId key("Generate", true);
        if (UnkSectionRecord_l127144* r = reader->FindTyped(key, 0x62)) {
            CRntFile_Seek(&reader->file, r->position, 0);
            fn_710007c70c(&reader->file, &self->generate, 1);
        }
    }
    UnkBufferString<0x80, g_unk_7101a1b750> text;
    CRntString_AssignCString(text.Str(), g_empty_text);
    if (UnkSectionRecord_l127144* r = reader->FindTyped(GameManagerIdTable().field_0x1958, 0x73)) {
        char buffer[0x100];
        CRntFile_Seek(&reader->file, r->position, 0);
        fn_710007ca94(&reader->file, buffer);
        CRntString_AssignCString(text.Str(), buffer);
    } else {
        ++self->field_0x8.data->reads;
        CRntString_Assign(text.Str(), &self->field_0x8.data->string);
        ++self->field_0x18.data->reads;
        CRntString joined = CRntString_ConcatCStringFirst("_", &self->field_0x18.data->string);
        CRntString_Append(text.Str(), &joined);
    }
    self->name.ReleaseAndTake(CStrId(*text.Str(), true));
}
