// CDeviceNX's unit (tools/tu_map.py unit 38): lists the entries under a path. The device's table fills
// a list of strings, which are turned into file-path ids appended to the caller's list (cleared first).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/file/nx/UnkNamedId.h"
#include "base/UnkVtableList.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/file/nx/UnkStrList_l02e468.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;

// A node of the caller's list of file-path ids; it takes the id it is built from.
struct UnkPathNode_l02e468 {
    union {
        CFilePathStrId id;
    };
    UnkPathNode_l02e468* next;

    explicit UnkPathNode_l02e468(CFilePathStrId& from) {
        id.data = from.data;
        from.data = &g_file_path_pool->empty;
        next = nullptr;
    }
    ~UnkPathNode_l02e468() { id.~CFilePathStrId(); }
};

typedef base::UnkVtableList<UnkPathNode_l02e468> UnkPathList_l02e468;

// A file-path id built from a string.
struct UnkBuiltPathId_l02e468 {
    union {
        CFilePathStrId id;
    };

    explicit UnkBuiltPathId_l02e468(const CRntString& str) { fn_710001a270(&id, str, true); }
    ~UnkBuiltPathId_l02e468() { id.~CFilePathStrId(); }
};

struct UnkDeviceNX_l02e468;

u32 fn_710002e468(UnkDeviceNX_l02e468* self, const CFilePathStrId& path, u32 mode, bool a, bool b,
                  UnkPathList_l02e468* out) {
    UnkStrList_l02e468 names;
    ++path.data->reads;
    u32 result = fn_710002e6e0(&reinterpret_cast<UnkNamedId_710002ddc0*>(self)->name, &path.data->String(), mode, a, b, &names);
    out->ClearDestroying();
    UnkStrNode_l02e468* first = names.head;
    for (UnkStrNode_l02e468* n = first; n; n = n->next) {
        UnkBuiltPathId_l02e468 id(n->str);
        void* mem = out->allocator->Allocate(sizeof(UnkPathNode_l02e468), 8, out->flags);
        if (mem)
            out->PushBack(new (mem) UnkPathNode_l02e468(id.id));
    }
    names.Destroy(first);
    return result;
}
