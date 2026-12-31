// Static initialiser of the unit of the CObsydomithonAttack::EState enum: the header ids, the
// class registration, the enum, the animation ids and two vectors.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CObsydomithonAttackStatics.h"

using namespace unk_static_init;

using UnkObsydomithonVector = base::global::CRntVector<UnkAimSample_b8fb48>;

extern char g_unk_71726f8c60[];
extern UnkEnumType g_unk_71726f8c68;
void fn_71006284d4(UnkEnumType* type, const CStrId& name, void (*factory)(void*), void* arg);
void fn_71006281a8(void* e);
extern char g_unk_71726f8d80[];
extern TypeConverter g_unk_71726f8d88;
extern TypeConverter g_unk_71726f8da8;
void fn_710062a990(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710062a99c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71003da2a0(void* self);

// A vector of the unit built with allocation flags 0xf, its destructor registered.
static inline void InitEntryVector(UnkObsydomithonVector* vector) {
    new (vector) UnkObsydomithonVector(0xf);
    fn_7100000250(fn_71003da2a0, vector, g_unk_7101a19000);
}

void fn_710062ae30() {
    g_unk_71726f8dc8.field_0x4 = 6;
    InitId(&g_unk_71726f8dc8.binaries, "binaries");
    InitId(&g_unk_71726f8dc8.sources, "sources");
    fn_7100627f2c();
    fn_710009ec00(g_unk_71726f8c60, g_unk_71726f8dc8.field_0xc0);
    InitEnum(&g_unk_71726f8c68, "CObsydomithonAttack::EState", fn_71006284d4, fn_71006281a8,
             g_unk_71726f8d80, &g_unk_71726f8d88, fn_710062a990, &g_unk_71726f8da8, fn_710062a99c);
    InitId(&g_unk_71726f8dc8.field_0x20, "relax");
    InitId(&g_unk_71726f8dc8.field_0x28, "walk_to_charge");
    InitId(&g_unk_71726f8dc8.field_0x30, "relax_to_charge");
    InitId(&g_unk_71726f8dc8.field_0x38, "charge_init");
    InitId(&g_unk_71726f8dc8.field_0x40, "attack_init");
    InitId(&g_unk_71726f8dc8.field_0x48, "attack_end");
    InitId(&g_unk_71726f8dc8.field_0x50, "attack_to_relax");
    InitId(&g_unk_71726f8dc8.field_0x58, "attack_to_relax_turn");
    InitId(&g_unk_71726f8dc8.field_0x60, "blend_to_relax");
    InitEntryVector(&g_unk_71726f8dc8.closed);
    InitEntryVector(&g_unk_71726f8dc8.open);
    InitId(&g_unk_71726f8dc8.field_0x68, "attack_heat");
}
