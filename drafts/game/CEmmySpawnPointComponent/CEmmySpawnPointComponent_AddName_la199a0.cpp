// Unit 1529 (CEmmySpawnPointComponent hint): appends a string id taken from a value holder to the
// component's names and returns a fixed status. Names and layouts are placeholders.

#include "base/UnkCloneRecords.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkNameInfo_a199a0 {
    u8 pad_0x0[0x18];
    u64 size;
};

struct UnkNameHolder_a199a0 {
    base::global::CStrId id;  // 0x0
    UnkNameInfo_a199a0* info;  // 0x8
    u8 pad_0x10[4];
    u32 kind;  // 0x14
};

struct UnkNamesTarget_a199a0 {
    u8 pad_0x0[0x3b8];
    base::UnkStrIdVec names;
};

struct UnkNamesCarrier_a199a0 {
    u8 pad_0x0[8];
    UnkNamesTarget_a199a0* target;
};

struct UnkStatus_a199a0 {
    u64 field_0x0;
    u64 field_0x8;
    u32 code;
    u32 flag;
};

UnkStatus_a199a0 fn_7100a199a0(void* unused, UnkNamesCarrier_a199a0* carrier, UnkNameHolder_a199a0* const* arg) {
    UnkNameHolder_a199a0* holder = *arg;
    base::UnkStrIdVec& names = carrier->target->names;
    const base::global::CStrId* id;
    if (!holder->info)
        id = nullptr;
    else if (holder->kind == 1 || holder->info->size >= 9)
        id = &holder->id;
    else
        id = reinterpret_cast<const base::global::CStrId*>(holder);
    names.PushBack(*id);
    return {0, 0, 2, 1};
}
