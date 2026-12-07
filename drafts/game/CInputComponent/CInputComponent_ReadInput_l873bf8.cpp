// CInputComponent (tools/tu_map.py unit 1326): reads an input entry ("fsb": time, name, reset flag) and the
// input names after it from a stream, then feeds them to the component.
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

struct UnkInputValueList_l872690;
struct UnkInputComponent_l872690;
void fn_7100872690(UnkInputComponent_l872690* self, void* arg, const UnkInputValueList_l872690* values, bool a,
                   bool b, bool reset, bool clear, f32 dt);

template <class T>
struct UnkList_710086fb24;
struct Unk2_710086fb24;
void fn_710086fb24(UnkList_710086fb24<Unk2_710086fb24>* self, const CStrId& key, f32 time);

u32 fn_71008729c8(const char* name);

// A singly linked list of input values whose nodes come from an allocator.
struct UnkInputValues_l873bf8 {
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

    UnkInputValues_l873bf8()
        : vtable(g_unk_7101a46040 + 2), count(0), head(nullptr), tail(nullptr), allocator(GetDefaultAllocator()),
          flags(0x13) {}

    ~UnkInputValues_l873bf8() {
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

    void PushBack(u32 v) {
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

struct UnkInputComponent_l873bf8 {
    u8 pad_0x0[0xad0];
    u8 field_0xad0[0x34];
};

static bool HasMore(const base::global::CRntFile* stream) {
    return stream->position < stream->size;
}

s32 fn_7100873bf8(UnkInputComponent_l873bf8* self, base::global::CRntFile* stream) {
    f32 time = 0.0f;
    bool reset = true;
    char name[0x90];
    CRntFile_ReadFormat(stream, "fsb", &time, name, &reset);
    const f32 duration = time;
    if (duration > 0.0f && strlen(name) != 0) {
        if (HasMore(stream)) {
            UnkInputValues_l873bf8 values;
            bool moveRight = false;
            bool moveLeft = false;
            do {
                const char* input;
                CRntFile_ReadCString(stream, &input);
                u32 value = fn_71008729c8(input);
                if (value != 0)
                    values.PushBack(value);
                else if (strcmp(input, "MoveRight") == 0)
                    moveRight = true;
                else if (strcmp(input, "MoveLeft") == 0)
                    moveLeft = true;
            } while (HasMore(stream));
            CStrId id(name, true);
            fn_7100872690(reinterpret_cast<UnkInputComponent_l872690*>(self), &id,
                          reinterpret_cast<const UnkInputValueList_l872690*>(&values), moveRight, moveLeft, reset,
                          true, time);
        } else {
            CStrId id(name, true);
            if (reset)
                fn_7100872268(reinterpret_cast<UnkInputComponent*>(self));
            fn_710086fb24(reinterpret_cast<UnkList_710086fb24<Unk2_710086fb24>*>(self->field_0xad0), id, duration);
        }
    }
    return 0;
}
