// Copies of fn_7100493cd8 (src/game/CChozoWarriorAttack/fn_7100493cd8.cpp) for other types, with their own callees and data (they name their own callees, data and strings; the comments describe the original): fn_7100644f24, fn_7100644f78, fn_7100646314, fn_7100646368.
// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "reflected/CAttack.h"
#include "types.h"

extern void* g_unk_7101a59de8[];
extern void* g_unk_7101a59cf0[];

struct UnkQuetzoaAttack : CAttack {
    u64 field_0x28;
    u32 field_0x30;
    u32 field_0x34;
    u32 field_0x38;
};
static_assert(sizeof(UnkQuetzoaAttack) == 0x40, "layout");

void fn_7100644f24(char* self, const char* other) {
    auto* attack = reinterpret_cast<UnkQuetzoaAttack*>(self);
    auto* source = reinterpret_cast<const UnkQuetzoaAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    *reinterpret_cast<CAttack*>(self) = *reinterpret_cast<const CAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a59cf0[2];
    attack->field_0x28 = source->field_0x28;
    attack->field_0x30 = source->field_0x30;
    attack->field_0x34 = source->field_0x34;
    attack->field_0x38 = source->field_0x38;
}

void fn_7100644f78(char* self, const char* other) {
    auto* attack = reinterpret_cast<UnkQuetzoaAttack*>(self);
    auto* source = reinterpret_cast<const UnkQuetzoaAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    *reinterpret_cast<CAttack*>(self) = *reinterpret_cast<const CAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a59cf0[2];
    attack->field_0x28 = source->field_0x28;
    attack->field_0x30 = source->field_0x30;
    attack->field_0x34 = source->field_0x34;
    attack->field_0x38 = source->field_0x38;
}

void fn_7100646314(char* self, const char* other) {
    auto* attack = reinterpret_cast<UnkQuetzoaAttack*>(self);
    auto* source = reinterpret_cast<const UnkQuetzoaAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    *reinterpret_cast<CAttack*>(self) = *reinterpret_cast<const CAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a59de8[2];
    attack->field_0x28 = source->field_0x28;
    attack->field_0x30 = source->field_0x30;
    attack->field_0x34 = source->field_0x34;
    attack->field_0x38 = source->field_0x38;
}

void fn_7100646368(char* self, const char* other) {
    auto* attack = reinterpret_cast<UnkQuetzoaAttack*>(self);
    auto* source = reinterpret_cast<const UnkQuetzoaAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    *reinterpret_cast<CAttack*>(self) = *reinterpret_cast<const CAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a59de8[2];
    attack->field_0x28 = source->field_0x28;
    attack->field_0x30 = source->field_0x30;
    attack->field_0x34 = source->field_0x34;
    attack->field_0x38 = source->field_0x38;
}

