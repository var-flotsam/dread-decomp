// Unit 2559: collects the entries of a list that carry the current id and whose required and forbidden
// flag bits fit the current flags, then shuffles the collected pointers. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "types.h"

extern "C" int rand(void);

struct UnkFlagEntry {
    u8 pad_0x0[8];
    u32 id;
    u32 required;
    u32 forbidden;
    u32 pad_0x14;
};

struct UnkFlagEntryList {
    UnkFlagEntry* data;
    u32 count;
};

struct UnkCurrentFlags {
    u32 bits;
    u8 pad_0x4[20];
    UnkCurrentFlags() {}
    UnkCurrentFlags(const UnkCurrentFlags&) {}
};

s32 fn_7100e19f84();
UnkCurrentFlags fn_7100e1a27c();
UnkFlagEntry** fn_7100e19e34(base::global::CRntVector<UnkFlagEntry*>* v, u32 index);

static bool Fits(const UnkFlagEntry* e, u32 bits) {
    bool missing = false;
    for (u32 i = 0; i < 20; ++i) {
        u32 m = 1u << i;
        if ((e->required & m) && !(bits & m)) {
            missing = true;
            break;
        }
    }
    for (u32 i = 0; i < 20; ++i) {
        u32 m = 1u << i;
        if (e->forbidden & bits & m)
            return false;
    }
    return !missing;
}

void fn_7100e19b40(UnkFlagEntryList* list, base::global::CRntVector<UnkFlagEntry*>* out) {
    s32 id = fn_7100e19f84();
    UnkCurrentFlags flags = fn_7100e1a27c();
    UnkFlagEntry* e = list->data;
    for (u32 n = list->count; n != 0; --n, ++e) {
        if ((s32)e->id == id && Fits(e, flags.bits))
            out->PushBack(e);
    }
    for (u32 i = 0; i < out->count; ++i) {
        u32 j = (u32)(rand() & 0x7fff) % out->count;
        if (i == j)
            continue;
        UnkFlagEntry** a = fn_7100e19e34(out, i);
        UnkFlagEntry** b = fn_7100e19e34(out, j);
        UnkFlagEntry* t = *a;
        *a = *b;
        *b = t;
    }
}
