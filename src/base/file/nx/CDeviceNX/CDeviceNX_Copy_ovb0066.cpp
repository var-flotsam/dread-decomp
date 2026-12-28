// base::file::nx::CDeviceNX's unit (tools/tu_map.py unit 38): copying a file: it is read into a buffer
// (fn_710002ed98, 8-byte aligned, flags 0x16) and written out under the destination path by
// fn_710002eec8, then the buffer is deleted. Kept apart from fn_710002ed98's file so its unused
// argument is still passed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/HeapBuffer.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CRntString.h"
#include "types.h"

using base::global::CRntString;

s32 fn_710002ecdc(void* table, CRntString* path, void* dest, bool commit) {
    base::HeapBuffer* buffer = nullptr;
    s32 ret = fn_710002ed98(table, path, &buffer, 0, nullptr, 8, 0x16);
    if (ret == 0) {
        base::HeapBuffer* held = buffer;
        void* data = held->Contents();
        u64 size = held->Size();
        ret = fn_710002eec8(table, dest, data, size, commit, true);
        if (held) {
            delete held;
            buffer = nullptr;
        }
    }
    return ret;
}
