// CGrappleBeamComponent unit (1277): appends a record to the fixed-capacity list (u32 count at +0x8, up to 16
// records of 0x48 bytes from +0xc) and returns a status through a result struct: 2 when full, else 3 when the
// list is now full and 1 when not.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityShinespark.h"
#include "types.h"

struct UnkGrappleRecord_l81cc58 {
    u8 pad_0x0[0x48];
};

struct UnkRecords_l81cc58 {
    u32 count;
    u8 storage[16 * sizeof(UnkGrappleRecord_l81cc58)];

    UnkGrappleRecord_l81cc58* begin() { return reinterpret_cast<UnkGrappleRecord_l81cc58*>(storage); }
    s32 Remaining() const { return 16 - count; }
};

struct UnkGrappleRecordList_l81cc58 {
    void* pad_0x0;
    UnkRecords_l81cc58 records;
};

struct UnkAddResult_l81cc58 {
    u32 status;
    UnkAddResult_l81cc58(const UnkAddResult_l81cc58& other) : status(other.status) {}
    explicit UnkAddResult_l81cc58(u32 s) : status(s) {}
};

UnkAddResult_l81cc58 fn_710081cc58(UnkGrappleRecordList_l81cc58* self) {
    s32 room = 16 - self->records.count;
    if (room > 0) {
        const void* source;  // unset in the original: the copy's source register is never loaded
        fn_7100331c7c(&self->records.begin()[self->records.count], source);
        ++self->records.count;
        UnkAddResult_l81cc58 result(1);
        if (room == 1)
            result.status |= 2;
        return result;
    }
    return UnkAddResult_l81cc58(2);
}
