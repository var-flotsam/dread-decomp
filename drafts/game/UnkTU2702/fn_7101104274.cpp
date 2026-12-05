// Unit 2702 (CAIComponent): applies the commands queued on the AI (+0x17e8, +0x17e4 of them): wakes the
// manager, notifies the actor's handler, cycles the selected attack, starts it, and sends the navigation a
// goto-point block towards the commanded direction. Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIAttackComponent.h"
#include "game/CAttack.h"
#include "game/CAttackComponent.h"
#include "game/UnkManager_71726af468.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::UnkReflValue;

struct UnkCommanderPlayer_b67a2;

void fn_7100daa2ac(UnkManager_71726af468* self, bool flag);

extern void* g_unk_7101a25b60[];

struct UnkCommandHandler_l104274;
struct UnkCommandHandlerVtable_l104274 {
    u8 pad_0x0[0x180];
    void (*notify)(UnkCommandHandler_l104274* self, bool flag, bool arg);  // 0x180
};
struct UnkCommandHandler_l104274 {
    UnkCommandHandlerVtable_l104274* vtable;
};

struct UnkCommandOwner_l104274 {
    u8 pad_0x0[0x44];
    f32 pos_x;  // 0x44
    u8 pad_0x48[0xc];
    f32 pos_y;  // 0x54
    u8 pad_0x58[0xc];
    f32 pos_z;  // 0x64
    u8 pad_0x68[0x1b8 - 0x68];
    UnkCommandHandler_l104274* handler;  // 0x1b8
    u8 pad_0x1c0[0x1d8 - 0x1c0];
    void* field_0x1d8;
    u8 pad_0x1e0[0x240 - 0x1e0];
    void* field_0x240;
    u8 pad_0x248[0x278 - 0x248];
    void* attacks;  // 0x278
    u8 pad_0x280[0x298 - 0x280];
    void* navigation;  // 0x298
};

struct UnkCommand_l104274 {
    s32 id;
    s32 type;
    u8 pad_0x8[0x10];
    f32 value;  // 0x18
};

struct __attribute__((packed)) UnkAttackList_l104274 {
    u32 count;
    CAttack* items[44];
};

struct UnkCommandAI_l104274 {
    u8 pad_0x0[0x30];
    UnkCommandOwner_l104274* owner;
    u8 pad_0x38[0x1618 - 0x38];
    UnkAttackList_l104274 attacks;  // 0x1618
    u8 pad_0x177c[0x1780 - 0x177c];
    CStrId attack_id;  // 0x1780
    u8 pad_0x1788[0x17a1 - 0x1788];
    bool enabled;  // 0x17a1
    u8 pad_0x17a2[0x17e4 - 0x17a2];
    u32 command_count;  // 0x17e4
    UnkCommand_l104274* commands;  // 0x17e8
};
static_assert(__builtin_offsetof(UnkCommandAI_l104274, attacks) == 0x1618, "layout");
static_assert(__builtin_offsetof(UnkCommandAI_l104274, attack_id) == 0x1780, "layout");
static_assert(__builtin_offsetof(UnkCommandAI_l104274, commands) == 0x17e8, "layout");

// CAIGotoPointNavigationState::SPointTarget: the point to go to.
struct UnkPointTarget_l104274 {
    void** vtable;
    f32 x;
    f32 y;
    f32 z;
};

// The parameter block of the vtable-0x7101a25b38 kind.
struct UnkGotoParams_l104274 {
    void** vtable;
    f32 offset_x;  // 0x8
    f32 offset_y;
    f32 offset_z;
    bool has_offset;  // 0x14
    u8 pad_0x15[3];
    f32 speed;  // 0x18
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20[2];
    bool field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38[4];
    bool field_0x3c;
    u8 pad_0x3d;
    bool field_0x3e;
    u8 pad_0x3f;
    bool field_0x40;
    u8 pad_0x41[7];
    u64 field_0x48[2];
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[5];
    UnkReflValue value;  // 0x70
    bool has_value;  // 0x88

    UnkGotoParams_l104274() {
        offset_x = 0.0f;
        offset_y = 0.0f;
        offset_z = 0.0f;
        has_offset = false;
        field_0x20[0] = 0;
        field_0x20[1] = 0;
        field_0x30 = false;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        value = base::reflection::refl_EmptyValue();
        field_0x3c = false;
        field_0x58 = false;
        has_value = false;
        speed = 1.0f;
        field_0x34 = 1;
        field_0x1c = true;
        field_0x48[0] = 0;
        field_0x48[1] = 0;
    }
    ~UnkGotoParams_l104274() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }
};

