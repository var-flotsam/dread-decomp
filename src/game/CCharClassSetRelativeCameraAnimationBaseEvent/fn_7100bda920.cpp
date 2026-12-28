// Describes an object's settings in a property bag and hands the bag to a manager-owned
// receiver.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/PropertyBagS7.h"
#include "game/CCameraComponent.h"
#include "game/UnkGameManager.h"


struct UnkHandle_7100bda920 {
    void* ptr;
};

struct UnkObj_7100bda920 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void* vf_0x20(UnkHandle_7100bda920* handle);
    u8 unk_0x8[0x10];
    bool bRawChange;
    f32 fInitInterpTime;
    f32 fExitInterpTime;
    UnkBagName* field_0x28;
    bool bExitInterpStoringValues;
    UnkBagName* field_0x38;
    UnkBagName* field_0x40;
    bool bHideGUI;
    bool bInitialInterp;
    bool bInvertSide;
    bool bInvertAng;
    u32 iIniFrame;
    f32 fInitInterpFactor;
    bool bExitWantsToForceEntitiesInFOV;
    bool bResetInterpOnPossess;
    f32 fDuration;
    bool bReplaceCurrentCameraAnimation;
    UnkBagName* field_0x60;
    bool bUpdateGoalParamsOnExitInterpolation;
    bool bLoopAnim;
    bool bUseRelativeAnimTime;
    bool bUseBoundaries;
};


void fn_7100bda920(UnkObj_7100bda920* self, UnkHandle_7100bda920* handle) {
    if (!handle->ptr)
        return;
    CCameraComponent* receiver = fn_7100defcec(g_unk_7101d47310);
    if (!receiver)
        return;
    PropertyBag bag;
    fn_710033187c(&bag, GameManagerIdTable().field_0xeb0, self->fDuration);
    fn_710050f4ac(&bag, GameManagerIdTable().field_0xf58, self->bExitInterpStoringValues);
    fn_710033187c(&bag, GameManagerIdTable().field_0xf60, self->fExitInterpTime);
    fn_710050e4dc(&bag, GameManagerIdTable().field_0xf70, UseBagName(self->field_0x28));
    fn_710050f4ac(&bag, GameManagerIdTable().field_0xf78, self->bExitWantsToForceEntitiesInFOV);
    fn_710050f4ac(&bag, GameManagerIdTable().field_0x1370, self->bHideGUI);
    fn_7100aa3b9c(&bag, GameManagerIdTable().field_0x1448, self->iIniFrame);
    fn_710033187c(&bag, GameManagerIdTable().field_0x1488, self->fInitInterpFactor);
    fn_710033187c(&bag, GameManagerIdTable().field_0x1490, self->fInitInterpTime);
    fn_710050f4ac(&bag, GameManagerIdTable().field_0x14e8, self->bInvertAng);
    fn_710050f4ac(&bag, GameManagerIdTable().field_0x14f0, self->bInvertSide);
    fn_710050f4ac(&bag, GameManagerIdTable().field_0x1d40, !self->bInitialInterp || self->bRawChange);
    fn_710050f4ac(&bag, GameManagerIdTable().field_0x1dd0, self->bReplaceCurrentCameraAnimation);
    fn_710050f4ac(&bag, GameManagerIdTable().field_0x1de0, self->bResetInterpOnPossess);
    fn_710050e4dc(&bag, GameManagerIdTable().field_0x21d0, UseBagName(self->field_0x38));
    fn_710050e4dc(&bag, GameManagerIdTable().field_0xf10, UseBagName(self->field_0x40));
    fn_710050f4ac(&bag, GameManagerIdTable().field_0x2458, self->bUpdateGoalParamsOnExitInterpolation);
    fn_710050f4ac(&bag, GameManagerIdTable().field_0x1680, self->bLoopAnim);
    fn_710050f4ac(&bag, GameManagerIdTable().field_0x510, self->bUseRelativeAnimTime);
    fn_710050f4ac(&bag, GameManagerIdTable().field_0x508, self->bUseBoundaries);
    fn_710050e4dc(&bag, GameManagerIdTable().field_0x7d8, UseBagName(self->field_0x60));
    fn_71010e560c(receiver, &bag, handle->ptr, self->vf_0x20(handle), UnkBagPair(), UnkBagPair());
}
