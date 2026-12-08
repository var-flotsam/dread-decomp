// Unit 1681 (GUI::CIngameMenu): passes a copy of a message (a word, a string id and a list of string
// ids) on to fn_7100b30fa0, which hands it to the mission log. Names and layouts are placeholders.
#include <new>

#include "base/UnkPooledStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkHandleMenu.h"
#include "types.h"

using base::global::CStrId;

// A growable list of string ids (CRntVector's layout) whose growth moves the ids over.
struct UnkIdList_lb30fa0 {
    CStrId* data;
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
            const CStrId* end = other.data + other.count;
            for (const CStrId* p = other.data; p != end; ++p)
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
            CStrId* p = static_cast<CStrId*>(allocator->Allocate((u64)n * sizeof(CStrId), 8, flags));
            if (CStrId* old = data) {
                u64 j = 0;
                for (u32 i = 0; i < count; ++i, ++j, ++old) {
                    CStrId::MoveConstruct(&p[j], *old);
                    old->Reset();
                }
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }
    void PushBack(const CStrId& id) {
        u32 new_capacity = capacity;
        u32 n = count;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        new (&data[count]) CStrId(id);
        ++count;
    }
};

struct UnkMsg_lb30fa0 {
    u32 field_0x0;
    base::UnkPooledStrId<g_string_pool> id;  // 0x8
    UnkIdList_lb30fa0 ids;                      // 0x10
};
static_assert(sizeof(UnkMsg_lb30fa0) == 0x38, "UnkMsg_lb30fa0 layout");

struct UnkObject_lb30fa0 {
    void** vtable;

    const base::reflection::CClass* Type() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkObject_lb30fa0*)>(vtable[0])(this);
    }
};
struct UnkObjRef_lb30fa0 {
    u8 unk_0x0[0x10];
    UnkObject_lb30fa0* obj;
};
struct UnkIngameMenu_lb30fa0 {
    u8 unk_0x0[0x490];
    UnkObjRef_lb30fa0* field_0x490;
};

void fn_7100b58f24(UnkObject_lb30fa0* log, UnkMsg_lb30fa0 msg);

static inline UnkObject_lb30fa0* MissionMenu(UnkIngameMenu_lb30fa0* self) {
    UnkObjRef_lb30fa0* ref = self->field_0x490;
    return ref ? ref->obj : nullptr;
}

bool fn_7100b30fa0(UnkIngameMenu_lb30fa0* self, UnkMsg_lb30fa0 msg) {
    UnkObject_lb30fa0* menu = MissionMenu(self);
    if (!menu) {
        CIngameMenu_SetUpMissionMenuComposition(reinterpret_cast<UnkHandleMenu<0x490>*>(self));
        menu = MissionMenu(self);
    }
    UnkObject_lb30fa0* log = nullptr;
    if (menu && fn_710009d50c(menu->Type(), fn_7100b54a10()))
        log = menu;
    fn_7100b58f24(log, msg);
    return false;
}

bool fn_7100b31464(UnkIngameMenu_lb30fa0* self, UnkMsg_lb30fa0 msg) {
    fn_7100b30fa0(self, msg);
    return false;
}
