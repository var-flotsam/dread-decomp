// Unit 2541: builds a temporary 0xd0-byte record from a source's data and reports whether its
// three version fields differ from another record's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/UnkNoArg.h"

char* fn_710006bc44(char* p0);
void fn_710006bc7c(char* p0);
char* fn_710006bf98(char* p0, char* p1);
u16 fn_710006bfac(char* p0);
u8 fn_710006bfc4(char* p0);
u8 fn_710006bfe0(char* p0);

struct UnkRecordSource {
    u8 pad_0x0[8];
    char* field_0x8;
};

struct UnkRecordData {
    u8 bytes[0xd0];
};

struct UnkRecord_ldb18e4 {
    char* field_0x0;

    UnkRecord_ldb18e4() { fn_710006bc44((char*)this); }
    ~UnkRecord_ldb18e4() { fn_710006bc7c((char*)this); }
    char* Handle() { return (char*)this; }
};

bool fn_7100db18e4(UnkNoArg, char* other, UnkRecordSource* source) {
    if (source->field_0x8 == nullptr)
        return true;

    UnkRecord_ldb18e4 record;
    UnkRecordData data = {};
    __builtin_memcpy(&data, source->field_0x8, sizeof(data));
    fn_710006bf98(record.Handle(), (char*)&data);

    if (fn_710006bfe0(other) == fn_710006bfe0(record.Handle())) {
        if (fn_710006bfc4(other) == fn_710006bfc4(record.Handle())) {
            if (fn_710006bfac(other) == fn_710006bfac(record.Handle()))
                return false;
        }
    }
    return true;
}
