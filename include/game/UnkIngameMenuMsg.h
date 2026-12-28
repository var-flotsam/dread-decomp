#pragma once

// A message of the ingame menu (a word, a string id and a list of string ids), passed by value to the menu's
// forwarding functions (fn_7100b30fa0, fn_7100b31464).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkPooledStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// A growable list of string ids (CRntVector's layout) whose growth moves the ids over.
struct UnkIdList_lb30fa0 {
    base::global::CStrId* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkIdList_lb30fa0(const UnkIdList_lb30fa0& other)
        : data(nullptr), count(0), capacity(0), step(other.step), field_0x14(other.field_0x14),
          flags(other.flags), allocator(other.allocator) {
        Reserve(other.capacity);
        if (other.count != 0) {
            const base::global::CStrId* end = other.data + other.count;
            for (const base::global::CStrId* p = other.data; p != end; ++p)
                PushBack(*p);
        }
    }
    ~UnkIdList_lb30fa0() {
        if (data) {
            for (u64 i = 0; i < count; ++i)
                data[i].Reset();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }

    void Reserve(u32 n) {
        if (capacity < n) {
            base::global::CStrId* p = static_cast<base::global::CStrId*>(
                allocator->Allocate((u64)n * sizeof(base::global::CStrId), 8, flags));
            if (base::global::CStrId* old = data) {
                u64 j = 0;
                for (u32 i = 0; i < count; ++i, ++j, ++old) {
                    base::global::CStrId::MoveConstruct(&p[j], *old);
                    old->Reset();
                }
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }
    void PushBack(const base::global::CStrId& id) {
        u32 new_capacity = capacity;
        u32 n = count;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        new (&data[count]) base::global::CStrId(id);
        ++count;
    }
};

struct UnkMsg_lb30fa0 {
    u32 field_0x0;
    base::UnkPooledStrId<g_string_pool> id;  // 0x8
    UnkIdList_lb30fa0 ids;                      // 0x10
};
static_assert(sizeof(UnkMsg_lb30fa0) == 0x38, "UnkMsg_lb30fa0 layout");
