// Unit 2559: collects the entries of a list that carry the current danger level and whose required and
// forbidden flags fit the current ones, then shuffles the collected pointers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU2559.h"
#include "types.h"

extern "C" int rand(void);

struct UnkNameEntry_le19b40 {
    void* name;                    // 0x0
    s32 level;                     // 0x8
    TTooltipConditions required;   // 0xc
    TTooltipConditions forbidden;  // 0x10
    f32 weight;                    // 0x14
};

struct UnkNameList_le19b40 {
    UnkNameEntry_le19b40* data;
    u32 count;

    UnkNameEntry_le19b40* begin() { return data; }
    UnkNameEntry_le19b40* end() { return data + count; }
};

s32 fn_7100e19f84();
UnkNameEntry_le19b40*& fn_7100e19e34(base::global::CRntVector<UnkNameEntry_le19b40*>* v, u32 index);

// A random number below `n`.
static inline u32 RandomBelow(u32 n) {
    return (u32)(rand() & 0x7fff) % n;
}

struct UnkNameSource_ovb0262m;
struct UnkLoadName_ovb0262m;

// The caller's own views of the list and its entries are UnkNameSource_ovb0262m and UnkLoadName_ovb0262m.
void fn_7100e19b40(UnkNameSource_ovb0262m* self, base::global::CRntVector<UnkLoadName_ovb0262m*>* names) {
    auto* list = reinterpret_cast<UnkNameList_le19b40*>(self);
    auto* out = reinterpret_cast<base::global::CRntVector<UnkNameEntry_le19b40*>*>(names);
    s32 level = fn_7100e19f84();
    TTooltipConditions flags = fn_7100e1a27c();
    for (UnkNameEntry_le19b40& entry : *list) {
        if (entry.level != level)
            continue;
        bool lacks_required = false;
        for (u32 i = 0; i < 20; ++i) {
            if (entry.required.Test(i) && !flags.Test(i)) {
                lacks_required = true;
                break;
            }
        }
        bool has_forbidden = false;
        for (u32 i = 0; i < 20; ++i) {
            if (entry.forbidden.Test(i) && flags.Test(i)) {
                has_forbidden = true;
                break;
            }
        }
        if (!lacks_required && !has_forbidden)
            out->PushBack(&entry);
    }
    for (u32 i = 0; i < out->count; ++i) {
        u32 j = RandomBelow(out->count);
        if (i != j) {
            UnkNameEntry_le19b40*& a = fn_7100e19e34(out, i);
            UnkNameEntry_le19b40*& b = fn_7100e19e34(out, j);
            UnkNameEntry_le19b40* t = a;
            a = b;
            b = t;
        }
    }
}
