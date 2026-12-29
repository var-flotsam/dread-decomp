// Unit 241: finds the index of the first entry whose name equals the given name, compared
// case-insensitively (the name is lower-cased into a string with inline storage), bumping the
// entry's use count while it looks; -1 when none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkTU57.h"
#include "types.h"

#include <string.h>

struct UnkNamedEntry_71001b47b4 {
    u8 pad_0x0[8];
    base::global::CStrId name;  // +0x8
};

struct UnkNameList_71001b47b4 {
    u8 pad_0x0[0x80];
    u8 entries[0x38];
    u32 count;  // +0xb8
};

UnkNamedEntry_71001b47b4** fn_71001b459c(void* entries, u32 index);

u32 fn_71001b47b4(UnkNameList_71001b47b4* self, const char* name) {
    char lower[0x100];
    lower[0] = 0;
    u32 len = strlen(name);
    if (len != 0) {
        u64 i = 0;
        do {
            char c = name[i];
            if (c >= 'A' && c <= 'Z')
                c += 0x20;
            lower[i] = c;
        } while (++i < len);
        lower[len] = 0;
    }

    UnkTunableLine key;
    CRntString_AssignCString(key.Str(), lower);

    u32 found = 0xffffffff;
    if (self->count != 0) {
        u32 i = 0;
        do {
            UnkNamedEntry_71001b47b4* entry = *fn_71001b459c(self->entries, i);
            // The id's string compared whole (the CRntString at StringPoolEntry::text), counting the read.
            ++entry->name.data->reads;
            bool same = fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(key.Str()),
                                      reinterpret_cast<const UnkCompared_0x30*>(&entry->name.data->string));
            found = same ? i : 0xffffffff;
            i += !same;
        } while ((found == 0xffffffff) & (i < self->count));
    }
    return found;
}
