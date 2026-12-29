// Unit 2702 (CAIComponent): applies the commands queued on the AI (+0x17e8, +0x17e4 of them): wakes the
// manager, notifies the actor's handler, cycles the selected attack, starts it, and sends the navigation a
// goto-point block towards the commanded direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAIAttackComponent.h"
#include "game/CAttack.h"
#include "game/CAttackComponent.h"
#include "game/UnkManager_71726af468.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::Vector3;
using base::reflection::CType;
using base::reflection::UnkReflValue;

struct UnkCommanderPlayer_b67a2;
struct UnkAIManager_lda9f60;
void fn_7100daa2ac(UnkAIManager_lda9f60* self, bool flag);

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

// The attacks: a count followed directly by the pointers, on a four-byte boundary.
#pragma pack(push, 4)
struct UnkAttackSlot_l104274 {
    CAttack* attack;
};
struct UnkAttackList_l104274 {
    u32 count;
    u8 items[0x160];  // raw storage

    CAttack* First() { return reinterpret_cast<UnkAttackSlot_l104274*>(items)->attack; }
    CAttack** begin() { return reinterpret_cast<CAttack**>(items); }
    CAttack** end() { return begin() + count; }
};
#pragma pack(pop)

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
    Vector3 point;

    explicit UnkPointTarget_l104274(const Vector3& at) : vtable(g_unk_7101a25b60 + 2), point(at) {}
};

// The parameter block of the vtable-0x7101a25b38 kind.
struct UnkGotoParams_l104274 {
    void** vtable;
    Vector3 direction;   // 0x8
    bool has_direction;  // 0x14
    f32 speed;           // 0x18
    bool has_speed;      // 0x1c
    void* context;            // 0x20
    void (*callback)(void*);  // 0x28
    bool has_callback;        // 0x30
    u32 field_0x34;
    u8 pad_0x38[4];
    bool field_0x3c;
    u8 pad_0x3d;
    bool field_0x3e;
    u8 pad_0x3f;
    bool field_0x40;
    u64 field_0x48;
    u64 field_0x50;
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    UnkReflValue value;  // 0x70
    bool has_value;      // 0x88

    explicit UnkGotoParams_l104274(f32 at_speed) : direction(0.0f, 0.0f, 0.0f), has_direction(false) {
        has_callback = false;
        context = nullptr;
        callback = nullptr;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3c = false;
        field_0x3e = false;
        field_0x40 = false;
        value = base::reflection::refl_EmptyValue();
        field_0x58 = false;
        field_0x68 = false;
        field_0x6a = false;
        field_0x48 = 0;
        field_0x50 = 0;
        field_0x34 = 1;
        has_value = false;
        speed = at_speed;
        has_speed = true;
    }
    ~UnkGotoParams_l104274() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    void SetDirection(const f32& x, const f32& y, const f32& z) {
        direction.x = x;
        direction.y = y;
        direction.z = z;
        has_direction = true;
    }

    // Stores the object as the value: in place when the value already holds a compatible type.
    void SetValue(const CType* type, const void* object) {
        const CType* current = value.type;
        if (current && value.by_reference == 0 &&
            (current == type ? type->m_copyAssign != nullptr : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&value, type, object);
        } else {
            fn_71000a1c60(&value);
            fn_71000a18d4(&value, type, object, false);
        }
    }
};
static_assert(__builtin_offsetof(UnkGotoParams_l104274, value) == 0x70, "UnkGotoParams_l104274 layout");

static inline UnkManager_71726af468* GetManager() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

