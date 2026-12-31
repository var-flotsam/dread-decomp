// The 64-bit string hash behind CStrId and CName: a table-driven, reflected CRC-64 with an
// all-ones initial value and no final xor, unrolled by 8 and then by 4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "game/UnkStartPoint.h"
#include "game/UnkTU57.h"
#include "game/UnkUnit2Statics.h"
#include "types.h"

extern const u64 g_unk_7101646d68[/* 256; unsized: x86-64 would assume 16-byte alignment */];  // the CRC table (reached through the GOT)

#define CRC64_STEP(i) crc = g_unk_7101646d68[(crc ^ (u8)str[i]) & 0xff] ^ (crc >> 8)

u64 StringCrc64(const char* str, u64 length) {
    u64 crc = ~0ull;
    while (length > 8) {
        CRC64_STEP(0);
        CRC64_STEP(1);
        CRC64_STEP(2);
        CRC64_STEP(3);
        CRC64_STEP(4);
        CRC64_STEP(5);
        CRC64_STEP(6);
        CRC64_STEP(7);
        str += 8;
        length -= 8;
    }
    while (length > 4) {
        CRC64_STEP(0);
        CRC64_STEP(1);
        CRC64_STEP(2);
        CRC64_STEP(3);
        str += 4;
        length -= 4;
    }
    while (length) {
        CRC64_STEP(0);
        ++str;
        --length;
    }
    return crc;
}

// The unit's static initialiser (fn_7100001760): the header (6, the "binaries" and "sources" ids),
// two limits of -1 and a flag, and the start record (game/UnkStartPoint.h). The compiler merged the
// statics into one block (game/UnkUnit2Statics.h).
void fn_7100001760() {
    using base::global::CRntString;
    using base::global::CStrId;
    UnkUnit2Statics& s = g_unk_7101d47388;
    s.header = 6;
    new (&s.binaries) CStrId("binaries", true);
    fn_7100000250(CStrId_Destroy, &s.binaries, g_unk_7101a19000);
    new (&s.sources) CStrId("sources", true);
    fn_7100000250(CStrId_Destroy, &s.sources, g_unk_7101a19000);
    s.start.field_0x0 = 0;
    s.limits[0] = -1.0f;
    s.limits[1] = -1.0f;
    s.field_0x30 = true;
    s.start.field_0x4 = true;
    fn_710007e6c4(&s.start.field_0x8);
    fn_710007e6c4(&s.start.field_0x38);
    new (&s.start.character) CRntString("samus");
    new (&s.start.start_point) CRntString("StartPoint0");
    fn_710007e6c4(&s.start.field_0xc8);
    fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_7100000584), &s.start, g_unk_7101a19000);
}
