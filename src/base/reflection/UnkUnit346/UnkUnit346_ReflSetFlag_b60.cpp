// Unit 346 (base::reflection): a reflected function's invoker (fn_71002609ac, set up by
// fn_71002592d0 in src/reflection/function_inits_00.cpp) that sets the bool at +0x78 of the
// object at +8 and answers the empty status {0, 0, 2, 1}.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkFlagged_b60 {
    u8 pad_0x0[0x78];
    bool field_0x78;
};

UnkReflValue fn_71002609ac(void*, char* obj) {
    static_cast<UnkFlagged_b60*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr)->field_0x78 = true;
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}

// fn_7100260a40: removes the 0x60-byte record keyed by the argument from the parallel arrays at
// +8 of the object at 8 (records at +8, u64 keys at +0x10, count at +0x18) through the out-of-line
// fn_71002613ac, and answers whether it was there as a reflected bool.
struct UnkRecord60_b60 {
    u8 data[0x60];
};

struct UnkKeyedRecords_b60 {
    UnkRecord60_b60* values;
    u64* keys;
    u32 count;

    UnkRecord60_b60* Find(const u64& id) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == id)
                return &values[i];
        return values + count;
    }
    UnkRecord60_b60* FindByIndex(const u64& id) {
        u32 n = count;
        u32 i = 0;
        for (u64 j = 0; j < n; ++j)
            if (keys[j] == id) {
                i = j;
                return &values[i];
            }
        return &values[n];
    }
};

struct UnkRecordOwner_b60 {
    u8 pad_0x0[0x8];
    UnkKeyedRecords_b60 field_0x8;
};

void* fn_71002613ac(UnkKeyedRecords_b60* records, UnkRecord60_b60* record);

static inline void* ArgPtr_b60(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_7100260a40(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkReflValue* a = args->values;
    auto* target = static_cast<UnkRecordOwner_b60*>(static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr);
    const u64* id = static_cast<const u64*>(ArgPtr_b60(a));
    auto* records = &target->field_0x8;
    UnkRecord60_b60* it = records->Find(*id);
    UnkRecord60_b60* end = records->values + records->count;
    if (records->count != 0) {
        UnkRecord60_b60* p = records->FindByIndex(*id);
        if (p != end)
            fn_71002613ac(records, p);
    }
    bool found = it != end;
    const base::reflection::CType* type = base::reflection::ValueType<bool>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &found, false);
    return r;
}
