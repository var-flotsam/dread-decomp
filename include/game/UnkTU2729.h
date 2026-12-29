#pragma once

// UnkTU2729: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2729,
// 0x7101192c5c-0x7101196284). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkSpawnDefRef_b52;
struct UnkPowerUpLifeEntry_b52;
struct UnkPowerUpLifeType_b52;
struct UnkActorDefFactory;
struct UnkCache_71011934b0;
struct UnkCounted_71011934b0;
struct UnkGuiDef_b52;
struct UnkKey_71011934b0;
struct alignas(8) UnkSpawnFlags_le0014c {
    u32 bits;

    explicit UnkSpawnFlags_le0014c(u32 bits) : bits(bits) {}
    UnkSpawnFlags_le0014c(const UnkSpawnFlags_le0014c& other) : bits(other.bits) {}
};
UnkGuiDef_b52* fn_7101193e88(UnkActorDefFactory*, const void*);
void fn_7101193cb4(UnkCache_71011934b0* self, UnkCounted_71011934b0* value, UnkKey_71011934b0* const* key);
extern u32 g_unk_7172a0ba48;
// Debug switches: bit 4 checks the sub-area cache before spawning.
extern u32 g_unk_7172a0ba4c;
extern char g_unk_7101cb5270[];  // The factory's vtable (its second base's at +0x60).
UnkSpawnDefRef_b52 fn_71011938bc(UnkActorDefFactory* factory, const base::global::CStrId* type, const base::global::CFilePathStrId* path);
UnkPowerUpLifeEntry_b52* fn_710119438c(UnkActorDefFactory* factory, const char* path, base::global::CStrId* id, const UnkPowerUpLifeType_b52& type, void* arg);
// Creates an entity named `name` from the character class `char_class`.
void* fn_7101193f88(UnkActorDefFactory* factory, const base::global::CRntString* name, void* char_class,
                    const UnkSpawnFlags_le0014c& flags, void* extra);
struct UnkResourceRef_l1757f4;
struct UnkKey_caed8;
UnkResourceRef_l1757f4 fn_71011934b0(UnkActorDefFactory* self, UnkKey_caed8* const* key);
