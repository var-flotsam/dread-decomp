// CGooplotAIComponent (unit 851): hands the owner's effect sink a kind-3 parameter block, runs the
// behaviour-tree step, keeps only the owner's yaw, clears a list and counts a timer down.
// Names and layouts are placeholders.
#include "game/CAutsharpAIComponent.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "game/CCharClassGooplotAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkGooplotKind3Params_l59a234 {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    u8 field_0x18[13];
    u8 pad_0x25[3];
    u8 field_0x28[13];
    u8 pad_0x35[3];
    u32 kind;  // 0x38
    u8 pad_0x3c;
    u8 field_0x3d;

    UnkGooplotKind3Params_l59a234() : field_0xc(0), field_0x14(0), field_0x18(), field_0x28() {
        vtable = g_unk_7101a2e208 + 2;
        field_0x3d = 0;
        kind = 3;
    }
};

struct UnkGooplotNode_l59a234 {
    u8 pad_0x0[0x10];
    UnkGooplotNode_l59a234* next;
};

struct UnkGooplotAllocator_l59a234 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void Free(UnkGooplotNode_l59a234* node);
};

struct UnkGooplotList_l59a234 {
    u32 count;
    UnkGooplotNode_l59a234* head;
    UnkGooplotNode_l59a234* tail;
    UnkGooplotAllocator_l59a234* allocator;

    void Clear() {
        for (UnkGooplotNode_l59a234* node = head; node;) {
            UnkGooplotNode_l59a234* next = node->next;
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

struct UnkGooplotState_l59a234 {
    s32 timer;  // 0x147f8 of the component
    u8 pad_0x4[0xc];
    UnkGooplotList_l59a234 list;  // 0x10
    u8 pad_0x30[0x49];
    bool field_0x79;
    bool field_0x7a;
};

struct UnkGooplotOwner_l59a234 {
    u8 pad_0x0[0x38];
    u8 xform_0x38[0x40];  // the Transform (game/UnkXformNode.h), with its cache below
    base::math::Vector3 angle_0x78;
    base::math::Vector3 scale_0x84;
    u32 flags_0x90;
    u8 pad_0x94[0x218 - 0x94];
    UnkEffectSink* sink;  // 0x218
    u8 pad_0x220[0x3c0 - 0x220];
    bool field_0x3c0;  // set when the transform changed

    Transform* Xform() { return reinterpret_cast<Transform*>(xform_0x38); }
    base::math::Vector3 GetAngle() {
        if (!(flags_0x90 & 2)) {
            angle_0x78 = fn_7100079b18(Xform(), angle_0x78.z);
            flags_0x90 |= 2;
        }
        return angle_0x78;
    }
    void SetAngle(const base::math::Vector3& angle) {
        Xform()->SetAngle(angle);
        field_0x3c0 = true;
    }
};

struct UnkGooplotAI_l59a234 {
    u8 pad_0x0[0x30];
    UnkGooplotOwner_l59a234* owner;
    u8 pad_0x38[0x147f8 - 0x38];
    UnkGooplotState_l59a234 state;  // 0x147f8
};

void fn_710059a234(UnkGooplotAI_l59a234* self, void* arg) {
    if (UnkEffectSink* sink = self->owner->sink) {
        if (fn_71010cc3a4(sink) != 3) {
            UnkGooplotKind3Params_l59a234 params;
            fn_71010c7e6c(sink, &params, 1);
        }
    }
    fn_7100369d80(reinterpret_cast<UnkWarriorSend_b58*>(self), arg);
    UnkGooplotState_l59a234& state = self->state;
    const f32 yaw = self->owner->GetAngle().y;
    self->owner->SetAngle(base::math::Vector3(0.0f, yaw, 0.0f));
    state.list.Clear();
    state.field_0x7a = false;
    const s32 timer =
        state.timer - *reinterpret_cast<const s32*>(reinterpret_cast<const u8*>(&g_tunable_char_class_gooplot_ai_component) + 0x48);
    state.field_0x79 = timer > 1;
    state.timer = timer > 1 ? timer : 1;
}
