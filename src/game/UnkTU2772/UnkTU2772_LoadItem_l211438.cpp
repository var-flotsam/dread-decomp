// nn::atk unit 2772: loads the data of a sound-archive item, by the item type in the top byte of its id,
// while the archive is locked. Names and layouts are placeholders.
#include "game/UnkAtkLoader.h"
#include "game/UnkTU2772.h"
#include "types.h"

struct UnkAtkChecked;
struct UnkAtkLoaderVt_b0149;

struct UnkAtkLockedArchive {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Lock();    // 0x20
    virtual void Unlock();  // 0x28
};

struct UnkAtkSoundDetail {
    u8 pad_0x0[0x20];
    u8 field_0x20;
    u8 pad_0x21[7];
};

u32 fn_71012068bc(UnkAtkChecked* obj);
bool fn_7101206d88(UnkAtkArchive* archive, UnkAtkSoundDetail* out);
u32 fn_7101206a60(UnkAtkArchive* archive, u32 id);
u32 fn_7101206a00(UnkAtkArchive* archive, u32 id);
bool fn_710121166c(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg);
bool fn_7101211c20(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg);
bool fn_7101211a64(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg);
bool fn_71012117ac(UnkAtkLoaderVt_b0149* self, u32 id, void* heap, u32 flags, void* arg);
bool fn_7101211880(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg, u32 refs_id);
bool fn_710121224c(UnkAtkLoader* self, void* data, void* heap, void* arg);

bool fn_7101211438(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg) {
    if (!self->archive)
        return false;
    const u32 ready = fn_71012068bc(reinterpret_cast<UnkAtkChecked*>(self->archive));
    if (!heap)
        return false;
    if (id == 0xffffffff || !(ready & 1))
        return false;
    reinterpret_cast<UnkAtkLockedArchive*>(self->archive)->Lock();
    UnkAtkSoundDetail detail;
    if (!fn_7101206d88(self->archive, &detail))
        return false;
    bool loaded = false;
    switch (id >> 24) {
    case 1:
        switch (fn_7101206a60(self->archive, id)) {
        case 1:
            loaded = fn_710121166c(self, id, heap, flags, arg);
            break;
        case 2:
            loaded = fn_7101211d30(self, fn_7101206a00(self->archive, id), heap, arg, 1) != nullptr;
            break;
        case 3:
            if (detail.field_0x20)
                loaded = fn_71012117ac(reinterpret_cast<UnkAtkLoaderVt_b0149*>(self), id, heap, flags, arg);
            else
                loaded = fn_7101211880(self, id, heap, flags, arg, 0xffffffff);
            break;
        }
        break;
    case 2:
        loaded = fn_7101211c20(self, id, heap, flags, arg);
        break;
    case 3:
        loaded = fn_7101211a64(self, id, heap, flags, arg);
        break;
    case 5:
        if (flags & 8) {
            if (!fn_7101211d30(self, fn_71012069f8(self->archive, id), heap, arg, 1))
                break;
        }
        loaded = true;
        break;
    case 6: {
        void* data = fn_7101211d30(self, fn_71012069f8(self->archive, id), heap, arg, 1);
        if (data)
            loaded = fn_710121224c(self, data, heap, arg);
        break;
    }
    }
    reinterpret_cast<UnkAtkLockedArchive*>(self->archive)->Unlock();
    return loaded;
}
