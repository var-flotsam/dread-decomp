// GUI::CSlotInfoComposition's unit (tools/tu_map.py unit 1718): shows a save slot's summary: the time played,
// the item percentage, the difficulty, the missiles, the power bombs, the life and its energy tanks.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#define _GNU_SOURCE  // libc++'s streams use musl's locale functions, declared only with it
#include <iomanip>
#include <sstream>
#include <string>

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CLabel.h"
#include "game/UnkEntryData_b0235.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiSprite.h"
#include "game/UnkRewardsLabel.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// What a save slot's entry holds before the profile's name.
struct UnkSlotSummary_lb79ef8 {
    bool used;
    f32 life;                 // 0x4
    f32 max_life;             // 0x8
    u8 pad_0xc[0x4];
    f32 play_time;            // 0x10: in seconds
    u8 pad_0x14[0x4];
    bool federation_symbol;   // 0x18
    u8 pad_0x19[0x13];
    u32 difficulty;           // 0x2c
    u8 pad_0x30[0x18];
    s32 item_percent;         // 0x48
    u8 pad_0x4c[0x8];
    f32 missiles;             // 0x54
    f32 max_missiles;         // 0x58
    f32 bombs;                // 0x5c
    f32 max_bombs;            // 0x60
    f32 bombs_known;          // 0x64: above 0 once the power bombs can be used
    bool extra_tank;          // 0x68
    bool extra_missiles;      // 0x69
    u8 pad_0x6a[0x16];
};
static_assert(sizeof(UnkSlotSummary_lb79ef8) == __builtin_offsetof(UnkEntryData_b0235, name), "entry layout");

// A slot's entry, copied out of line (fn_7100afa4c0); only its name needs destroying.
struct UnkSlotEntryCopy_lb79ef8 {
    alignas(8) u8 storage[sizeof(UnkEntryData_b0235)];

    explicit UnkSlotEntryCopy_lb79ef8(const UnkEntryData_b0235* other) { fn_7100afa4c0(Data(), other); }
    UnkSlotEntryCopy_lb79ef8(const UnkSlotEntryCopy_lb79ef8& other) {
        fn_7100afa4c0(Data(), reinterpret_cast<const UnkEntryData_b0235*>(other.storage));
    }
    ~UnkSlotEntryCopy_lb79ef8() { Data()->name.~CRntString(); }
    UnkEntryData_b0235* Data() { return reinterpret_cast<UnkEntryData_b0235*>(storage); }
    const UnkSlotSummary_lb79ef8& Summary() const { return reinterpret_cast<const UnkSlotSummary_lb79ef8&>(storage); }
};

// A slot is four 0x50-byte records; the slot's entry starts at the second.
struct UnkSlotRecord_lb79ef8 {
    u8 bytes[0x50];
};

struct UnkMainMenu_lb79ef8 {
    u8 pad_0x0[0xb0];
    UnkSlotRecord_lb79ef8 records[3 * 4];  // 0xb0

    const UnkEntryData_b0235* Entry(u32 slot) {
        return reinterpret_cast<const UnkEntryData_b0235*>(&records[slot < 3 ? static_cast<u64>(slot) * 4 + 1 : 1]);
    }
};

struct UnkSlotInfoComposition_lb79ef8 : UnkGuiDisplayObjectContainer {
    u8 pad_0x198[0x230 - 0x198];
    s32 slot;  // 0x230
};
static_assert(__builtin_offsetof(UnkSlotInfoComposition_lb79ef8, slot) == 0x230, "UnkSlotInfoComposition_lb79ef8 layout");

struct UnkTankLink_lb79ef8 {
    UnkGuiDisplayObject* child;
    UnkTankLink_lb79ef8* next;
};

struct UnkTanks_lb79ef8 : UnkGuiDisplayObjectContainer {
    u8 pad_0x198[0x1c8 - 0x198];
    s32 child_count;                // 0x1c8
    UnkTankLink_lb79ef8* children;  // 0x1d0

    s32 ChildCount() const { return child_count; }
    UnkGuiDisplayObject* Child(s32 index) const {
        UnkTankLink_lb79ef8* link = children;
        for (s32 i = 0; i < index; ++i)
            link = link->next;
        return link->child;
    }
};
static_assert(__builtin_offsetof(UnkTanks_lb79ef8, children) == 0x1d0, "UnkTanks_lb79ef8 layout");

