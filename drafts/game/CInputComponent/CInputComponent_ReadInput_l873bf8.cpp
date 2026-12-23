// CInputComponent (tools/tu_map.py unit 1326): feeds a list of input values to the block at +0xad0 for a
// positive time step, first resetting the component and clearing its held state when asked.
// Names and layouts are placeholders.
#include <string.h>

#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CStrId;

template <class T>
struct UnkList_710086fb24;
struct Unk2_710086fb24;
void fn_710086fb24(UnkList_710086fb24<Unk2_710086fb24>* self, const CStrId& key, f32 time);

u32 fn_71008729c8(const char* name);

// A singly linked list of u32 values whose nodes come from an allocator.
struct UnkInputValueList_l872690 {
    struct Node {
        u32 value;
        Node* next;
    };
    void* vtable;
    u32 count;
    Node* head;
    Node* tail;
    base::IAllocator* allocator;
    u32 flags;

    UnkInputValueList_l872690()
        : vtable(g_unk_7101a46040 + 2), count(0), head(nullptr), tail(nullptr), allocator(GetDefaultAllocator()),
          flags(0x13) {}

    UnkInputValueList_l872690(const UnkInputValueList_l872690& other)
        : vtable(g_unk_7101a46040 + 2), count(0), head(nullptr), tail(nullptr), allocator(other.allocator),
          flags(other.flags) {
        for (Node* it = other.head; it; it = it->next)
            PushBack(it->value);
    }

    ~UnkInputValueList_l872690() {
        vtable = g_unk_7101a46040 + 2;
        for (Node* n = head; n;) {
            Node* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }

    void PushBack(const u32& v) {
        Node* n = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
        if (!n)
            return;
        n->value = v;
        n->next = nullptr;
        if (count == 0) {
            head = tail = n;
            count = 1;
        } else {
            tail->next = n;
            n->next = nullptr;
            tail = n;
            ++count;
        }
    }
};

struct UnkInputTarget_l872690 {
    u8 pad_0x0[0x3c];
    u32 field_0x3c;
};

struct UnkInputTargetNode_l872690 {
    UnkInputTarget_l872690* target;
    UnkInputTargetNode_l872690* next;
};

struct UnkInputComponent_l872690 {
    u8 pad_0x0[0x9e0];
    u64 field_0x9e0;
    u32 field_0x9e8;
    u8 pad_0x9ec[0xab0 - 0x9ec];
    UnkInputTargetNode_l872690* targets;  // 0xab0
    u8 pad_0xab8[0xad0 - 0xab8];
    u8 field_0xad0[0x34];
    bool held[5];  // 0xb04

    bool AnyHeld() const { return held[0] || held[4] || held[3] || held[1] || held[2]; }
    void ClearHeld() {
        held[0] = false;
        held[1] = false;
        held[2] = false;
        held[3] = false;
        held[4] = false;
    }
};
static_assert(__builtin_offsetof(UnkInputComponent_l872690, held) == 0xb04, "UnkInputComponent_l872690 layout");

void fn_710086fef0(void* block, void* arg, UnkInputValueList_l872690 values, bool b, bool a, f32 dt);

// In the same unit; defining it here gives 5 differing instructions instead of 161 (the compiler sees that it
// keeps none of its pointers).
void fn_7100872690(UnkInputComponent_l872690* self, void* arg __attribute__((noescape)),
                   const UnkInputValueList_l872690* values __attribute__((noescape)), bool a, bool b, bool reset,
                   bool clear, f32 dt);

// Reads one recorded input entry (duration, name, reset flag, then the input names) from a stream and
// feeds it to the component.
s32 fn_7100873bf8(UnkInputComponent_l872690* self, base::global::CRntFile* stream) {
    f32 duration = 0.0f;
    bool reset = true;
    char name[0x80];
    CRntFile_ReadFormat(stream, "fsb", &duration, name, &reset);
    if (duration > 0.0f && strlen(name) != 0) {
        if (stream->position < stream->size) {
            UnkInputValueList_l872690 values;
            bool moveRight = false;
            bool moveLeft = false;
            do {
                const char* text;
                CRntFile_ReadCString(stream, &text);
                const char* input = text;
                const u32 value = fn_71008729c8(input);
                if (value != 0)
                    values.PushBack(value);
                else if (strcmp(input, "MoveRight") == 0)
                    moveRight = true;
                else
                    moveLeft |= strcmp(input, "MoveLeft") == 0;
            } while (stream->position < stream->size);
            const f32 time = duration;
            CStrId id(name, true);
            fn_7100872690(self, &id, &values, moveRight, moveLeft, reset, true, time);
        } else {
            const f32 time = duration;
            CStrId id(name, true);
            if (reset)
                fn_7100872268(reinterpret_cast<UnkInputComponent*>(self));
            fn_710086fb24(reinterpret_cast<UnkList_710086fb24<Unk2_710086fb24>*>(self->field_0xad0), id, time);
        }
    }
    return 0;
}
