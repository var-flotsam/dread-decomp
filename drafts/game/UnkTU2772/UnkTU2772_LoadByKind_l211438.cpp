// nn::atk unit 2772: loads a sound-archive entry by the kind in the top byte of its id, holding the archive's lock.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkLoader.h"
#include "game/UnkTU2772.h"
#include "types.h"

struct UnkAtkLockedArchive {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Lock();    // 0x20
    virtual void Unlock();  // 0x28
};

struct UnkAtkEntryInfo {
    u8 pad_0x0[0x20];
    u8 field_0x20;
};

u32 fn_71012068bc(UnkAtkLockedArchive* archive);
bool fn_7101206d88(UnkAtkLockedArchive* archive, UnkAtkEntryInfo* out);
s32 fn_7101206a60(UnkAtkLockedArchive* archive, u32 id);
u32 fn_7101206a00(UnkAtkLockedArchive* archive, u32 id);
bool fn_710121166c(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg);
bool fn_7101211c20(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg);
bool fn_7101211a64(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg);
bool fn_71012117ac(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg);
bool fn_7101211880(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg, s32 unk);
bool fn_710121224c(UnkAtkLoader* self, void* data, void* heap, void* arg);

bool fn_7101211438(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg) {
    if (!self->archive)
        return false;
    #define A ((UnkAtkLockedArchive*)self->archive)
    bool ok = false;
    if (!fn_71012068bc(A) || !heap || id == 0xffffffff)
        return false;
    A->Lock();
    UnkAtkEntryInfo info;
    if (!fn_7101206d88(A, &info))
        return false;
    switch ((id >> 24) - 1) {
    case 0:
        switch (fn_7101206a60(A, id)) {
        case 1:
            ok = fn_710121166c(self, id, heap, flags, arg);
            break;
        case 2:
            ok = fn_7101211d30(self, fn_7101206a00(A, id), heap, arg, 1) != nullptr;
            break;
        case 3:
            if (info.field_0x20)
                ok = fn_71012117ac(self, id, heap, flags, arg);
            else
                ok = fn_7101211880(self, id, heap, flags, arg, -1);
            break;
        default:
            ok = false;
            break;
        }
        break;
    case 1:
        ok = fn_7101211c20(self, id, heap, flags, arg);
        break;
    case 2:
        ok = fn_7101211a64(self, id, heap, flags, arg);
        break;
    case 3:
        ok = true;
        if (flags & 8) {
            if (!fn_7101211d30(self, fn_71012069f8(self->archive, id), heap, arg, 1))
                ok = false;
        }
        break;
    case 4: {
        void* data = fn_7101211d30(self, fn_71012069f8(self->archive, id), heap, arg, 1);
        ok = data ? fn_710121224c(self, data, heap, arg) : false;
        break;
    }
    default:
        break;
    }
    A->Unlock();
    return ok;
}
