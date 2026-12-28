// Unit 347 (tools/tu_map.py, no name hint): a reflected function (fn_71002643b8) taking an object and
// a bool. When the bool is set it calls the object's vf_0x48 and, if the game manager's check
// fn_7100deabe4 holds, hands the object to the manager's +0x608 (fn_71011a2770) and to the manager
// (fn_7100dea774). Answers the empty status {0, 0, 2, 1}.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflValue.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkReleased_b61 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
};

void fn_7100dea774(UnkGameManager* self, void* object);

static inline void* ArgPtr_b61(UnkReflValue* arg) {
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_71002643b8(void*, char*, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    UnkReleased_b61* object = *static_cast<UnkReleased_b61**>(ArgPtr_b61(&a[0]));
    bool flag = *static_cast<const bool*>(ArgPtr_b61(&a[1]));
    if (flag) {
        UnkGameManagerSub_0x608* points = g_unk_7101d47310->field_0x608;
        object->vf_0x48();
        UnkGameManager* manager = g_unk_7101d47310;
        if (fn_7100deabe4(manager)) {
            fn_71011a2770(points, object);
            fn_7100dea774(manager, object);
        }
    }
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}
