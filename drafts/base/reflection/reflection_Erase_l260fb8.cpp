// Unit 346 (base::reflection): erase slot of a reflected fixed array of three 0xc8-byte values:
// the value at the given index is reset to a default-constructed one (fn_7100260fb8).
// Names and layouts are placeholders.
#include "base/reflection.h"
#include "types.h"

void fn_710025b068(char* self);
void fn_710025b7f4(char* self, char* other);

struct UnkFixedValue_l260fb8 {
    char data[0xc8];
};

struct UnkFixedValues_l260fb8 {
    UnkFixedValue_l260fb8 values[3];
};

// The original turns the index into an element pointer and back (index * 0xc8, then an exact
// division by 0xc8); our build folds that round trip away.
void fn_7100260fb8(UnkFixedValues_l260fb8* self, u32* key) {
    UnkFixedValue_l260fb8* it = &self->values[*key];
    u32 index = static_cast<u32>(it - self->values);
    UnkFixedValue_l260fb8 tmp;
    fn_710025b068(tmp.data);
    fn_710025b7f4(self->values[index].data, tmp.data);
    fn_710025ad0c(tmp.data);
}
