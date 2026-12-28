// CChozoWarriorXAIComponent's unit: after the base step for an ended attack, when it is the component's attack at
// +0x14b78, that attack is enabled and the attack before the last one was the same, runs fn_7101105e14 with 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2702.h"
#include "types.h"

// An attack started before.
struct UnkAttackHistoryNode_l48f658 {
    u8 pad_0x0[0x8];
    const void* attack;  // 0x8
    u8 pad_0x10[0x8];
    UnkAttackHistoryNode_l48f658* prev;  // 0x18
    UnkAttackHistoryNode_l48f658* next;  // 0x20
};

// The attacks started, oldest first.
struct UnkAttackHistory_l48f658 {
    void* vtable;
    u32 count;                            // 0x8
    UnkAttackHistoryNode_l48f658* last;   // 0x10
    UnkAttackHistoryNode_l48f658* first;  // 0x18

    // The entry `back` places before the last one, reached from the end that is closer to it.
    const UnkAttackHistoryNode_l48f658* FromLast(u32 back) const {
        const UnkAttackHistoryNode_l48f658* node = nullptr;
        if (back < count / 2) {
            UnkAttackHistoryNode_l48f658* const* link = &last;
            for (u32 i = 0; i <= back; ++i, link = &node->prev)
                node = *link;
        } else {
            UnkAttackHistoryNode_l48f658* const* link = &first;
            for (u32 left = count; left != back; --left, link = &node->next)
                node = *link;
        }
        return node;
    }
};

struct UnkChozoWarriorXAI_l48f658 {
    u8 pad_0x0[0x1168];
    UnkAttackHistory_l48f658 history;  // 0x1168
    u8 pad_0x1188[0x149c8 - 0x1188];
    bool field_0x149c8;
    u8 pad_0x149c9[0x14b78 - 0x149c9];
    u8 attack_0x14b78[0x70];
};
static_assert(__builtin_offsetof(UnkChozoWarriorXAI_l48f658, attack_0x14b78) == 0x14b78, "layout");

void fn_710049c29c(UnkChozoWarriorXAI_l48f658* self, void* attack);

void fn_710048f658(UnkChozoWarriorXAI_l48f658* self, void* attack) {
    fn_710049c29c(self, attack);
    if (attack != self->attack_0x14b78 || !self->field_0x149c8 || self->history.count < 2)
        return;
    if (self->history.FromLast(1)->attack == attack)
        fn_7101105e14(reinterpret_cast<UnkQuetzoaDodgeAI_A3_b76*>(self), 0.0f);
}
