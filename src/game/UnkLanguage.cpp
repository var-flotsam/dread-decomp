// The language singleton (unit 2733; g_unk_7101d47358, 0x2068 bytes, created on first use by
// fn_710119c020): the localized texts of the current language in a hash map keyed by string id,
// and a cache of 1024 texts built from them. fn_710119cb44 loads a language's text file into the
// map; fn_710119c208 empties the cache and, unless asked to keep them, the map.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/UnkHashStream.h"
#include "base/UnkStrIdPathPair.h"
#include "base/global/CRntDictionary.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/global/timeline/CEvent.h"
#include "game/UnkTU56.h"
#include "types.h"
#include "base/UnkStrPair.h"
#include "game/UnkLanguageText.h"

using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;

// A localized text (0x20 bytes: the UTF-32 characters at +0x8, null when empty, and their count at
// +0x10), with its constructors and destructor.
static_assert(sizeof(UnkLanguageText) == 0x20, "UnkLanguageText placeholder layout");

struct UnkLanguage {
    base::global::CRntDictionary<CStrId, UnkLanguageText> texts;
    bool field_0x48;
    u8 unk_0x49[0x7];
    u64 field_0x50;
    u32 field_0x58;
    bool field_0x5c;
    bool field_0x5d;
    UnkLanguageText* cache[1024];
    u32 language;
    s32 field_0x2064;
};
static_assert(sizeof(UnkLanguage) == 0x2068, "UnkLanguage placeholder layout");

// Frees the cached texts and, unless `keep_texts`, every text of the map.
void fn_710119c208(UnkLanguage* self, bool keep_texts) {
    for (u64 i = 0; i < 1024; ++i) {
        if (UnkLanguageText* text = self->cache[i]) {
            delete text;
            self->cache[i] = nullptr;
        }
    }
    self->field_0x58 = 0;
    self->field_0x50 = 0;
    if (!keep_texts)
        self->texts.Clear();
}

// Reads values from the file's position as the format says ("s" a string, "w" a UTF-32 string);
// returns the bytes read.
u64 fn_710007d788(base::global::CRntFile* file, const char* format, ...);
// Adds a credits text (keys with "CREDIT_" in them).
void fn_710119ce68(UnkLanguage* self, const CStrId& key, const UnkLanguageText& text);

// Loads the language file at `path`: each entry is a key and a UTF-32 text. Keys the map has, empty
// keys and empty texts are skipped; keys with "CREDIT_" in them go to fn_710119ce68, the others into
// the map (unless `keep_texts`, which keeps the map as it was).
void fn_710119cb44(UnkLanguage* self, const char* path, bool keep_texts) {
    fn_710119c208(self, keep_texts);
    self->field_0x5c = false;
    UnkScopedRntFile file(0x16, nullptr);
    {
        UnkStrPair_0x10 s;
        fn_710008d680(&s, path);
        {
            CRntString mode("rb");
            fn_710007c1ac(reinterpret_cast<UnkFileReader*>(&file), &s, &mode);
        }
        fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(&s));
    }
    CRntFile_Seek(&file, 8, 0);
    while (file.position < file.size) {
        char key[0x200];
        char32_t value[0x1000];
        fn_710007d788(&file, "sw", key, value);
        UnkLanguageText text(value);
        CStrId id(key, true);
        if (!text.chars || !text.count)
            continue;
        StringPoolEntry* e = id.data;
        if (!e->string.length || self->texts.Find(id))
            continue;
        // The id's string (counting the use), null for the empty id.
        ++e->reads;
        const CRntString* str = e == &g_string_pool->empty ? nullptr : &e->string;
        if (str && CRntString_Contains(str, "CREDIT_")) {
            fn_710119ce68(self, id, text);
        } else if (!keep_texts) {
            self->texts.Insert(id, UnkLanguageText(text));
        }
    }
    fn_710007c144(&file);
}
