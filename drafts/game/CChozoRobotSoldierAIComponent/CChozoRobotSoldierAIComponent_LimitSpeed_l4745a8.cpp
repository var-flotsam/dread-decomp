// CChozoRobotSoldierAIComponent unit: cuts a robot soldier's horizontal speed so that it does not run into
// another registered one at nearly the same height; returns whether it was cut.
// Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoRobotSoldierAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "types.h"

struct UnkEntity_4745a8 {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;
};

struct UnkEntry_71004745a8 {
    u8 pad_0x0[0x10];
    UnkEntity_4745a8* field_0x10;
};

struct UnkEntryList_4745a8 {
    UnkEntry_71004745a8** data;
    u32 count;

    UnkEntry_71004745a8** begin() { return data; }
    UnkEntry_71004745a8** end() { return data + count; }
};

struct UnkSoldierMove_4745a8 {
    u8 pad_0x0[0x60];
    f32 field_0x60;
    u8 pad_0x64[0x8];
    f32 speed;  // 0x6c
};

extern char g_unk_71726cca00[] __attribute__((visibility("hidden")));
extern __attribute__((visibility("hidden"))) base::reflection::CClass g_unk_71726cca50;  // its class

// Whether an object is a CChozoRobotSoldierAIComponent. The class getter runs for its registration.
inline bool IsSoldierAI_4745a8(base::reflection::ReflectedObject* object) {
    const base::reflection::CClass* type = object->refl_GetDynamicClass();
    fn_710046ea2c();
    return fn_710009d50c(type, &g_unk_71726cca50);
}

bool fn_71004745a8(base::reflection::ReflectedObject* component, void* arg) {
    UnkSoldierMove_4745a8* move = static_cast<UnkSoldierMove_4745a8*>(arg);
    UnkEntity_4745a8* self = reinterpret_cast<UnkEntity_4745a8*>(component);
    if (move->speed != 0.0f) {
        bool cut = false;
        base::reflection::ReflectedObject* ai =
            static_cast<base::reflection::ReflectedObject*>(self->field_0x30->field_0x240);
        if (ai && IsSoldierAI_4745a8(ai)) {
            UnkEntryList_4745a8* list = reinterpret_cast<UnkEntryList_4745a8*>(
                fn_7100de94cc(g_unk_7101d47310, reinterpret_cast<const u64*>(g_unk_71726cca00)));
            for (UnkEntry_71004745a8* entry : *list) {
                UnkEntity_4745a8* other = entry ? entry->field_0x10 : nullptr;
                if (other == reinterpret_cast<UnkEntity_4745a8*>(ai))
                    continue;
                UnkActor* me = self->field_0x30;
                f32 my_y = me->field_0x54;
                f32 lo = my_y + -100.0f;
                f32 hi = my_y + 100.0f;
                f32 other_y = other->field_0x30->field_0x54;
                if (!(hi >= other_y && lo <= other_y))
                    continue;
                f32 other_x = other->field_0x30->field_0x44;
                f32 my_x = me->field_0x44;
                if (my_x > other_x && move->speed < 0.0f) {
                    f32 overlap = (other_x + 201.0f) - (my_x + move->speed);
                    if (overlap > 0.0f) {
                        f32 speed = move->speed + overlap;
                        speed = !(speed >= 0.0f) ? speed : 0.0f;
                        move->speed = speed;
                        move->field_0x60 = speed;
                        cut = true;
                    }
                } else if (my_x < other_x && move->speed > 0.0f) {
                    f32 overlap = (my_x + move->speed) - (other_x - 201.0f);
                    if (overlap > 0.0f) {
                        f32 speed = move->speed - overlap;
                        speed = !(speed <= 0.0f) ? speed : 0.0f;
                        move->speed = speed;
                        move->field_0x60 = speed;
                        cut = true;
                    }
                }
            }
        }
        return cut;
    }
    return false;
}
