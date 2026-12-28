#pragma once

// Unit 42: the filtered walk over a sorted list of objects (game/UnkWalkList.h). Objects that pass the walk's
// filter are sent its {token, context} pair, and the walk pauses once a call changed the token.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkWalkList.h"
#include "types.h"

struct UnkWalkToken {
    void* value;

    bool operator!=(const UnkWalkToken& other) const { return value != other.value; }
};

struct UnkWalkCallArgs_ovb0274 {
    UnkWalkToken token;
    u64 context;

    UnkWalkCallArgs_ovb0274(const UnkWalkCallArgs_ovb0274& other) : token(other.token), context(other.context) {}
};

struct UnkWalkObject_ovb0274 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(UnkWalkCallArgs_ovb0274 args);
    u32 flags;  // 0x8

    // Which of the filter's bits lets the object through.
    u32 Kind() const { return (flags >> 8) & 1; }
};

struct UnkWalk_ovb0274 {
    UnkWalkList_ovb0274* list;       // 0x0
    UnkWalkCallArgs_ovb0274 args;    // 0x8
    UnkWalkObject_ovb0274** cursor;  // 0x18
    u32 filter;                      // 0x20
    u32 mask;                        // 0x24
    bool active;  // 0x28

    bool Accepts(const UnkWalkObject_ovb0274* object, u32 kind) const {
        return (filter & (1u << kind)) && (object->flags & (u8)~mask) == 0;
    }

    // Sends the arguments to each object of the range that passes (with `skipFlagged`, never to one of kind 1).
    // Stops behind the object whose call changed the token and returns true.
    bool VisitRange(UnkWalkObject_ovb0274** begin, UnkWalkObject_ovb0274** end, bool skipFlagged) {
        UnkWalkToken token = args.token;
        for (cursor = begin; cursor < end; ++cursor) {
            UnkWalkObject_ovb0274* object = *cursor;
            u32 kind = object->Kind();
            if (skipFlagged && kind != 0)
                continue;
            if (active && Accepts(object, kind))
                object->vf_0x18(args);
            if (token != args.token) {
                ++cursor;
                return true;
            }
        }
        return false;
    }
};

bool fn_71000687d8(UnkWalk_ovb0274* self, UnkWalkObject_ovb0274** begin, UnkWalkObject_ovb0274** end,
                   bool skipFlagged);
