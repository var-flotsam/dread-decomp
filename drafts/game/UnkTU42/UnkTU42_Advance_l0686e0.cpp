// Unit 42: steps the walk's cursor up to the bound found for `key`, calling vf_0x18 on each object that
// passes the filter, and stops (returning true) once a call bumped the token. Names and layouts are placeholders.
#include "types.h"

struct UnkWalkObject_ovb0274;

struct UnkWalkCallArgs_ovb0274 {
    u64 token;
    u64 context;
};

struct UnkWalkObjectVtable_ovb0274 {
    void* slots[3];
    void (*visit)(UnkWalkObject_ovb0274* self, UnkWalkCallArgs_ovb0274* args);  // 0x18
};

struct UnkWalkObject_ovb0274 {
    UnkWalkObjectVtable_ovb0274* vtable;
    u32 flags;  // 0x8
};

struct UnkWalkList_ovb0274 {
    UnkWalkObject_ovb0274** data;  // 0x0
    u8 pad_0x8[8];
    u32 count;  // 0x10
};

struct UnkWalk_ovb0274 {
    UnkWalkList_ovb0274* list;  // 0x0
    u64 token;                  // 0x8
    u64 context;                // 0x10
    UnkWalkObject_ovb0274** cursor;  // 0x18
    u32 filter;                 // 0x20
    u8 mask;                    // 0x24
    u8 pad_0x25[3];
    u8 active;                  // 0x28
};

UnkWalkObject_ovb0274** fn_71000699a0(UnkWalkList_ovb0274* list, f32 key);

bool fn_71000686e0(UnkWalk_ovb0274* self, f32 key) {
    if (!self->list || !self->list->count)
        return false;
    UnkWalkObject_ovb0274** end = fn_71000699a0(self->list, key);
    u64 token = self->token;
    for (; self->cursor < end; self->cursor++) {
        if (!self->active)
            continue;
        UnkWalkObject_ovb0274* obj = *self->cursor;
        u32 flags = obj->flags;
        if (!((1u << ((flags >> 8) & 1)) & self->filter))
            continue;
        if (flags & (u8)~self->mask)
            continue;
        UnkWalkCallArgs_ovb0274 args = {self->token, self->context};
        obj->vtable->visit(obj, &args);
        if (token != self->token) {
            self->cursor++;
            return true;
        }
    }
    return false;
}
