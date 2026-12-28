// Unit 1524 (CSwifterSpawnGroupComponent): turns every member of the group toward its side and moves it
// onto the matching "L<n>"/"R<n>" sphincter node of the group's model.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string>

#include "base/global/CRntString.h"
#include "base/global/timeline/CEvent.h"
#include "game/CActorComponent.h"
#include "game/CBatalloonAIComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;

// The side angle (degrees) and the side offset.
extern f32 g_unk_7101a8bf50;
extern f32 g_unk_7101a8bf54;

struct UnkSwifterVec_la128f0 {
    f32 x;
    f32 y;
    f32 z;

    UnkSwifterVec_la128f0(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}
};

// The member's transform: position at slot 0xd0, rotation at slot 0xd8.
struct UnkSwifterTransform_la128f0 {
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
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void SetPosition(const UnkSwifterVec_la128f0* pos, bool notify);  // 0xd0
    virtual void SetRotation(const UnkSwifterVec_la128f0* rot, bool notify);  // 0xd8
};

struct UnkSwifterComponent_la128f0 {
    u8 pad_0x0[0x18];
    UnkSwifterTransform_la128f0* transform;  // 0x18
};

struct UnkSwifterActor_la128f0 {
    u8 pad_0x0[0x10];
    UnkSwifterComponent_la128f0* component;  // 0x10
};

struct UnkSwifterMember_la128f0 {
    u8 pad_0x0[0x40];
};

struct UnkSwifterOwner_la128f0 {
    u8 pad_0x0[0x228];
    void* model;  // 0x228
};

struct UnkSwifterSpawnGroup_la128f0 {
    u8 pad_0x0[0x30];
    UnkSwifterOwner_la128f0* owner;  // 0x30
    u8 pad_0x38[0x30];
    UnkSwifterMember_la128f0* members;  // 0x68
    u32 member_count;                   // 0x70
    u8 pad_0x74[0x3ac];
    u32 left_side;  // 0x420
};
static_assert(__builtin_offsetof(UnkSwifterSpawnGroup_la128f0, left_side) == 0x420, "layout");

// An empty string (fn_710007e6c4).
struct UnkNodeName_la128f0 {
    u8 str[0x30];

    CRntString* Str() { return reinterpret_cast<CRntString*>(str); }
    UnkNodeName_la128f0() { fn_710007e6c4(this); }
    ~UnkNodeName_la128f0() { CRntString_Destroy(Str()); }
    void Assign(const CRntString& text) { CRntString_Assign(Str(), &text); }
    void Append(const CRntString& text) { CRntString_Append(Str(), &text); }
};

void fn_7100a128f0(UnkSwifterSpawnGroup_la128f0* self) {
    UnkNodeName_la128f0 name;
    UnkSwifterVec_la128f0 pos(0.0f, 0.0f, 0.0f);
    u32 index = 1;
    for (UnkSwifterMember_la128f0 *member = self->members, *end = member + self->member_count; member != end;
         ++member) {
        UnkSwifterActor_la128f0* actor = reinterpret_cast<UnkSwifterActor_la128f0*>(
            *fn_71003df2d0(reinterpret_cast<UnkSwifterMember_ovb0114*>(member)));
        UnkSwifterComponent_la128f0* component = actor ? actor->component : nullptr;
        f32 offset;
        f32 angle;
        if (self->left_side) {
            name.Assign(CRntString("L0"));
            angle = g_unk_7101a8bf54;
            offset = -g_unk_7101a8bf50;
        } else {
            name.Assign(CRntString("R0"));
            angle = -g_unk_7101a8bf54;
            offset = g_unk_7101a8bf50;
        }
        name.Append(CRntString(std::to_string(index).c_str()));
        CRntString_AppendCString(name.Str(), "_Sphincter_SKN");
        {
            UnkSwifterTransform_la128f0* transform = component->transform;
            UnkSwifterVec_la128f0 rotation(0.0f, angle * 0.017453292f, 0.0f);
            index++;
            transform->SetRotation(&rotation, false);
        }
        void* model = self->owner->model;
        bool found;
        {
            u64 key;
            fn_7100066630(&key, name.Str());
            found = fn_710117364c(model, &key, reinterpret_cast<UnkGrappleAnswer_b50*>(&pos));
        }
        if (found) {
            pos.x = offset + pos.x;
            component->transform->SetPosition(&pos, false);
        }
        fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(component), false);
    }
}
