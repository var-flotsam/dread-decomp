// Unit 2666 Lua binding: finds an object by name (the game manager, else the GUI), reads the colour of one
// of its slots and blends it, over the given time, from that colour to one with the components the script
// gave (non-negative ones) overridden.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSlots.h"
#include "game/UnkTU0.h"
#include "game/UnkTU253.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CStrId;

// Blends the slot registered under `key` from one colour to another over `duration`.
bool fn_71001c2d7c(UnkSlots* self, u64 key, u32 kind, const CColor4F* from, const CColor4F* to, f32 duration,
                   u32 mode);

// The part of the object fn_7100233684 returns that holds the slots.
struct UnkSlotOwner_l0907f0 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;  // 0x138
};

struct UnkSlotObject_l0907f0 {
    u8 pad_0x0[0x50];
    UnkSlotOwner_l0907f0* owner;  // 0x50
};

// The object the game manager knows under a name (its CRC64, with the flags g_unk_71727bebb8).
static inline void* FindByName(UnkGameManager* manager, const char* name) {
    u32 flags_value = g_unk_71727bebb8;
    u64 hash;
    alignas(8) u32 flags;
    hash = StringCrc64(name, __builtin_strlen(name));
    flags = flags_value;
    return fn_7100deba8c(manager, &hash, &flags);
}

// The slot kind a script names: 1 or 2 for two ids of the id table, else 0.
static inline u32 SlotKind(const CStrId& id) {
    GameManagerIdTable();
    u32 kind = id == *reinterpret_cast<const CStrId*>(&GameManagerIdTable().pad_0x0[0xc48]) ? 1 : 0;
    if (id == *reinterpret_cast<const CStrId*>(&GameManagerIdTable().pad_0x0[0xc50]))
        kind = 2;
    return kind;
}

// A component the script gave: negative leaves it as it is.
static inline void Override(f32& component, f32 value) {
    if (value >= 0.0f)
        component = value <= 0.0f ? 0.0f : value;
}

s32 fn_71010907f0(lua_State* L) {
    const char* name;
    const char* slot;
    const char* kind_name;
    f32 from_r = -1.0f;
    f32 from_g = -1.0f;
    f32 from_b = -1.0f;
    f32 from_a = -1.0f;
    f32 to_r = -1.0f;
    f32 to_g = -1.0f;
    f32 to_b = -1.0f;
    f32 to_a = -1.0f;
    f32 duration = 0.0f;
    if (!fn_71010c0270(L, "sssfffffffff", &name, &slot, &kind_name, &from_r, &from_g, &from_b, &from_a, &to_r, &to_g,
                       &to_b, &to_a, &duration))
        return 0;

    void* object = FindByName(g_unk_7101d47310, name);
    if (!object) {
        void* gui = g_unk_7101d47330;
        CStrId id(name, true);
        object = fn_71011986a8(gui, &id);
    }
    if (!object)
        return 0;
    UnkSlotObject_l0907f0* inner =
        reinterpret_cast<UnkSlotObject_l0907f0*>(fn_7100233684(static_cast<UnkStruct_7100233684*>(object)));
    if (!inner)
        return 0;
    UnkSlotOwner_l0907f0* owner = inner->owner;
    if (!owner)
        return 0;

    CStrId kind_id(kind_name, true);
    u32 kind = SlotKind(kind_id);
    CColor4F from(1.0f, 1.0f, 1.0f, 1.0f);
    CColor4F to(1.0f, 1.0f, 1.0f, 1.0f);
    u64 key = StringCrc64(slot, __builtin_strlen(slot));
    fn_71001c2bac(owner->slots, key, kind, &from, 1);
    to = from;
    Override(from.r, from_r);
    Override(from.g, from_g);
    Override(from.b, from_b);
    Override(from.a, from_a);
    Override(to.r, to_r);
    Override(to.g, to_g);
    Override(to.b, to_b);
    Override(to.a, to_a);
    fn_71001c2d7c(owner->slots, key, kind, &from, &to, duration, 1);
    return 0;
}
