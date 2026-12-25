// Unit 1719 (GUI::CSlotOptionsComposition): asks the main menu whether a save slot is empty (true also
// when there is no main menu; slots past the third fall back to the first).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "game/UnkEntryData_b0235.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

// A slot's entry, copied out of line (fn_7100afa4c0); only its name needs destroying.
struct UnkSlotEntryCopy_lb7c598 {
    alignas(8) u8 storage[sizeof(UnkEntryData_b0235)];

    explicit UnkSlotEntryCopy_lb7c598(const UnkEntryData_b0235* other) { fn_7100afa4c0(Data(), other); }
    ~UnkSlotEntryCopy_lb7c598() { Data()->name.~CRntString(); }
    UnkEntryData_b0235* Data() { return reinterpret_cast<UnkEntryData_b0235*>(storage); }
    bool IsUsed() { return Data()->bytes[0] != 0; }
};

// A slot is four 0x50-byte records; the slot's entry starts at the second.
struct UnkSlotRecord_lb7c598 {
    u8 bytes[0x50];
};

struct UnkMainMenu_lb7c598 {
    u8 pad_0x0[0xb0];
    UnkSlotRecord_lb7c598 records[3 * 4];  // 0xb0

    const UnkEntryData_b0235* Entry(u32 slot) {
        return reinterpret_cast<const UnkEntryData_b0235*>(&records[slot < 3 ? static_cast<u64>(slot) * 4 + 1 : 1]);
    }
};

struct UnkSlotOptions_A5_b69;

bool fn_7100b7c598(UnkSlotOptions_A5_b69* self, u32 slot) {
    auto* menu = reinterpret_cast<UnkMainMenu_lb7c598*>(fn_7100deab70(g_unk_7101d47310, base::global::CRntString("MAINMENU")));
    if (!menu)
        return true;
    UnkSlotEntryCopy_lb7c598 entry(menu->Entry(static_cast<s8>(slot)));
    return !entry.IsUsed();
}
