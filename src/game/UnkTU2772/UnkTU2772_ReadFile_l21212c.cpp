// nn::atk unit 2772: opens a stream on an archive file and reads part of it into a buffer, in blocks when a
// block size is given. Returns the size read, or 0 on failure.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkLoader.h"
#include "types.h"

struct UnkAtkStream {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual u64 Read(void* buffer, u64 size, s32* result);  // 0x20
    virtual void vf_0x28();
    virtual void Seek(s64 position, u32 origin);  // 0x30
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual bool CanSeek();  // 0x48
    virtual void vf_0x50();
    virtual bool IsOpened();  // 0x58
};

struct UnkAtkLoaderWork : UnkAtkLoader {
    u8 field_0x10[0x200];
};

UnkAtkStream* fn_7101207098(UnkAtkArchive* archive, u32 file_id, void* work, u64 work_size, void* external, u64 external_size);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
u64 fn_710121212c(UnkAtkLoader* self, u32 file_id, void* dst, u64 size, u32 flag, void* arg) {
    UnkAtkStream* stream =
        fn_7101207098(self->archive, file_id, static_cast<UnkAtkLoaderWork*>(self)->field_0x10, 0x200, nullptr, 0);
    if (!stream || !stream->IsOpened() || !stream->CanSeek())
        return 0;
    stream->Seek(static_cast<s32>(flag), 0);
    const u64 block_size = reinterpret_cast<u64>(arg);
    if (block_size == 0) {
        alignas(8) s32 result = 0;
        stream->Read(dst, size, &result);
        if (result < 0)
            return 0;
    } else {
        u8* target = static_cast<u8*>(dst);
        u64 remaining = size;
        while (remaining != 0) {
            alignas(8) s32 result = 0;
            const u64 read = stream->Read(target, remaining < block_size ? remaining : block_size, &result);
            if (result < 0)
                return 0;
            if (remaining > read)
                target += read;
            remaining = remaining < read ? 0 : remaining - read;
        }
    }
    return size;
}