// An empty string, built out of line.
struct UnkText_lb79ef8 {
    u64 storage[sizeof(CRntString) / sizeof(u64)];

    UnkText_lb79ef8() { fn_710007e6c4(this); }
    ~UnkText_lb79ef8() { reinterpret_cast<CRntString*>(this)->~CRntString(); }
    void Append(s32 value) { fn_710007f634(this, value); }
    void Append(const char* str) { CRntString_AppendCString(this, str); }
    const char* Text() const {
        const char* data = reinterpret_cast<const CRntString*>(this)->data;
        return data ? data : g_empty_text;
    }
};

// The child of `parent` with the given name if its class derives from the one `GetClass` returns, else null.
template <const base::reflection::CClass* (*GetClass)()>
static inline UnkGuiDisplayObject* CastTo(UnkGuiDisplayObject* object) {
    if (!object)
        return nullptr;
    const base::reflection::CClass* type = object->GetClass();
    return fn_710009d50c(type, GetClass()) ? object : nullptr;
}

static inline UnkGuiLabel* FindLabel(UnkGuiDisplayObjectContainer* parent, const char* name) {
    return static_cast<UnkGuiLabel*>(CastTo<fn_71011e8dfc>(fn_71011d94d4(parent, CStrId(name, true))));
}

static inline UnkGuiSprite* FindSprite(UnkGuiDisplayObjectContainer* parent, const char* name) {
    return static_cast<UnkGuiSprite*>(CastTo<fn_71011f6890>(fn_71011d94d4(parent, CStrId(name, true))));
}

static inline void SetText(UnkGuiLabel* label, const CStrId& text) {
    fn_71011ecfbc(label, reinterpret_cast<const char32_t*>(&text));
}

static inline void PlayFrame(UnkGuiDisplayObject* object, const char* name, bool b) {
    void** vtable = *reinterpret_cast<void***>(object);
    reinterpret_cast<void (*)(UnkGuiDisplayObject*, const char*, bool)>(vtable[0x1e8 / 8])(object, name, b);
}

static inline f32 Max(f32 a, f32 b) {
    return a < b ? b : a;
}
static inline s32 Max(s32 a, s32 b) {
    return a < b ? b : a;
}

static inline bool HasExtraMissiles(UnkSlotEntryCopy_lb79ef8 entry) {
    return entry.Summary().extra_missiles;
}
static inline bool HasExtraTank(UnkSlotEntryCopy_lb79ef8 entry) {
    return entry.Summary().extra_tank;
}

static constexpr f32 kEpsilon_lb79ef8 = 1.1920929e-07f;

