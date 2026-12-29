// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): fn_7100ee7e74: appends the file-path ids that the file device lists for the id at +0x20 of the source (fn_7100089eec) to the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/UnkFilePathList.h"
#include "base/UnkListedPath.h"
#include "base/UnkResPathVec.h"
#include "base/file/CPackManagerDevice.h"
#include "base/global/CRntVector.h"
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "game/UnkTU23.h"
#include "game/UnkTU63.h"
#include "types.h"

using base::global::CFilePathStrId;

// Appends a counted copy of `id` (PushBack's growth, including its hang).
static inline void Append(UnkResPathVec* v, const base::UnkStrIdMemberOf<g_file_path_pool>& id) {
    u32 n = v->count;
    u32 c = v->capacity;
    if (c <= n && v->step != 0)
        c = (n / v->step + 1) * v->step;
    if ((s32)n >= (s32)c)
        for (;;) {
        }
    fn_7100018450(v, c);
    CFilePathStrId* slot = &v->data[v->count];
    base::global::StringPoolEntry* d = id.data;
    slot->data = d;
    if (&g_file_path_pool->empty != d)
        ++d->ref_count;
    ++v->count;
}

struct UnkFileSource_ovb0190 {
    u8 pad_0x0[0x20];
    CFilePathStrId field_0x20;
};

void fn_7100ee7e74(void* source, UnkResPathVec* out) {
    if (!source)
        return;
    const CFilePathStrId* path = &static_cast<const UnkFileSource_ovb0190*>(source)->field_0x20;
    if (path->data == &g_file_path_pool->empty)
        return;
    UnkFilePathList list;
    base::file::UnkFileDevice* device = g_unk_7101d4d828;
    if (!device) {
        device = static_cast<base::file::UnkFileDevice*>(AllocateObject(0x1348, 0x3f));
        fn_71000893a8(device);
        g_unk_7101d4d828 = device;
    }
    fn_7100089eec(device, path, &list);
    for (UnkListedPath* n = list.head; n; n = n->next)
        Append(out, n->id);
}
