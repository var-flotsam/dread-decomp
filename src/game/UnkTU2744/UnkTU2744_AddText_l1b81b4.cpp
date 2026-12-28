// Unit 2744 (gui manager): puts a text entry (file path, name, mode, flag) under an id in the root's text
// map, replacing one already there, then loads the object for the path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "game/UnkTU2744.h"

#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkGuiRoot.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using FilePathId = base::UnkStrIdMemberOf<g_file_path_pool>;

// The entry a node takes over.
struct UnkGuiEntry_b0209 {
    FilePathId path;
    base::global::CRntString text;  // 0x8
    u32 field_0x38;
    u8 field_0x3c;
};

// The text entries by name.
using UnkGuiTextMap_b0209 = base::global::CRntDictionary<CStrId, UnkGuiEntry_b0209>;
using UnkGuiTextNode_b0209 = UnkGuiTextMap_b0209::TNode;

UnkGuiTextNode_b0209* fn_71011bd280(UnkGuiTextMap_b0209* self, const CStrId* key, UnkGuiEntry_b0209* entry);
UnkGuiTextNode_b0209* fn_71011b8344(UnkGuiTextMap_b0209* self, const CStrId* key);

struct UnkGuiPathCache;

// The entry as it is built here: copies of the path and the name.
struct UnkGuiEntryArgs_l1b81b4 {
    CFilePathStrId path;
    CRntString text;  // 0x8
    u32 mode;         // 0x38
    bool flag;        // 0x3c

    UnkGuiEntryArgs_l1b81b4(const CFilePathStrId& p, const CRntString& t, u32 m, bool f)
        : path(p), text(t), mode(m), flag(f) {}
};

struct UnkGuiRootTexts_l1b81b4 {
    u8 pad_0x0[0x140];
    UnkGuiTextMap_b0209 texts;  // 0x140
};

void fn_71011b81b4(UnkGuiRoot* root, const CStrId& id, const CFilePathStrId& path, const CRntString& name, u32 mode,
                   bool flag) {
    auto* self = reinterpret_cast<UnkGuiRootTexts_l1b81b4*>(root);
    UnkGuiTextMap_b0209* texts = &self->texts;
    if (texts->FindNode(id))
        fn_71011b8344(texts, &id);
    {
        UnkGuiEntryArgs_l1b81b4 entry(path, name, mode, flag);
        fn_71011bd280(texts, &id, reinterpret_cast<UnkGuiEntry_b0209*>(&entry));
    }
    for (int i = 0; i < 5; i++)
        fn_71011b8470(reinterpret_cast<UnkGuiPathCache*>(root), &path);
}
