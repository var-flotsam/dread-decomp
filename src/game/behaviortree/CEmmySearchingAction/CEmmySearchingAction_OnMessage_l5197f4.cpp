// behaviortree::CEmmySearchingAction's unit (tools/tu_map.py unit 805): the action's message handler,
// which reacts to a sender's id (its listener ids, the AI's search requests) and hands the search result
// to the AI.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkEmmySearchCallback_b0068.h"
#include "game/UnkTU811.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkEmmyAI_l5197f4 {
    void** vtable;

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkEmmyAI_l5197f4*)>(vtable[0])(this);
    }
};

struct UnkEmmyActor_l5197f4 {
    u8 pad_0x0[0x240];
    UnkEmmyAI_l5197f4* ai;  // 0x240
};

struct UnkEmmySearchingAction_l5197f4 {
    u8 pad_0x0[0x18];
    UnkEmmyActor_l5197f4* actor;  // 0x18
    u8 pad_0x20[0x10];
    u64 listenerId;   // 0x30
    u64 listenerId2;  // 0x38
    u8 link[0x18];    // 0x40
    WeakHandle* handle;  // 0x58
    u8 pad_0x60[0x12af8 - 0x60];
    u8 field_0x12af8[0x10];
    u32 field_0x12b08;
    u8 pad_0x12b0c[0x24];
    s32 result;  // 0x12b30
    u8 pad_0x12b34;
    bool pending;     // 0x12b35
    bool waiting;     // 0x12b36
    u8 pad_0x12b37;
    u64 waitingId;    // 0x12b38
};
static_assert(__builtin_offsetof(UnkEmmySearchingAction_l5197f4, waitingId) == 0x12b38, "layout");

struct UnkMsgName_l5197f4 {
    u8 pad_0x0[0x30];
    u64 id;
};

struct UnkMsgSenderInfo_l5197f4 {
    u8 pad_0x0[0x38];
    UnkMsgName_l5197f4* name;
};

struct UnkMsgSender_l5197f4 {
    u8 pad_0x0[0x10];
    UnkMsgSenderInfo_l5197f4* info;
};

struct UnkMsgType_l5197f4 {
    u8 pad_0x0[0x30];
    u64 id;
};

struct UnkMsg_l5197f4 {
    s32 kind;
    UnkMsgSender_l5197f4* sender;  // 0x8
    UnkMsgType_l5197f4* type;      // 0x10
};

static inline s64 SenderId(const UnkMsg_l5197f4* msg) {
    return msg->sender->info->name->id;
}

static inline UnkEmmyAI_l5197f4* EmmyAI(UnkEmmySearchingAction_l5197f4* self) {
    UnkEmmyAI_l5197f4* ai = self->actor->ai;
    if (ai && fn_710009d50c(ai->vf_0x0(), fn_710053b934()))
        return ai;
    return nullptr;
}

static inline void ReleaseHandle(UnkEmmySearchingAction_l5197f4* self) {
    if (WeakHandle* handle = self->handle) {
        if (handle->target)
            fn_710117b3f0(handle->target, self->link);
        ResetRef(&self->handle);
    }
}

struct UnkEmmySearchingAction_b63a3;
void fn_7100519bf4(char* p0, char* p1);

bool fn_71005197f4(UnkEmmySearchingAction_l5197f4* self, const UnkMsg_l5197f4* msg) {
    if (msg->type->id != 0xf4061ff25a2163d6ull)
        return true;
    if (msg->kind != 1 || !msg->sender)
        return false;

    s64 id = SenderId(msg);
    if (id == static_cast<s64>(self->listenerId)) {
        self->listenerId = static_cast<u64>(-1);
        ReleaseHandle(self);
    } else if (id == static_cast<s64>(self->listenerId2)) {
        self->listenerId2 = static_cast<u64>(-1);
        ReleaseHandle(self);
    } else {
        switch (id) {
        case 0x624dc0a1495c19acll:
        case 0x6a964d92bfac14b2ll:
        case static_cast<s64>(0xb3d4f216e114a0fbull):
        case 0x1775665f6117ac2ell:
        case 0x254a95733f0ceeb0ll:
        case 0x496b3418fde39a0dll:
            if (self->result == 3) {
                self->result = 0;
                if (UnkEmmyAI_l5197f4* ai = EmmyAI(self)) {
                    if (self->field_0x12b08) {
                        auto* owner = reinterpret_cast<UnkEmmySearchingAction_b0068*>(self);
                        UnkEmmySearchCallback_b0068 a = {owner, fn_710051d694};
                        UnkEmmySearchCallback_b0068 b = {owner, fn_710051d698};
                        fn_7100556c00(reinterpret_cast<UnkEmmyAI_b0068*>(ai), self->pending, &a, &b, 0,
                                      self->field_0x12af8, UnkEmmySearchCallback_b0068{});
                        self->pending = false;
                    }
                }
            }
            break;
        case 0x33723105a0f4830bll:
        case 0x7a4ea211f0e3ce50ll:
        case 0x0318db99da3da690ll:
            if (EmmyAI(self))
                fn_7100519b48(reinterpret_cast<UnkEmmySearchingAction_b63a3*>(self));
            break;
        }
    }

    s64 waitingId = static_cast<s64>(self->waitingId);
    if (self->waiting && SenderId(msg) == waitingId) {
        bool handled = false;
        fn_7100519bf4(reinterpret_cast<char*>(self), reinterpret_cast<char*>(&handled));
        if (handled)
            return true;
    }
    return false;
}
