// CSpawnPointComponent's unit: copies a link into the component's link at +0x60 (its key, its state and its
// resolved handle), resolving both first when the actor is active.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "game/CGameLink.h"
#include "game/CSpawnPointComponent.h"
#include "game_s2/WeakHandle.h"

struct UnkLinkOwner_l127834 {
    u8 pad_0x0[0x1b2];
    bool field_0x1b2;
};

// A link's resolved handle, assigned out of line.
struct UnkLinkHandle_l127834 {
    base::CountedRef handle;

    UnkLinkHandle_l127834& operator=(const UnkLinkHandle_l127834& other) {
        fn_7100234f78(&handle, &other.handle);
        return *this;
    }

    static UnkLinkHandle_l127834& Of(CGameLink<CActor>& link) {
        return reinterpret_cast<UnkLinkHandle_l127834&>(link.handle);
    }
};

static bool IsGone(const CGameLink<CActor>& link) {
    return link.state == 2 && !link.Target();
}

static void Resolve(CGameLink<CActor>& link, OwnedErasedValueVector& path) {
    {
        UnkRefPtr ref = fn_710023b580(&path);
        fn_7100234f78(&link.handle, reinterpret_cast<const base::CountedRef*>(&ref));
    }
    link.state = 2;
}

void fn_7101127834(CSpawnPointComponent* self, CGameLink<CActor> other) {
    CGameLink<CActor>& mine = self->field_0x60;
    if (IsGone(mine) || IsGone(other))
        return;
    auto* owner = static_cast<UnkLinkOwner_l127834*>(self->field_0x18);
    if (mine.state != 0 && owner->field_0x1b2) {
        OwnedErasedValueVector& other_path = other.path;
        if (other.state != 0) {
            if (mine.state == 1)
                Resolve(mine, mine.path);
            if (other.state == 1)
                Resolve(other, other_path);
        }
    }
    UnkLinkHandle_l127834::Of(mine) = UnkLinkHandle_l127834::Of(other);
    mine.state = other.state;
    fn_710023b29c(&mine.path, &other.path);
}
