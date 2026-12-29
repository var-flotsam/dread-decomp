// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CDropterDiveAttack.h"
#include "game/UnkDropterDive_ovb0132.h"
#include "game/UnkRefObj.h"
#include "reflected/CAttack.h"
#include "types.h"

void fn_71004eac4c(char* self, const char* other) {
    auto* attack = reinterpret_cast<CAttack*>(self);
    auto* source = reinterpret_cast<const CAttack*>(other);
    auto* dive = reinterpret_cast<UnkDropterDive_ovb0132*>(self);
    auto* source_dive = reinterpret_cast<const UnkDropterDive_ovb0132*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&attack->owner, &source->owner, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a42548[2];
    __builtin_memcpy(self + 0x28, other + 0x28, 12);
    dive->point[0] = source_dive->point[0];
    dive->point[1] = source_dive->point[1];
    dive->point[2] = source_dive->point[2];
    dive->start.x = source_dive->start.x;
    dive->start.y = source_dive->start.y;
    dive->start.z = source_dive->start.z;
    dive->dive_dir[0] = source_dive->dive_dir[0];
    dive->dive_dir[1] = source_dive->dive_dir[1];
    dive->dive_dir[2] = source_dive->dive_dir[2];
    dive->dir.x = source_dive->dir.x;
    dive->dir.y = source_dive->dir.y;
    dive->dir.z = source_dive->dir.z;
    __builtin_memcpy(&dive->state, &source_dive->state, 5);
}