// The id's string, counting the read.
static inline const CRntString& CountedString(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

static inline const CStrId& AttackId(CAttack* attack) {
    return *reinterpret_cast<const CStrId*>(fn_7100360890(attack));
}

static inline bool IsNearZero(f32 v) {
    return v + 0.001f >= 0.0f && v - 0.001f <= 0.0f;
}

void fn_7101104274(UnkCommandAI_l104274* self) {
    if (!self->enabled)
        return;
    if (!self->owner->field_0x1d8)
        return;

    f32 x = 0.0f;
    f32 y = 0.0f;
    bool start_attack = false;
    bool notify = false;
    bool cycle_attack = false;
    bool wake_manager = false;
    for (u32 i = 0; i < self->command_count; ++i) {
        const UnkCommand_l104274& command = self->commands[i];
        if (command.type == 1) {
            switch (command.id) {
            case 0x8000:
                wake_manager = true;
                break;
            case 0x800:
                cycle_attack = true;
                break;
            case 0x80:
                notify = true;
                break;
            case 4:
                start_attack = true;
                break;
            }
        } else if (command.type == 2) {
            if (command.id == 2)
                y = command.value;
            else if (command.id == 1)
                x = command.value;
        }
    }
    self->command_count = 0;

    if (wake_manager) {
        if (UnkManager_71726af468* manager = g_unk_71726af468) {
            fn_7100daa2ac(manager, false);
        } else {
            manager = static_cast<UnkManager_71726af468*>(AllocateObject(sizeof(UnkManager_71726af468), 0x3f));
            fn_7100da7e2c(manager);
            g_unk_71726af468 = manager;
            fn_7100daa2ac(manager, false);
        }
    }
    if (notify) {
        if (UnkCommandHandler_l104274* handler = self->owner->handler)
            handler->vtable->notify(handler, true, false);
    }

    UnkCommandOwner_l104274* owner = self->owner;
    if (!owner || !owner->field_0x240)
        return;

    UnkAttackList_l104274& list = self->attacks;
    CAttack** begin = list.items;
    if (cycle_attack && list.count != 0) {
        // The attack after the selected one becomes the selected one (the first when none is).
        CAttack** next = begin;
        if (self->attack_id.data != &g_string_pool->empty) {
            CAttack** it = begin;
            for (;;) {
                if (it == begin + list.count) {
                    next = nullptr;
                    break;
                }
                CAttack* attack = *it++;
                const CStrId& id = AttackId(attack);
                if (CountedString(self->attack_id).key == CountedString(id).key) {
                    next = it == begin + list.count ? begin : it;
                    break;
                }
            }
        }
        if (next) {
            CStrId id(AttackId(*next));
            self->attack_id = id;
        }
    }

    void* attacks = self->owner->attacks;
    if (attacks && start_attack && !fn_7101136308(attacks) &&
        self->attack_id.data != &g_string_pool->empty) {
        const char* text = self->attack_id.Text();
        for (CAttack** it = begin; it != begin + list.count; ++it) {
            const CStrId& id = AttackId(*it);
            bool match;
            {
                CRntString name(text);
                match = CountedString(id).key == name.key;
            }
            if (match) {
                if (*it)
                    fn_7101134420(reinterpret_cast<UnkCommanderPlayer_b67a2*>(attacks), *it, false, 0, nullptr,
                                  -1.0f);
                break;
            }
        }
    }
    if (attacks && fn_7101136308(attacks))
        return;

    owner = self->owner;
    void* navigation = owner->navigation;
    if (!navigation)
        return;

    bool still = IsNearZero(x) && IsNearZero(y);
    UnkGotoParams_l104274 params;
    params.speed = still ? 0.0f : 1.0f;
    if (!still) {
        params.offset_x = x;
        params.offset_y = 0.0f;
        params.offset_z = 0.0f;
        params.has_offset = true;
    }
    UnkPointTarget_l104274 target;
    target.x = x * 500.0f + owner->pos_x;
    target.y = y * 500.0f + owner->pos_y;
    target.z = 0.0f + owner->pos_z;
    target.vtable = g_unk_7101a25b60 + 2;
    params.has_value = true;

    const CType* type = fn_7100701c54();
    UnkReflValue& value = params.value;
    const CType* current = reinterpret_cast<const CType*>(value.type);
    if (current && value.by_reference == 0 &&
        (current == type ? type->m_copyAssign != nullptr : fn_710009d52c(type, current))) {
        fn_71000a1cc8(&value, type, &target);
    } else {
        fn_71000a1c60(&value);
        fn_71000a18d4(&value, type, &target, false);
    }
    fn_71006f4b0c(navigation, &params, 1);
}