void fn_7100b79ef8(UnkSlotInfoComposition_lb79ef8* self) {
    if (self->slot < 0 || !fn_71011cde14(self)->field_0x3c) {
        fn_71011d9050(self);
        return;
    }

    if (auto* menu = reinterpret_cast<UnkMainMenu_lb79ef8*>(fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU")))) {
        fn_7100df9728(g_unk_7101d47310);
        UnkSlotEntryCopy_lb79ef8 entry(menu->Entry(static_cast<s8>(self->slot)));
        const UnkSlotSummary_lb79ef8& summary = entry.Summary();

        if (UnkGuiLabel* label = FindLabel(self, "TimeLabel")) {
            s32 total = static_cast<s32>(summary.play_time);
            s32 hours = total / 3600;
            s32 minutes = total % 3600 / 60;
            s32 seconds = total % 3600 % 60;
            if (total > 999 * 3600 + 59 * 60 + 59) {
                hours = 999;
                minutes = 59;
                seconds = 59;
            }
            std::stringstream stream;
            stream << std::setfill('0') << std::setw(2) << hours << ':' << std::setfill('0') << std::setw(2) << minutes
                   << ':' << std::setfill('0') << std::setw(2) << seconds;
            SetText(label, CStrId(stream.str().c_str(), true));
        }

        if (UnkGuiLabel* label = FindLabel(self, "PercentLabel")) {
            UnkText_lb79ef8 text;
            text.Append(summary.item_percent);
            text.Append("%");
            ShowText(label, text.Text());
        }

        if (UnkGuiLabel* label = FindLabel(self, "DifficultyLabel")) {
            fn_71011cdce8(label, true);
            switch (summary.difficulty) {
            case 0:
                ShowText(label, "#APP_GAMEMODE_NORMAL");
                break;
            case 1:
                ShowText(label, "#APP_GAMEMODE_HARD");
                break;
            case 2:
                ShowText(label, "#APP_GAMEMODE_EXPERT");
                break;
            case 3:
                ShowText(label, "#APP_GAMEMODE_EASY");
                break;
            }
        }

        if (UnkGuiSprite* symbol = FindSprite(self, "FederationSymbol"))
            fn_71011cdce8(symbol, summary.federation_symbol);

        if (UnkGuiLabel* label = FindLabel(self, "MissileLabel")) {
            f32 missiles = Max(summary.missiles, 0.0f);
            f32 max_missiles = Max(summary.max_missiles, 0.0f);
            if (max_missiles <= kEpsilon_lb79ef8) {
                max_missiles = summary.difficulty == 3 ? 30.0f : 15.0f;
                missiles = max_missiles;
            }
            if (HasExtraMissiles(entry)) {
                missiles += 10.0f;
                max_missiles += 10.0f;
            }
            UnkText_lb79ef8 text;
            text.Append(static_cast<s32>(missiles));
            text.Append("/");
            text.Append(static_cast<s32>(max_missiles));
            ShowText(label, text.Text());
        }

        if (UnkGuiLabel* label = FindLabel(self, "BombLabel")) {
            if (summary.max_bombs > 0.0f) {
                UnkText_lb79ef8 text;
                text.Append(static_cast<s32>(Max(summary.bombs, 0.0f)));
                text.Append("/");
                text.Append(static_cast<s32>(Max(summary.max_bombs, 0.0f)));
                if (UnkGuiSprite* icon = FindSprite(self, "BombIcon")) {
                    fn_71011cdce8(icon, true);
                    CStrId known("CZDR-RWK/PBICON", true);
                    CStrId unknown("CZDR-RWK/PBICON_UNKNOWN", true);
                    fn_71011f8bdc(icon, summary.bombs_known > 0.0f ? known : unknown);
                }
                fn_71011cdce8(label, true);
                ShowText(label, text.Text());
            } else {
                fn_71011cdce8(label, false);
                if (UnkGuiSprite* icon = FindSprite(self, "BombIcon"))
                    fn_71011cdce8(icon, false);
            }
        }

        const bool extra_tank = HasExtraTank(entry);
        f32 life = summary.life;
        f32 max_life = summary.max_life;
        if (max_life <= kEpsilon_lb79ef8) {
            max_life = 99.0f;
            life = 99.0f;
        }
        if (extra_tank) {
            max_life += 100.0f;
            life += 100.0f;
        }
        const s32 full_tanks = Max(static_cast<s32>(life / 100.0f), 0);
        const s32 tanks = Max(static_cast<s32>(max_life / 100.0f), 0);

        if (UnkGuiLabel* label = FindLabel(self, "LifeLabel")) {
            UnkText_lb79ef8 text;
            s32 rest = static_cast<s32>(life);
            if (full_tanks > 0)
                rest %= full_tanks * 100;
            text.Append(rest != 0 ? rest : 1);
            ShowText(label, text.Text());
        }

        if (auto* list = static_cast<UnkTanks_lb79ef8*>(
                CastTo<fn_71011d7b84>(fn_71011d94d4(self, CStrId("EnergyTanksComposition", true))))) {
            fn_71011cdc30(list, true);
            const s32 count = list->ChildCount();
            for (s32 i = 0; i < count; ++i) {
                UnkGuiDisplayObject* tank = list->Child(i);
                if (i < full_tanks) {
                    fn_71011cdc30(tank, true);
                    PlayFrame(tank, "Full", false);
                } else if (i < tanks) {
                    fn_71011cdc30(tank, true);
                    PlayFrame(tank, "Empty", false);
                } else {
                    fn_71011cdc30(tank, false);
                }
            }
        }
    }

    fn_71011cdc30(self, true);
    fn_71011d9050(self);
}
