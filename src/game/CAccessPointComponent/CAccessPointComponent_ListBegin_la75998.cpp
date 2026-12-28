// CAccessPointComponent unit: the begin of a linked list iterator whose current pair is kept in a
// three-state variant.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAccessPointComponent.h"
#include "types.h"

struct UnkNamedIds;

struct UnkListNode_la75998 {
    u8 unk_0x0[0x8];
    u8 field_0x8[0x28];
    UnkListNode_la75998* next;
};

struct UnkListOwner_la75998 {
    u8 unk_0x0[0x40];
    UnkListNode_la75998* head;
};

template <void (*Destroy)(UnkNamedIds*)>
struct UnkListIter_la75998 {
    UnkListNode_la75998* node;
    union {
        char object[0x30];
        struct {
            void* first;
            void* second;
        } pair;
    };
    s32 state;  // 0 empty, 1 owns `object`, 2 refers through `pair`

    void Reset() {
        if (state == 1) {
            Destroy(reinterpret_cast<UnkNamedIds*>(object));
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

    void Begin(const UnkListOwner_la75998* owner) {
        node = owner->head;
        if (node)
            SetPair(node, node->field_0x8);
        else
            Reset();
    }
};

void fn_7100a75998(const UnkListOwner_la75998* owner, UnkListIter_la75998<fn_7100a72af4>* it) { it->Begin(owner); }
