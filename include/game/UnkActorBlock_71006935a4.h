#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCollisionContainer;
struct UnkTimelineComponent;

// What the pointer at +0x50 of UnkPointerBlock_71006935a4 points to.
struct UnkInnerBlock_71006935a4 {
    u8 pad_0x0[0x138];
    struct Inner {
        u8 pad_0x0[0x78];
        void* field_0x78;
        u8 pad_0x80[0x35c - 0x80];
        bool field_0x35c;
    }* field_0x138;
};

struct UnkPointerBlock_71006935a4 {
    u8 pad_0x0[0x50];
    UnkInnerBlock_71006935a4* field_0x50;
};

// What fn_71006935a4 reads of an actor (game/UnkActor.h).
struct UnkActorBlock_71006935a4 {
    u8 pad_0x0[0x228];
    UnkPointerBlock_71006935a4* field_0x228;
    u8 pad_0x230[0x70];
    UnkCollisionContainer* field_0x2a0;  // the collision container (UnkActor::field_0x2a0)
    u8 pad_0x2a8[0x8];
    void* field_0x2b0;
    void* field_0x2b8;
    u8 pad_0x2c0[0x28];
    UnkTimelineComponent* field_0x2e8;
};
static_assert(__builtin_offsetof(UnkActorBlock_71006935a4, field_0x2e8) == 0x2e8, "layout");
static_assert(__builtin_offsetof(UnkActorBlock_71006935a4, field_0x2b8) == 0x2b8, "layout");
