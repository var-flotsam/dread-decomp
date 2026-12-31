// CInputComponent (tools/tu_map.py unit 1326): feeds a list of input values to the block at +0xad0 for a
// positive time step (first resetting the component and clearing its held state when asked), and reads such
// a list from a recorded stream.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkInputValueList_l872690.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CStrId;

template <class T>
struct UnkList_710086fb24;
struct Unk2_710086fb24;
void fn_710086fb24(UnkList_710086fb24<Unk2_710086fb24>* self, const CStrId& key, f32 time);

u32 fn_71008729c8(const char* name);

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

void fn_7100872690(UnkInputComponent_l872690* self, f32 dt, void* arg, const UnkInputValueList_l872690* values,
                   bool a, bool b, bool reset, bool clear) {
    if (!(dt > 0.0f))
        return;
    if (values->count != 0 || a || b) {
        if (reset)
            fn_7100872268(reinterpret_cast<UnkInputComponent*>(self));
        if (clear) {
            self->field_0x9e8 = 0;
            self->field_0x9e0 = 0;
            for (UnkInputTargetNode_l872690* n = self->targets; n; n = n->next)
                n->target->field_0x3c = 0;
            if (self->AnyHeld())
                self->ClearHeld();
        }
    }

    fn_710086fef0(self->field_0xad0, arg, *values, b, a, dt);
}

// Reads one recorded input entry (duration, name, reset flag, then the input names) from a stream and
// feeds it to the component.
s32 fn_7100873bf8(void* component, const void* file) {
    UnkInputComponent_l872690* self = static_cast<UnkInputComponent_l872690*>(component);
    base::global::CRntFile* stream = static_cast<base::global::CRntFile*>(const_cast<void*>(file));
    f32 duration = 0.0f;
    bool reset = true;
    char name[0x80];
    CRntFile_ReadFormat(static_cast<base::global::CRntFile*>(stream), "fsb", &duration, name, &reset);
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
            fn_7100872690(self, time, &id, &values, moveRight, moveLeft, reset, true);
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
