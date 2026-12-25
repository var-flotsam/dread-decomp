// Unit 424 (CPlaythrough's neighbours): builds the lower-case file path "rom:" + base + the owner's
// name + '/' + the entry's record name + '/' + its file name, for the entry stored under a key, and
// returns it as a file-path id (the empty one when there is none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/UnkCloneCalls.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU57.h"
#include "types.h"
#include "../../game_aca57c/UnkBufferString.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::FilePathStrIdBase;
using base::reflection::CClass;

__attribute__((visibility("hidden"))) extern CRntString g_unk_71726ad748;
extern const char g_unk_710164784b;

struct UnkDefObject_l2ec304 {
    virtual const CClass* vf_0x0();
};

// What CPlaythroughDef_FindCheckpointDef finds for an entry's name: two named parts of the path.
struct UnkPathRecord_l2ec304 {
    u64 field_0x0;
    CStrId folder;  // 0x8
    CStrId file;    // 0x10
};

struct UnkEntry_l2ec304 {
    u64 field_0x0;
    CStrId name;  // 0x8
};

struct UnkPlaythroughEntry425;
struct UnkPlaythroughDef425;
UnkPlaythroughEntry425* CPlaythroughDef_FindCheckpointDef(const UnkPlaythroughDef425* self, const u64* id);

static inline UnkPathRecord_l2ec304* FindRecord_l2ec304(UnkDefObject_l2ec304* def, const CStrId& name) {
    return reinterpret_cast<UnkPathRecord_l2ec304*>(CPlaythroughDef_FindCheckpointDef(
        reinterpret_cast<const UnkPlaythroughDef425*>(def), reinterpret_cast<const u64*>(&name)));
}

struct UnkEntriesTag_l2ec304;

struct UnkPathOwner_l2ec304 {
    u8 pad_0x0[0x58];
    CStrId name;  // 0x58
    u8 pad_0x60[0x10];
    UnkDefObject_l2ec304* object;  // 0x70
    base::UnkKeyedArray<UnkEntriesTag_l2ec304, CStrId, UnkEntry_l2ec304*> entries;  // 0x78
};
static_assert(__builtin_offsetof(UnkPathOwner_l2ec304, entries) == 0x78, "UnkPathOwner_l2ec304 layout");

// The id's string, counting the read.
static inline const CRntString* CountedString(const CStrId& id) {
    ++id.data->reads;
    return &id.data->String();
}

// The string's text, or the empty text.
inline const char* CStr(const CRntString* str) {
    return str->data ? str->data : g_empty_text;
}

// Copies `src` into `dst` with A-Z turned into a-z.
inline void CopyLower_l2ec304(char* dst, const char* src) {
    dst[0] = 0;
    u32 length = static_cast<u32>(strlen(src));
    if (length) {
        for (u32 i = 0; i < length; ++i) {
            char c = src[i];
            if (static_cast<u32>(c - 'A') < 26)
                c += 0x20;
            dst[i] = c;
        }
        dst[length] = 0;
    }
}

// A file-path id built from a string, released like CFilePathStrId.
struct UnkBuiltPath_l2ec304 : FilePathStrIdBase {
    explicit UnkBuiltPath_l2ec304(const CRntString& str) { fn_710001a270(this, str, true); }
    ~UnkBuiltPath_l2ec304() { reinterpret_cast<CFilePathStrId*>(this)->~CFilePathStrId(); }
    CFilePathStrId&& Take() { return reinterpret_cast<CFilePathStrId&&>(*this); }
};

struct UnkEntryAsset_l2f70b0;

CFilePathStrId fn_71002ec304(UnkEntryAsset_l2f70b0* asset, const CStrId& entry_id) {
    UnkPathOwner_l2ec304* self = reinterpret_cast<UnkPathOwner_l2ec304*>(asset);
    CFilePathStrId result(g_empty_file_path_id);
    UnkEntry_l2ec304** entry = self->entries.Find(entry_id);
    if (entry != self->entries.End()) {
        UnkDefObject_l2ec304* object = self->object;
        UnkDefObject_l2ec304* def = object && fn_710009d50c(object->vf_0x0(), fn_71002effc4()) ? object : nullptr;
        if (UnkPathRecord_l2ec304* record = FindRecord_l2ec304(def, (*entry)->name)) {
            char lower[0x80];
            UnkBufferString<0x80, g_unk_7101a1b750> path("rom:");
            CRntString_Append(path.Str(), &g_unk_71726ad748);
            CRntString_Append(path.Str(), CountedString(self->name));
            char separator = g_unk_710164784b;
            CRntString_AppendChar(path.Str(), separator);
            CRntString_Append(path.Str(), CountedString(record->folder));
            CRntString_AppendChar(path.Str(), separator);
            CopyLower_l2ec304(lower, record->file.Text());
            {
                UnkBufferString<0x80, g_unk_7101a1b750> lowered(lower);
                CRntString_AppendCString(path.Str(), CStr(lowered.Str()));
            }
            result = UnkBuiltPath_l2ec304(*path.Str()).Take();
        }
    }
    return result;
}
