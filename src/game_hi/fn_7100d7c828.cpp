// Asks the object's optional component at +0x2e8 to handle a key, with the mask of all timeline layers and -1
// parameter.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

static inline UnkTimelineComponent* Timeline(UnkActor* actor) {
    return static_cast<UnkTimelineComponent*>(actor->field_0x2e8);
}

static inline void AddDefault(UnkTimelineComponent* comp, const u64* key) {
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(comp, key, &mask.id, false, -1.0f);
}

void fn_7100d7c828(UnkActor* self, const u64* key, bool flag) {
    if (!Timeline(self))
        return;
    u64 copy = *key;  // fn_7100a2be94 gets its own copy of the key
    if (fn_7100a2be94(Timeline(self), &copy))
        return;
    if (flag)
        fn_7100a2b7b8(Timeline(self), key);
    if (fn_7100a2cfe8(Timeline(self), key))
        return;
    AddDefault(Timeline(self), key);
}
