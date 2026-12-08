// Unit 2666 (lua bindings): msemenu_ingame.AppendMenuInfo, which reads the tunable menu from Lua, walks
// its table of value arrays and hands the table to the tunable manager. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/tunable/CTunable.h"
#include "base/tunable/CTunableManager.h"
#include "game/UnkTU2677.h"
#include "game/lua_lib.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkTunableMenuItem_b0105;
struct UnkTunableMenuHelper_b0105;

// A tunable value (0x160 bytes), destroyed by fn_7100133be4.
struct UnkMenuValue_l0949c0 {
    u8 data[0x160];
    ~UnkMenuValue_l0949c0() { fn_7100133be4(reinterpret_cast<UnkIdsString_133be4*>(this)); }
};

using UnkMenuValues_l0949c0 = CRntVector<UnkMenuValue_l0949c0>;

// A position in the table: kind 2 points at a key and its values, kind 1 holds a pair of its own.
struct UnkMenuIter_l0949c0 {
    union {
        struct {
            CStrId* key;
            UnkMenuValues_l0949c0* values;
        } at;
        struct {
            CStrId key;
            UnkMenuValues_l0949c0 values;
        } own;
    };
    u32 kind;

    ~UnkMenuIter_l0949c0() {
        switch (kind) {
        case 1:
            own.values.Free();
            own.key.Reset();
            [[fallthrough]];
        case 2:
            kind = 0;
        }
    }
    bool operator!=(const UnkMenuIter_l0949c0& o) const { return at.key != o.at.key; }
    UnkMenuValues_l0949c0& operator*() { return kind == 2 ? *at.values : own.values; }
    UnkMenuIter_l0949c0& operator++() {
        ++at.key;
        ++at.values;
        return *this;
    }
};
static_assert(sizeof(UnkMenuIter_l0949c0) == 0x38, "UnkMenuIter_l0949c0 layout");

struct UnkMenuTable_l0949c0;
UnkMenuIter_l0949c0 fn_71001336dc(UnkMenuTable_l0949c0* self);
UnkMenuIter_l0949c0 fn_71001336f0(UnkMenuTable_l0949c0* self);
struct UnkRecordArrays_l097ab8;
void fn_7101097ab8(UnkRecordArrays_l097ab8* self);

// The menu's table: value arrays and their keys, side by side.
struct UnkMenuTable_l0949c0 {
    UnkMenuValues_l0949c0* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u64 field_0x18;
    base::IAllocator* allocator;

    ~UnkMenuTable_l0949c0() {
        fn_7101097ab8(reinterpret_cast<UnkRecordArrays_l097ab8*>(this));
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }
    UnkMenuIter_l0949c0 begin() { return fn_71001336dc(this); }
    UnkMenuIter_l0949c0 end() { return fn_71001336f0(this); }
};

void fn_7100ade6e8(UnkTunableMenuItem_b0105* self);
void fn_7100ade944(UnkTunableMenuItem_b0105* self);
UnkMenuTable_l0949c0 fn_7100ade544(UnkTunableMenuHelper_b0105* self);
void fn_71001336c4(UnkMenuValues_l0949c0* values);
void fn_710013d6bc(base::tunable::CTunableManager* self, UnkMenuTable_l0949c0* table);

// The menu read from Lua (0x58 bytes).
struct UnkMenu_l0949c0 {
    u8 data[0x58];
    UnkMenu_l0949c0() { fn_7100ade6e8(reinterpret_cast<UnkTunableMenuItem_b0105*>(this)); }
    ~UnkMenu_l0949c0() { fn_7100ade944(reinterpret_cast<UnkTunableMenuItem_b0105*>(this)); }
};

int fn_71010949c0(lua_State* L) {
    if (!fn_71010c0bb0(L, "msemenu_ingame.AppendMenuInfo"))
        return 0;
    UnkMenu_l0949c0 menu;
    if (!fn_7100fbc4e0(L, &menu))
        return 0;
    char name[0x100];
    if (!fn_71010c0d80(L, 1, name, sizeof(name), nullptr, nullptr))
        return 0;
    UnkMenuTable_l0949c0 table = fn_7100ade544(reinterpret_cast<UnkTunableMenuHelper_b0105*>(&menu));
    for (UnkMenuValues_l0949c0& values : table)
        fn_71001336c4(&values);
    fn_710013d6bc(base::tunable::TunableManager(), &table);
    return 0;
}
