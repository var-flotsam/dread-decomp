#pragma once

// The movie library's buffer (movie::Buffer, 0x40 bytes), whose members are all out of line in the
// library; the movie stream units hold arrays of them. Only what the hand-written sources call is
// declared.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "types.h"

namespace movie {
class Buffer {
public:
    Buffer();
    explicit Buffer(u64 size);
    Buffer(void* data, u64 size);
    Buffer(const Buffer& other);
    ~Buffer();
    void SetRange(s32 offset, s32 size);
    void SetNvnDev(void* device);
    void SetNvnSync(void* sync);
    void SetDataAndCapacity(void* data, u64 capacity);
    void SetInt32Data(s32 value);
    void SetUint32Data(u32 value);
    void SetInt64Data(s64 value);
    u32 GetUint32Data() const;
    s64 GetInt64Data() const;
    u8* Base() const;
    s32 Size() const;
    s32 Offset() const;
    u64 Capacity() const;

private:
    u8 storage[0x40];
};
}  // namespace movie
