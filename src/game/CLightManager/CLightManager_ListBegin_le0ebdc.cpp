// CLightManager unit: the begin of a linked list iterator whose current pair is kept in a
// three-state variant.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CLightManager.h"
#include "types.h"

struct UnkNamedIds;

struct UnkListNode_le0ebdc {
    u8 unk_0x0[0x8];
    u8 field_0x8[0x90];
    UnkListNode_le0ebdc* next;
};

struct UnkListOwner_le0ebdc {
    u8 unk_0x0[0x40];
    UnkListNode_le0ebdc* head;
};

struct UnkListIter_le0ebdc {
    UnkListNode_le0ebdc* node;
    union {
        char object[0x98];
        struct {
            void* first;
            void* second;
        } pair;
    };
    s32 state;  // 0 empty, 1 owns `object`, 2 refers through `pair`

    void Reset() {
        if (state == 1) {
            fn_7100e0ccf8(object);
        } else if (state != 2) {
            return;
        }
        state = 0;
    }

    void SetPair(void* first, void* second) {
        Reset();
        state = 2;
        pair.first = first;
        pair.second = second;
    }

    void Begin(const UnkListOwner_le0ebdc* owner) {
        node = owner->head;
        if (node)
            SetPair(node, node->field_0x8);
        else
            Reset();
    }
};

void fn_7100e0ebdc(const UnkListOwner_le0ebdc* owner, UnkListIter_le0ebdc* it) { it->Begin(owner); }
