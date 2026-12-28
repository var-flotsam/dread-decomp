// Copies of fn_71002fd814 (src/game/CAbilityEnergyWave/fn_71002fd814.cpp) for other types, with their own callees and data (they name their own callees, data and strings; the comments describe the original): fn_71008397f4, fn_7100723cf0, fn_7100723e20, fn_710072b9e0, fn_71007ba354, fn_710115a9e8.
// Gives the holder a weak reference when it has none or the one it has lost its target: the holder's
// handle is made to refer to the weak handle of the object fn_7100303054 finds in the owner (a
// refl_FindTyped instantiation, src/reflection_statics/), or to nothing when there is no such object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAINavigationComponent.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CBillboardCollisionComponent.h"
#include "game/UnkTU357.h"
#include "game_s2/WeakHandle.h"

struct UnkHolder_71008397f4 {
    WeakHandle* field_0x0;
};

UnkWeakTarget* fn_710072bca8(void* owner);
UnkWeakTarget* fn_71007bb354(void* owner);
void fn_71008397f4(void* owner, UnkHolder_71008397f4* holder) {
    if (!holder->field_0x0 || !holder->field_0x0->target) {
        UnkWeakTarget* target = fn_7100302014(owner);
        WeakHandle* handle = target ? GetWeakHandle(target) : nullptr;
        AssignRef(&holder->field_0x0, handle);
    }
}

void fn_7100723cf0(void* owner, UnkHolder_71008397f4* holder) {
    if (!holder->field_0x0 || !holder->field_0x0->target) {
        UnkWeakTarget* target = fn_7100726598(owner);
        WeakHandle* handle = target ? GetWeakHandle(target) : nullptr;
        AssignRef(&holder->field_0x0, handle);
    }
}

void fn_7100723e20(void* owner, UnkHolder_71008397f4* holder) {
    if (!holder->field_0x0 || !holder->field_0x0->target) {
        UnkWeakTarget* target = fn_7100286ad4(owner);
        WeakHandle* handle = target ? GetWeakHandle(target) : nullptr;
        AssignRef(&holder->field_0x0, handle);
    }
}

void fn_710072b9e0(void* owner, UnkHolder_71008397f4* holder) {
    if (!holder->field_0x0 || !holder->field_0x0->target) {
        UnkWeakTarget* target = fn_710072bca8(owner);
        WeakHandle* handle = target ? GetWeakHandle(target) : nullptr;
        AssignRef(&holder->field_0x0, handle);
    }
}

void fn_71007ba354(void* owner, UnkHolder_71008397f4* holder) {
    if (!holder->field_0x0 || !holder->field_0x0->target) {
        UnkWeakTarget* target = fn_71007bb354(owner);
        WeakHandle* handle = target ? GetWeakHandle(target) : nullptr;
        AssignRef(&holder->field_0x0, handle);
    }
}

void fn_710115a9e8(void* owner, UnkHolder_71008397f4* holder) {
    if (!holder->field_0x0 || !holder->field_0x0->target) {
        UnkWeakTarget* target = fn_71006f4a30(owner);
        WeakHandle* handle = target ? GetWeakHandle(target) : nullptr;
        AssignRef(&holder->field_0x0, handle);
    }
}
