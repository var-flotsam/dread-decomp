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

// A sub-area: its name and, at 0x38, what lists its files.
struct UnkSubAreaEntry_lee9bfc {
    CStrId id;
    u8 pad_0x8[0x30];
    u8 files[0x150];  // 0x38
};
static_assert(sizeof(UnkSubAreaEntry_lee9bfc) == 0x188, "layout");

struct UnkSubAreaMgr_lee9bfc {
    using Iter = UnkIter<UnkSubAreaEntry_lee9bfc>;

    u8 pad_0x0[0x388];
    CRntVector<CFilePathStrId> loaded;  // 0x388
    bool requesting;                    // 0x3b0
    u8 pad_0x3b1[7];
    CRntVector<CFilePathStrId> requested;  // 0x3b8
    u8 pad_0x3e0[0x10];
    UnkSubAreaEntry_lee9bfc* current;  // 0x3f0
    u8 pad_0x3f8[0x468];
    UnkSubAreaEntry_lee9bfc* entries;  // 0x860
    u32 count;                         // 0x868

    Iter Begin() const { return Iter{entries}; }
    Iter End() const { return Iter{entries + count}; }
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_lee9bfc, current) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_lee9bfc, entries) == 0x860, "layout");

struct UnkHasKey_lee9bfc {
    const CStrId* key;

    bool operator()(const UnkSubAreaEntry_lee9bfc& entry) const {
        u64 wanted = key->data->Key();
        return entry.id.data->Key() == wanted;
    }
};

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
    auto* self = static_cast<UnkSubAreaMgr_lee9bfc*>(manager);
    if (self->current && self->current->id == *id)
        return;
    fn_7100ee48ec(reinterpret_cast<CSubAreaManager*>(self));

    base::file::UnkFileDevice* device = FileDevice();
    auto found = FindIf_lee9bfc(self->Begin(), self->End(), UnkHasKey_lee9bfc{id});
    if (found == self->End())
        return;

    UnkResPathVec files(0xf);
    fn_7100ee7e74(found.p->files, &files);
    bool any = false;
    for (const CFilePathStrId& path : files) {
        if (FindPath(self->loaded, path) != self->loaded.end())
            continue;
        UnkFileRequestArgs args = {0, 0};
        fn_7100089754(device, &path, false, 9, &args);
        AppendPath(self->requested, path);
        any = true;
    }
    if (any) {
        self->requesting = true;
        base::file::UnkPathRequestArgs args;
        args.field_0x0 = reinterpret_cast<u64>(self);
        args.field_0x8 = reinterpret_cast<u64>(&fn_7100ef1580);
        fn_7100089668(device, args);
        fn_7100089a90(reinterpret_cast<char*>(device));
    }
    files.Free();
}
