// GUI::CMapMenuController's unit (tools/tu_map.py, the name from reflection): two handlers that query
// the object under +0x10 of +0xf0 (fn_7100a8f34c, kind 0) into a pair of string ids (built empty by
// fn_7100a8e07c, src/game_s7/fn_7100a8e07c.cpp; released when done), then refresh the controller
// (vf_0x20). fn_7100b477c4 reports the event handled.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkIdPair_b49.h"
#include "game/UnkTU1600.h"
#include "types.h"

struct UnkMapMenuSource {
    u8 pad_0x0[0x10];
    void* object;
};

struct UnkMapMenuControllerQ {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();  // refreshes
    u8 pad_0x8[0xe8];
    UnkMapMenuSource* source;  // 0xf0
};

// The query's result: the pair, value-initialized (the original clears it before constructing it).
struct UnkMapMenuQueryResult {
    UnkIdPair_b49 ids;
};

static inline void Query(UnkMapMenuControllerQ* self) {
    void* object = self->source ? self->source->object : nullptr;
    UnkMapMenuQueryResult result = UnkMapMenuQueryResult();
    fn_7100a8f34c(object, 0, &result.ids);
}

bool fn_7100b477c4(UnkMapMenuControllerQ* self) {
    Query(self);
    self->vf_0x20();
    return true;
}

void fn_7100b47190(UnkMapMenuControllerQ* self) {
    Query(self);
    self->vf_0x20();
}
