// Unit 2577 (CSubAreaManager::CTunableSubAreaManager): requests the files of the sub-area named `id` that are
// not loaded yet and, when there were any, queues the manager's path handler on the file device.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../game_s7/UnkIter.h"
#include "base/UnkResPathVec.h"
#include "base/file/CPackManagerDevice.h"
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkFileRequestArgs.h"
#include "game/UnkStrIdKeyEqual.h"
#include "game/UnkSubArea.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU23.h"
#include "game/operator_new.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;
using base::global::CStrId;

struct CSubAreaManager;
struct UnkSubAreaPaths_b49a6;
bool fn_7100089668(base::file::UnkFileDevice* self, const base::file::UnkPathRequestArgs& args);
u32 fn_7100089a90(char* p0);
void fn_7100ee48ec(CSubAreaManager* self);
void fn_7100ee7e74(void* source, UnkResPathVec* out);
void fn_7100ef1580(UnkSubAreaPaths_b49a6* self);

static_assert(sizeof(UnkSubArea) == 0x188, "layout");

static inline UnkIter<UnkSubArea> Begin(UnkSubAreaMgr_b190* self) {
    return UnkIter<UnkSubArea>{self->field_0x860.data};
}
static inline UnkIter<UnkSubArea> End(UnkSubAreaMgr_b190* self) {
    return UnkIter<UnkSubArea>{self->field_0x860.data + self->field_0x860.count};
}

// std::find_if with the predicate by reference.
template <class Iter, class Pred>
inline Iter FindIf_lee9bfc(Iter first, Iter last, const Pred& pred) {
    for (; first != last; ++first) {
        if (pred(*first))
            break;
    }
    return first;
}

static inline base::file::UnkFileDevice* FileDevice() {
    if (!g_unk_7101d4d828) {
        base::file::UnkFileDevice* device =
            static_cast<base::file::UnkFileDevice*>(AllocateObject(0x1348, 0x3f));
        fn_71000893a8(device);
        g_unk_7101d4d828 = device;
    }
    return g_unk_7101d4d828;
}

static inline CFilePathStrId* FindPath(CRntVector<CFilePathStrId>& paths, const CFilePathStrId& path) {
    for (u32 i = 0; i < paths.count; ++i) {
        if (paths.data[i] == path)
            return &paths.data[i];
    }
    return paths.data + paths.count;
}

static inline void AppendPath(CRntVector<CFilePathStrId>& paths, const CFilePathStrId& path) {
    u32 count = paths.count;
    u32 capacity = paths.capacity;
    if (capacity <= count && paths.step != 0)
        capacity = (count / paths.step + 1) * paths.step;
    if (static_cast<s32>(count) >= static_cast<s32>(capacity))
        for (;;) {
        }
    fn_7100018450(&paths, capacity);
    new (&paths.data[paths.count]) CFilePathStrId(path);
    ++paths.count;
}

void fn_7100ee9bfc(void* manager, const CStrId* id) {
    auto* self = static_cast<UnkSubAreaMgr_b190*>(manager);
    if (self->field_0x3f0 && self->field_0x3f0->field_0x0 == *id)
        return;
    fn_7100ee48ec(reinterpret_cast<CSubAreaManager*>(self));

    base::file::UnkFileDevice* device = FileDevice();
    auto found = FindIf_lee9bfc(Begin(self), End(self), UnkStrIdKeyEqual{id});
    if (found == End(self))
        return;

    UnkResPathVec files(0xf);
    // At 0x38, what lists the sub-area's files.
    fn_7100ee7e74(found.p->field_0x38, &files);
    bool any = false;
    for (const CFilePathStrId& path : files) {
        if (FindPath(self->field_0x388, path) != self->field_0x388.end())
            continue;
        UnkFileRequestArgs args = {0, 0};
        fn_7100089754(device, &path, false, 9, &args);
        AppendPath(self->field_0x3b8, path);
        any = true;
    }
    if (any) {
        self->field_0x3b0 = true;
        base::file::UnkPathRequestArgs args;
        args.field_0x0 = reinterpret_cast<u64>(self);
        args.field_0x8 = reinterpret_cast<u64>(&fn_7100ef1580);
        fn_7100089668(device, args);
        fn_7100089a90(reinterpret_cast<char*>(device));
    }
    files.Free();
}
