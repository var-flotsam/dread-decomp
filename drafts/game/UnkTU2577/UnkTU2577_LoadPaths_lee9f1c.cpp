// CSubAreaManager's unit (tools/tu_map.py unit 2577): fn_7100ee9f1c loads the file paths of another list through
// the file device, skipping the cutscene ones: each is requested (or, when the manager already waits for it,
// taken off its pending list and handed over), told to the sound manager and, when both took it, moved to the
// manager's loaded list. Names and layouts are placeholders.
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/UnkResPathVec.h"
#include "game/UnkTU23.h"
#include "game/operator_new.h"
#include "types.h"
#include <algorithm>

using base::global::CFilePathStrId;
using base::global::CRntVector;

struct UnkSoundMgr;

void fn_7100089894(base::file::UnkFileDevice* self);
void fn_71000898c4(base::file::UnkFileDevice* self);
void fn_7100089850(base::file::UnkFileDevice* self, const CFilePathStrId* path, u32 flags);
bool fn_7100089754(base::file::UnkFileDevice* self, const CFilePathStrId* path, u32 a, u32 b,
                   const base::file::UnkPathRequestArgs* args);
bool fn_7100107b74(UnkSoundMgr* self, const CFilePathStrId* path);
CFilePathStrId* fn_71000d0dc0(CRntVector<CFilePathStrId>* self, CFilePathStrId* it);

struct UnkPathOwner_lee9f1c {
    u8 pad_0x0[0x388];
    CRntVector<CFilePathStrId> loaded;   // 0x388
    bool field_0x3b0;
    u8 pad_0x3b1[7];
    CRntVector<CFilePathStrId> pending;  // 0x3b8
};
static_assert(__builtin_offsetof(UnkPathOwner_lee9f1c, loaded) == 0x388, "layout");
static_assert(__builtin_offsetof(UnkPathOwner_lee9f1c, pending) == 0x3b8, "layout");

struct UnkPathSource_lee9f1c {
    u8 pad_0x0[0xc8];
    CRntVector<CFilePathStrId> paths;  // 0xc8
};
static_assert(__builtin_offsetof(UnkPathSource_lee9f1c, paths) == 0xc8, "layout");

// Appends an id: grows by the step like CRntVector::PushBack (out of line), stores the id bitwise, then
// retains it.
static inline void PushPath(CRntVector<CFilePathStrId>& v, const CFilePathStrId& id) {
    u32 n = v.count;
    u32 c = v.capacity;
    if (c <= n && v.step != 0)
        c = (n / v.step + 1) * v.step;
    if ((s32)n >= (s32)c)
        for (;;) {
        }
    fn_7100018450(&v, c);
    CFilePathStrId* slot = &v.data[v.count];
    base::global::StringPoolEntry* d = id.data;
    __builtin_memcpy(slot, &d, 8);
    if (&g_file_path_pool->empty != d)
        ++d->ref_count;
    ++v.count;
}

// Releases the id at `index` and moves the later ones down.
static inline void EraseId(CRntVector<CFilePathStrId>& ids, u32 index) {
    if (index < ids.count) {
        ids.data[index].~CFilePathStrId();
        for (u32 i = index; i < ids.count - 1; ++i) {
            CFilePathStrId::MoveConstruct(ids.data + i, ids.data[i + 1]);
            ids.data[i + 1].~CFilePathStrId();
        }
        ids.count = ids.count - 1;
    }
}

void fn_7100ee9f1c(UnkPathOwner_lee9f1c* self, UnkPathSource_lee9f1c* source) {
    base::file::UnkFileDevice* device = g_unk_7101d4d828;
    if (!device) {
        device = static_cast<base::file::UnkFileDevice*>(AllocateObject(0x1348, 0x3f));
        fn_71000893a8(device);
        g_unk_7101d4d828 = device;
    }
    fn_7100089894(device);
    fn_71000839c0(true);
    if (source->paths.count != 0) {
        CFilePathStrId* it = source->paths.data;
        do {
            ++it->data->reads;
            if (it->data != &g_file_path_pool->empty && CRntString_Contains(&it->data->string, "cutscene")) {
                ++it;
                continue;
            }
            bool requested;
            u32 pending_count = self->pending.count;
            CFilePathStrId* first = self->pending.data;
            CFilePathStrId* end = first + pending_count;
            CFilePathStrId* found = std::find(first, end, *it);
            if (found != end) {
                fn_71000d0dc0(&self->pending, found);
                fn_7100089850(device, it, 0);
                requested = true;
            } else {
                base::file::UnkPathRequestArgs args = {0, 0};
                requested = fn_7100089754(device, it, 0, 9, &args);
            }
            bool heard = fn_7100107b74(g_unk_7101d4d820, it);
            if (requested && heard) {
                PushPath(self->loaded, *it);
                for (u32 i = 0; i < source->paths.count; ++i) {
                    if (source->paths.data[i] == *it) {
                        EraseId(source->paths, i);
                        break;
                    }
                }
                it = source->paths.data;
            }
            fn_71000898c4(device);
        } while (it != source->paths.data + source->paths.count);
    }
    fn_7100083a10();
}
