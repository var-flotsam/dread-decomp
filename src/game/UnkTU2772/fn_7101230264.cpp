// nn::atk unit: takes a voice slot from the sound system's pool, sets its priority, links it with this
// handle both ways and resets the handle's parameters to their defaults.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkHandle_l230264.h"
#include "game/UnkAtkParams_l230264.h"
#include "game/UnkAtkSlotOwner_l230264.h"
#include "game/UnkTU99.h"
#include "types.h"

struct UnkAtkSlot;
struct UnkAtkSlotPool;
struct UnkAtkVoice_b48a3;
UnkAtkSlot* fn_7101230118(UnkAtkSlotPool* pool);
void fn_710122f5a4(UnkAtkVoice_b48a3* self, s32 priority);

__attribute__((visibility("hidden"))) extern const UnkAtkParams_l230264 g_unk_7101653990;

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_7101230264(UnkAtkHandle_l230264* self, s32 priority) {
    UnkAtkSlotPool* pool = reinterpret_cast<UnkAtkSlotPool*>(static_cast<u8*>(fn_71001039f8()) + 0x530);
    UnkAtkSlot* slot = fn_7101230118(pool);
    if (slot == nullptr)
        return false;
    fn_710122f5a4(reinterpret_cast<UnkAtkVoice_b48a3*>(slot), priority);
    UnkAtkSlotOwner_l230264* owned = reinterpret_cast<UnkAtkSlotOwner_l230264*>(slot);
    owned->owner = self;
    self->slot = owned;
    self->priority = priority;
    self->field_0x4 = 1;
    self->params = g_unk_7101653990;
    self->field_0x8 = 1.0f;
    self->field_0xc = 1.0f;
    self->field_0x70 = 0;
    self->field_0x78 = 0;
    self->field_0x7c = 0;
    self->field_0x7e = 0;
    self->field_0x80 = 1;
    self->field_0x84 = 32000;
    self->field_0xa8 = 0;
    self->field_0xb8 = 0;
    return true;
}
