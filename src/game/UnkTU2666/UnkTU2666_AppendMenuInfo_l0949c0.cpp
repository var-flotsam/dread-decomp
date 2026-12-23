// Unit 2666 (lua bindings): msemenu_ingame.AppendMenuInfo, which reads the tunable menu from Lua, walks
// its table of value arrays and hands the table to the tunable manager. Names and layouts are placeholders.
#include "base/tunable/CTunableManager.h"
#include "game/UnkTU2677.h"
#include "game/UnkTunableMenuTable.h"
#include "game/lua_lib.h"
#include "types.h"

struct UnkTunableMenuItem_b0105;

void fn_7100ade6e8(UnkTunableMenuItem_b0105* self);
void fn_7100ade944(UnkTunableMenuItem_b0105* self);
void fn_71001336c4(UnkTunableMenuValues* values);
void fn_710013d6bc(base::tunable::CTunableManager* self, UnkTunableMenuTable* table);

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
    UnkTunableMenuTable table = fn_7100ade544(reinterpret_cast<UnkTunableMenuHelper_b0105*>(&menu));
    for (UnkTunableMenuValues& values : table)
        fn_71001336c4(&values);
    fn_710013d6bc(base::tunable::TunableManager(), &table);
    return 0;
}
