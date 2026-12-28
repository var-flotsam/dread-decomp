// CVideoManagerComponent's unit: sets the first video from a file path (fn_7100aa8a54 sets the
// second). An empty path clears the video's string id (+0x40) and path (+0x50); otherwise the path,
// prefixed with "rom:" unless it has it, becomes the id, and the id's text becomes the path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

struct UnkVideoManager_laa86cc {
    u8 pad_0x0[0x40];
    CStrId video;  // 0x40
    u8 pad_0x48[0x8];
    CFilePathStrId path;  // 0x50
};

// A string id built from a string out of line (fn_7100000850), released like CStrId.
struct UnkBuiltStrId_laa86cc {
    union {
        CStrId id;
    };

    explicit UnkBuiltStrId_laa86cc(const CRntString& str) { CStrId_ConstructFromRntString(&id, str, true); }
    ~UnkBuiltStrId_laa86cc() { id.~CStrId(); }
};

// A file-path id built from a string out of line (fn_710001a270), released like CFilePathStrId.
struct UnkBuiltPathId_laa86cc {
    union {
        CFilePathStrId id;
    };

    explicit UnkBuiltPathId_laa86cc(const CRntString& str) { fn_710001a270(&id, str, true); }
    ~UnkBuiltPathId_laa86cc() { id.~CFilePathStrId(); }
};

// An id's string, counting the read.
template <class Id>
static inline const CRntString& IdString(const Id& id) {
    ++id.data->reads;
    return id.data->String();
}

void fn_7100aa86cc(UnkVideoManager_laa86cc* self, const CFilePathStrId& path) {
    if (path.data == &g_file_path_pool->empty) {
        self->video = base::global::CStrId::Empty();
        self->path = g_empty_file_path_id;
        return;
    }
    ++path.data->reads;
    if (path.data != &g_file_path_pool->empty && CRntString_Contains(&path.data->String(), "rom:")) {
        self->video = static_cast<CStrId&&>(UnkBuiltStrId_laa86cc(IdString(path)).id);
        self->path = static_cast<CFilePathStrId&&>(UnkBuiltPathId_laa86cc(IdString(self->video)).id);
    } else {
        CRntString name("rom:");
        const CRntString& text = IdString(path);
        CRntString_AppendText(&name, text.data ? text.data : g_empty_text, text.length);
        self->video = static_cast<CStrId&&>(UnkBuiltStrId_laa86cc(name).id);
        self->path = static_cast<CFilePathStrId&&>(UnkBuiltPathId_laa86cc(IdString(self->video)).id);
    }
}