// The id's string, counting the read.
static inline const CRntString& CountedString(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

inline bool SameKey_l104274(const CRntString& text, const CRntString& other) { return other.key == text.key; }

static inline const CStrId& AttackId(CAttack* attack) {
    return *reinterpret_cast<const CStrId*>(fn_7100360890(attack));
}

static inline bool IsNearZero(f32 v) { return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f; }

static inline bool IsNamed(const CStrId& id, const CRntString& text) { return CountedString(id).key == text.key; }

static inline bool IsZero(f32 x, f32 y) { return IsNearZero(x) && IsNearZero(y); }

// The attack of the list named `text`, or null.
static inline CAttack* FindAttack(UnkAttackList_l104274& list, const char* text) {
    for (CAttack** it = list.begin(); it != list.end(); ++it) {
        if (IsNamed(AttackId(*it), CRntString(text)))
            return *it;
    }
    return nullptr;
}

// The id of the attack after the one named `current`, the first when there is no current one or it is the
// last; false when the list is empty or does not hold it.
static inline void SelectAttack(UnkCommandAI_l104274* self, CAttack* attack) {
    CStrId id(AttackId(attack));
    self->attack_id = id;
}

static inline void CycleAttack(UnkCommandAI_l104274* self, UnkAttackList_l104274& list) {
    if (list.count == 0)
        return;
    if (self->attack_id.data != &g_string_pool->empty) {
        CAttack** it = list.begin();
        for (;;) {
            if (it == list.end())
                return;
            const CStrId& id = AttackId(*it++);
            if (SameKey_l104274(CountedString(self->attack_id), CountedString(id)))
                break;
        }
        if (it != list.end()) {
            SelectAttack(self, *it);
            return;
        }
    }
    SelectAttack(self, list.First());
}

static inline void Notify(UnkCommandAI_l104274* self) {
    if (UnkCommandHandler_l104274* handler = self->owner->handler)
        handler->vtable->notify(handler, true, false);
}


void fn_7101104274(UnkCommandAI_l104274* self) {
    if (!self->enabled)
        return;
    if (!self->owner->field_0x1d8)
        return;

    base::math::CVector2D stick = {0.0f, 0.0f};
    bool start_attack = false;
    bool notify = false;
    bool wake_manager = false;
    bool cycle_attack = false;
    u32 command_count = self->command_count;
    u32 i = 0;
    while (i != command_count) {
        const UnkCommand_l104274& command = self->commands[i++];
        if (command.type == 1) {
            switch (command.id) {
            case 4:
                start_attack = true;
                break;
            case 0x80:
                notify = true;
                break;
            case 0x800:
                cycle_attack = true;
                break;
            case 0x8000:
                wake_manager = true;
                break;
            }
        } else if (command.type == 2) {
            if (command.id == 1)
                stick.x = command.value;
            else if (command.id == 2)
                stick.y = command.value;
        }
    }
    self->command_count = 0;

    if (wake_manager) {
        fn_7100daa2ac(reinterpret_cast<UnkAIManager_lda9f60*>(GetManager()), false);
        if (notify)
            Notify(self);
    } else if (notify) {
        Notify(self);
    }

    if (!self->owner || !self->owner->field_0x240)
        return;

    UnkAttackList_l104274& list = self->attacks;
    if (cycle_attack)
        CycleAttack(self, list);

    void* attacks = self->owner->attacks;
    if (attacks && start_attack && !fn_7101136308(attacks) && self->attack_id.data != &g_string_pool->empty) {
        if (CAttack* attack = FindAttack(list, self->attack_id.Text()))
            fn_7101134420(static_cast<UnkCommanderPlayer_b67a2*>(attacks), attack, false, 0, nullptr, -1.0f);
    }
    if (attacks && fn_7101136308(attacks))
        return;

    UnkCommandOwner_l104274* owner = self->owner;
    void* navigation = owner->navigation;
    if (!navigation)
        return;

    f32 pos_x = owner->pos_x;
    f32 pos_y = owner->pos_y;
    f32 pos_z = owner->pos_z;
    Vector3 point(stick.x * 500.0f + pos_x, stick.y * 500.0f + pos_y, 0.0f + pos_z);
    UnkGotoParams_l104274 params(IsZero(stick.x, stick.y) ? 0.0f : 1.0f);
    if (!IsZero(stick.x, stick.y))
        params.SetDirection(stick.x, 0.0f, 0.0f);
    UnkPointTarget_l104274 target(point);
    params.has_value = true;
    params.SetValue(fn_7100701c54(), &target);
    fn_71006f4b0c(navigation, &params, 1);
}
