// CSubAreaManager's unit (tools/tu_map.py unit 2577): asks the file device and the sound manager to load
// each file-path id of a list, and moves each loaded id from the list to the manager's own array.
// Names and layouts are placeholders.
#include <new>

#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU23.h"
#include "game/operator_new.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;

struct UnkSoundMgr;

// As the callers' headers declare them, but with the result this function reads.
struct UnkFileRequestArgs_e98d4 {
    u64 a;
    u64 b;
};
bool fn_7100089754(base::file::UnkFileDevice* self, const CFilePathStrId* path, u32 a, u32 b,
                   const UnkFileRequestArgs_e98d4* args);
void fn_7100089850(base::file::UnkFileDevice* self, const CFilePathStrId* path, u32 flags);
void fn_7100089894(base::file::UnkFileDevice* self);
void fn_71000898c4(base::file::UnkFileDevice* self);
bool fn_7100107b74(UnkSoundMgr* self, const CFilePathStrId* path);
void fn_7100018450(CRntVector<CFilePathStrId>* vec, u32 capacity);
CFilePathStrId* fn_71000d0dc0(CRntVector<CFilePathStrId>* self, CFilePathStrId* it);

struct UnkPathRequest_e98d4 {
    u8 pad_0x0[0xc8];
    CRntVector<CFilePathStrId> pending;  // 0xc8
};

struct UnkPathOwner_e98d4 {
    u8 pad_0x0[0x388];
    CRntVector<CFilePathStrId> loaded;   // 0x388
    u8 pad_0x3b0[0x8];
    CRntVector<CFilePathStrId> resident;  // 0x3b8
};

// Releases the id at `index` and moves the later ones down.
static inline void EraseId(CRntVector<CFilePathStrId>& ids, u32 index) {
    ids.data[index].~CFilePathStrId();
    for (u32 i = index; i < ids.count - 1; ++i) {
        CFilePathStrId::MoveConstruct(ids.data + i, *(ids.data + i + 1));
        (ids.data + i + 1)->~CFilePathStrId();
    }
    ids.count = ids.count - 1;
}

void fn_7100ee98d4(UnkPathOwner_e98d4* self, UnkPathRequest_e98d4* request) {
    base::file::UnkFileDevice* device = g_unk_7101d4d828;
    if (!device) {
        device = static_cast<base::file::UnkFileDevice*>(AllocateObject(0x1348, 0x3f));
        fn_71000893a8(device);
        g_unk_7101d4d828 = device;
    }
    fn_7100089894(device);
    fn_71000839c0(true);
    CRntVector<CFilePathStrId>& pending = request->pending;
    for (CFilePathStrId* it = pending.data; it != pending.data + pending.count; ) {
        CRntVector<CFilePathStrId>& resident = self->resident;
        CFilePathStrId* found = resident.data;
        u64 left = resident.count;
        CFilePathStrId* resident_end = resident.data + left;
        for (; left != 0 && !(*found == *it); --left)
            ++found;
        bool requested;
        if (found != resident_end) {
            fn_71000d0dc0(&resident, found);
            fn_7100089850(device, it, 0);
            requested = true;
        } else {
            UnkFileRequestArgs_e98d4 args = {0, 0};
            requested = fn_7100089754(device, it, 0, 9, &args);
        }
        bool sound = fn_7100107b74(g_unk_7101d4d820, it);
        fn_71000898c4(device);
        if (requested && sound) {
            fn_7100089850(device, it, 1);
            CRntVector<CFilePathStrId>& loaded = self->loaded;
            u32 n = loaded.count;
            u32 new_capacity = loaded.capacity;
            if (new_capacity <= n && loaded.step != 0)
                new_capacity = (n / loaded.step + 1) * loaded.step;
            if ((s32)n >= (s32)new_capacity)
                for (;;) {
                }
            fn_7100018450(&loaded, new_capacity);
            new (&loaded.data[loaded.count]) CFilePathStrId(*it);
            ++loaded.count;
            u32 count = pending.count;
            for (u32 i = 0; i < count; ++i) {
                if (pending.data[i] == *it) {
                    if (i < pending.count)
                        EraseId(pending, i);
                    break;
                }
            }
            it = pending.data;
        }
    }
    fn_7100083a10();
    fn_7100089894(device);
}
