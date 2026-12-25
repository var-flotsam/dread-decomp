// base::reflection's unit (tools/tu_map.py): a 32-bit key from a typed value: for a string id, the two
// halves of its hash xored; for an unsigned int, the value itself; else 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;

struct UnkStrIdEntry_ladc858 {
    u8 pad_0x0[0x30];
    u32 hash_low;   // 0x30
    u32 hash_high;  // 0x34
};

struct UnkTypedValue_ladc858 {
    UnkStrIdEntry_ladc858* value;
    const CType* type;  // 0x8
};

u32 fn_7100adc858(UnkTypedValue_ladc858* v) {
    u32 key = 0;
    if (v->type == base::reflection::ValueType<CStrId>()) {
        UnkTypedValue_ladc858* id = fn_710009d50c(v->type, base::reflection::ValueType<CStrId>()) ? v : nullptr;
        key = id->value->hash_low ^ id->value->hash_high;
    }
    if (v->type == base::reflection::ValueType<u32>()) {
        fn_710009d50c(v->type, base::reflection::ValueType<u32>());
        key = *reinterpret_cast<u32*>(v);
    }
    return key;
}
