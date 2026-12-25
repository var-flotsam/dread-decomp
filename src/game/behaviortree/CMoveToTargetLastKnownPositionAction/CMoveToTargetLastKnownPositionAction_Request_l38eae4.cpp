// CMoveToTargetLastKnownPositionAction's unit: builds a path to the target's last known position and, if there is
// one, sends the owner's navigation object a go-to-point request.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU357.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

struct UnkTimer;
char* fn_710038efdc(char* self);

extern void* g_unk_7101a25b60[];

// The navigation query this function fills (0x1b8 bytes).
struct UnkLastKnownQuery_l38eae4 {
    u8 pad_0x0[0x1b8];
};

struct UnkAIField1610_l38eae4 {
    u8 pad_0x0[0xc5];
    bool field_0xc5;
};

struct UnkTargetAI_l38eae4 {
    u8 pad_0x0[0x1500];
    CVector3D last_known;  // 0x1500
    u8 pad_0x150c[0x104];
    UnkAIField1610_l38eae4* field_0x1610;
};

struct UnkLastKnownCallback_l38eae4 {
    void* context;
    char* (*function)(char*);

    template <class T>
    void Bind(T* object, char* (*handler)(char*)) {
        context = object;
        function = handler;
    }
};

struct UnkLastKnownPath_l38eae4 {
    u8 pad_0x0[0x8];
    u8 found;  // 0x8
    u8 pad_0x9[0x12a88 - 0x9];
};

struct UnkMoveToLastKnown_l38eae4 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkTargetAI_l38eae4* ai;  // 0x30
    f32 field_0x38;
    u8 pad_0x3c[0x8];
    bool field_0x44;
    bool field_0x45;
    u8 pad_0x46[0x2];
    UnkLastKnownPath_l38eae4 path;          // 0x48
    UnkLastKnownCallback_l38eae4 arrived;   // 0x12ad0
};
static_assert(__builtin_offsetof(UnkMoveToLastKnown_l38eae4, arrived) == 0x12ad0, "action layout");

// A point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkPointTarget_l38eae4 {
    void** vtable;
    CVector3D point;

    explicit UnkPointTarget_l38eae4(CVector3D p) : vtable(g_unk_7101a25b60 + 2), point(p) {}
};

struct UnkGotoParams_l38eae4 {
    void** vtable;
    base::math::Vector3 dir;  // 0x8
    bool has_dir;             // 0x14
    u8 pad_0x15[0x3];
    f32 speed;                // 0x18
    bool has_speed;           // 0x1c
    u8 pad_0x1d[0x3];
    UnkLastKnownCallback_l38eae4 callback;  // 0x20
    bool has_callback;                      // 0x30
    u8 pad_0x31[0x3];
    u32 field_0x34;
    f32 field_0x38;
    bool has_field_0x38;  // 0x3c
    bool field_0x3d;
    bool has_field_0x3d;  // 0x3e
    bool field_0x3f;
    bool has_field_0x3f;  // 0x40
    u8 pad_0x41[0x7];
    u64 field_0x48[2];
    bool field_0x58;
    u8 pad_0x59[0x7];
    UnkLastKnownPath_l38eae4* path;  // 0x60
    bool has_path;                   // 0x68
    bool field_0x69;
    bool has_field_0x69;  // 0x6a
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool has_value;      // 0x88

    UnkGotoParams_l38eae4() : dir(0.0f, 0.0f, 0.0f), has_dir(false) {
        callback.context = nullptr;
        callback.function = nullptr;
        vtable = g_unk_7101a25b38 + 2;
        has_callback = false;
        has_field_0x38 = false;
        has_field_0x3d = false;
        has_field_0x3f = false;
        has_path = false;
        value = base::reflection::refl_EmptyValue();
        has_field_0x69 = false;
        field_0x58 = false;
        has_value = false;
        field_0x34 = 1;
        field_0x48[0] = 0;
        field_0x48[1] = 0;
    }
    ~UnkGotoParams_l38eae4() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    // Stores the object as the value: in place when the value already holds a compatible type.
    void SetValue(const CType* type, const void* object) {
        const CType* current = value.type;
        if (current && value.by_reference == 0 &&
            (current == type ? type->m_copyAssign != nullptr
                             : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&value, type, object);
        } else {
            fn_71000a1c60(&value);
            fn_71000a18d4(&value, type, object, false);
        }
    }
};

static inline UnkNavMeshManager* UnkNavManager() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* m = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return g_unk_71726a4510;
}

// CLEANUP(steering): barrier: keeps the addresses of the two callbacks in registers across the calls
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710038eae4(UnkTimer* timer) {
    UnkMoveToLastKnown_l38eae4* self = reinterpret_cast<UnkMoveToLastKnown_l38eae4*>(timer);
    ReflectedObject* component = static_cast<ReflectedObject*>(self->owner->field_0x240);
    self->ai = component && fn_710009d50c(component->refl_GetDynamicClass(), fn_71010f6b50())
                   ? reinterpret_cast<UnkTargetAI_l38eae4*>(component)
                   : nullptr;
    self->field_0x45 = false;

    UnkLastKnownQuery_l38eae4 query_storage;
    UnkNavQuery* query = reinterpret_cast<UnkNavQuery*>(&query_storage);
    fn_710028659c(query);
    {
        CVector2D position;
        const base::math::Vector3 origin = fn_7100d7c7a0(reinterpret_cast<const UnkEntityCollided*>(self->owner));
        fn_710007b430(&position, reinterpret_cast<const CVector3D*>(&origin));
        fn_7100286920(query, &position, 0xffff, 0xff);
    }
    {
        CVector2D goal;
        const base::math::Vector3 target = reinterpret_cast<const base::math::Vector3&>(self->ai->last_known);
        fn_710007b430(&goal, reinterpret_cast<const CVector3D*>(&target));
        fn_7100286964(query, &goal, 0xffff, nullptr);
    }
    InitNavQueryFromActor(reinterpret_cast<UnkStruct_7100286798*>(&query_storage),
                          reinterpret_cast<UnkActor_7100286798*>(self->owner));

    if (fn_7100ebfa6c(UnkNavManager(), query, &self->path) && self->path.found) {
        UnkLastKnownCallback_l38eae4* arrived = &self->arrived;
        // Keeps the callback's address a value of its own across the calls.
        asm("" : "+r"(arrived));
        UnkGotoParams_l38eae4 params;
        UnkPointTarget_l38eae4 point(self->ai->last_known);
        params.speed = 1.0f;
        params.has_speed = true;
        params.field_0x38 = self->field_0x38;
        params.has_field_0x38 = true;
        if (self->ai && self->ai->field_0x1610) {
            params.field_0x3d = self->ai->field_0x1610->field_0xc5;
            params.has_field_0x3d = true;
        }
        UnkLastKnownCallback_l38eae4* callback = &params.callback;
        // The same for the request's.
        asm("" : "+r"(callback));
        params.path = &self->path;
        params.has_path = true;
        params.field_0x3f = self->field_0x44;
        params.has_field_0x3f = true;
        params.has_value = true;
        params.SetValue(fn_7100701c54(), &point);

        params.field_0x69 = true;
        params.has_field_0x69 = true;
        arrived->Bind(self, fn_710038efdc);
        *callback = *arrived;
        params.has_callback = true;
        fn_71006f4b0c(self->owner->field_0x298, &params, 1);
    }
    fn_7100286624(reinterpret_cast<UnkStruct_7100286624*>(&query_storage));
}
