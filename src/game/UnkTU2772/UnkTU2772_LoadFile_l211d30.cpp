// nn::atk unit 2772: a sound-archive file's data, loaded into memory from the given heap and registered
// with the loader unless the loader already holds it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkLoader.h"
#include "game/UnkTU2772.h"
#include "types.h"

// The heap a file is loaded into: the size an allocation of `size` bytes takes (vf_0x20), then the
// allocation itself (vf_0x10).
struct UnkAtkHeap_l211d30 {
    virtual void vf_0x0() = 0;
    virtual void vf_0x8() = 0;
    virtual void* Alloc(u64 size) = 0;  // 0x10
    virtual void vf_0x18() = 0;
    virtual u64 AllocSize(u64 size, bool flag) = 0;  // 0x20
};

// A file's entry in the archive: its size (all ones when unknown).
struct UnkAtkFileInfo_l211d30 {
    u32 size;
    u32 field_0x4;
    void* field_0x8;

    UnkAtkFileInfo_l211d30() : size(0xffffffff), field_0x4(0xffffffff), field_0x8(nullptr) {}
};

bool fn_7101207020(UnkAtkArchive* archive, u32 file_id, UnkAtkFileInfo_l211d30* info);
u64 fn_710121212c(UnkAtkLoader* self, u32 file_id, void* dst, u64 size, u32 flag, void* arg);
void fn_7101215460(void* data, u64 size);

// Reads the whole file into a new block of the heap; null when any step fails.
static inline void* LoadFile(UnkAtkLoader* self, u32 file_id, UnkAtkHeap_l211d30* heap, void* arg, bool flag) {
    UnkAtkFileInfo_l211d30 info;
    if (!fn_7101207020(self->archive, file_id, &info))
        return nullptr;
    u32 size = info.size;
    if (size == 0xffffffff || size == 0)
        return nullptr;
    void* data = heap->Alloc(heap->AllocSize(size, flag));
    if (data == nullptr)
        return nullptr;
    // The size is read back as a signed int.
    s32 wanted = size;
    if (fn_710121212c(self, file_id, data, wanted, 0, arg) != static_cast<u64>(wanted))
        return nullptr;
    fn_7101215460(data, size);
    return data;
}

void* fn_7101211d30(UnkAtkLoader* self, u32 file_id, void* heap, void* arg, bool flag) {
    void* found = self->Find(file_id);
    if (found)
        return found;
    void* data = LoadFile(self, file_id, static_cast<UnkAtkHeap_l211d30*>(heap), arg, flag);
    if (data == nullptr)
        return nullptr;
    self->Register(file_id, data);
    return data;
}
