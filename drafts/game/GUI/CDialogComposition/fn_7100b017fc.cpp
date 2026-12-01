#include "types.h"

struct UnkMissionLogTarget_ovb0079;
struct UnkGuiEvent;

extern char g_unk_7101a9a1b8[];
void CDialogComposition_PassEventToLabelOrClosePage(UnkMissionLogTarget_ovb0079* target, UnkGuiEvent* gui_event);

struct UnkFunctionBase_7100b017fc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
};

struct UnkBoundMethod_7100b017fc {
    char* vtable; // 0x00
    void (*field_0x8)(UnkMissionLogTarget_ovb0079*, UnkGuiEvent*); // 0x08
    u64 field_0x10; // 0x10
    UnkMissionLogTarget_ovb0079* field_0x18; // 0x18
};

struct UnkFunction_7100b017fc {
    UnkBoundMethod_7100b017fc field_0x0; // 0x00
    UnkFunctionBase_7100b017fc* field_0x20; // 0x20

    UnkFunction_7100b017fc(UnkMissionLogTarget_ovb0079* target,
                           void (*method)(UnkMissionLogTarget_ovb0079*, UnkGuiEvent*)) {
        field_0x0.vtable = g_unk_7101a9a1b8 + 0x10;
        field_0x0.field_0x8 = method;
        field_0x0.field_0x10 = 0;
        field_0x0.field_0x18 = target;
        field_0x20 = reinterpret_cast<UnkFunctionBase_7100b017fc*>(&field_0x0);
    }
    ~UnkFunction_7100b017fc() {
        if (&field_0x0 == static_cast<void*>(field_0x20))
            field_0x20->vf_0x20();
        else if (field_0x20)
            field_0x20->vf_0x28();
    }
};

void fn_7100b026cc(UnkMissionLogTarget_ovb0079* self, int* kind, UnkFunction_7100b017fc* function, void* arg,
                   int priority);

void fn_7100b017fc(UnkMissionLogTarget_ovb0079* self) {
    int kind = 0x11;
    if (self) {
        UnkFunction_7100b017fc function(self, &CDialogComposition_PassEventToLabelOrClosePage);
        fn_7100b026cc(self, &kind, &function, nullptr, 2);
    }
    kind = 0x12;
    if (self) {
        UnkFunction_7100b017fc function(self, &CDialogComposition_PassEventToLabelOrClosePage);
        fn_7100b026cc(self, &kind, &function, nullptr, 2);
    }
}
