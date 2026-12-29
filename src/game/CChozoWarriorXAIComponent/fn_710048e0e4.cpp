// Sets up a component's sub-components: casts the owner's object to the component's definition class,
// then registers six state blocks (each added to a list in the component and initialised from
// the definition's data).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "reflected/CCharClassChozoWarriorXAIComponent.h"
#include "types.h"

struct UnkStateComponent {
    u8 pad_0x0[0x10];
    CCharClassChozoWarriorXAIComponent* field_0x10;
    u8 pad_0x18[0x1600];
    u32 field_0x1618;
    u8 pad_0x161c[0x13554];
    CCharClassChozoWarriorXAIComponent* field_0x14b70;
    u8 field_0x14b78[0x70];
    u8 field_0x14be8[0x50];
    u8 field_0x14c38[0x68];
    u8 field_0x14ca0[0x68];
    u8 field_0x14d08[0xc8];
    u8 field_0x14dd0[1];
};
static_assert(__builtin_offsetof(UnkStateComponent, field_0x14dd0) == 0x14dd0, "layout");

bool fn_7100498a38(UnkStateComponent* self, void* arg);

void fn_7100481794(void* state, char* data);
void fn_710048cb88(void* state, char* data);
void fn_71004825c4(void* state, char* data);
void fn_710048069c(void* state, char* data);
void fn_7100483b88(void* state, char* data);
void fn_7100486d84(void* state, char* data);

static inline void RegisterState(UnkStateComponent* self, u8* member) {
    // Addressed by hand: an array member would be materialised ahead of the first store.
    char* list = reinterpret_cast<char*>(self) + 0x161c;
    u32 n = self->field_0x1618;
    *reinterpret_cast<void**>(list + ((u64)n << 3)) = member;
    self->field_0x1618 = n + 1;
}

// `arg` (x1) reaches the base step untouched in the original (tools/forwarded_args.py).
bool fn_710048e0e4(UnkStateComponent* self, void* arg) {
    bool result = fn_7100498a38(self, arg);
    CCharClassChozoWarriorXAIComponent* obj = self->field_0x10;
    CCharClassChozoWarriorXAIComponent* definition = nullptr;
    if (obj && fn_710009d50c(obj->refl_GetDynamicClass(), fn_710048d394()))
        definition = obj;
    self->field_0x14b70 = definition;
    RegisterState(self, self->field_0x14b78);
    fn_7100481794(self->field_0x14b78, reinterpret_cast<char*>(&self->field_0x14b70->oChozoWarriorXGlaiveSpinAttackDef));
    RegisterState(self, self->field_0x14be8);
    fn_710048cb88(self->field_0x14be8, reinterpret_cast<char*>(&self->field_0x14b70->oChozoWarriorXWallClimbAttackDef));
    RegisterState(self, self->field_0x14c38);
    fn_71004825c4(self->field_0x14c38, reinterpret_cast<char*>(&self->field_0x14b70->oChozoWarriorXLandAttackDef));
    RegisterState(self, self->field_0x14ca0);
    fn_710048069c(self->field_0x14ca0, reinterpret_cast<char*>(&self->field_0x14b70->oChozoWarriorXChangeWallAttackDef));
    RegisterState(self, self->field_0x14d08);
    fn_7100483b88(self->field_0x14d08, reinterpret_cast<char*>(&self->field_0x14b70->oChozoWarriorXSpitAttackDef));
    RegisterState(self, self->field_0x14dd0);
    fn_7100486d84(self->field_0x14dd0, reinterpret_cast<char*>(&self->field_0x14b70->oChozoWarriorXUltimateGrabAttackDef));
    return result;
}
