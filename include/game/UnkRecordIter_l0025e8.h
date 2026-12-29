#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRecord78_l0025e8.h"
#include "game/UnkTU2640.h"
#include "types.h"

struct UnkRecordIterValue_l0025e8 {
    union {
        struct {
            u32 index;
            UnkRecord78_l0025e8 element;
        } value;
        struct {
            const u32* index;
            UnkRecord78_l0025e8* element;
        } ref;
    };
    s32 state;  // 0 empty, 1 owns `value`, 2 refers through `ref`

    UnkRecordIterValue_l0025e8() : state(0) {}
    ~UnkRecordIterValue_l0025e8() {
        if (state == 1) {
            value.element.Destroy();
        } else if (state != 2) {
            return;
        }
        state = 0;
    }
    void Reset() {
        if (state == 1) {
            fn_7100ff5b70(reinterpret_cast<char*>(this));
        } else if (state != 2) {
            return;
        }
        state = 0;
    }
    void SetRef(const u32* i, UnkRecord78_l0025e8* e) {
        Reset();
        state = 2;
        ref.index = i;
        ref.element = e;
    }
};

struct UnkRecordIter_l0025e8 {
    u32 index;
    UnkRecord78_l0025e8* element;
    UnkRecordIterValue_l0025e8 current;  // 0x10

    UnkRecordIter_l0025e8(u32 i, UnkRecord78_l0025e8* e) : index(i), element(e) {
        if (e)
            current.SetRef(&index, e);
    }
    UnkRecordIter_l0025e8& operator=(const UnkRecordIter_l0025e8& other) {
        if (this != &other) {
            index = other.index;
            element = other.element;
            if (element)
                current.SetRef(&index, element);
            else
                current.Reset();
        }
        return *this;
    }
};
