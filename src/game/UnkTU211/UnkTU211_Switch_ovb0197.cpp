// Unit 211 of tools/tu_map.py (no name hint): dispatches a request on its kind (0 to 10) to the player of the matching track at a fixed offset of the track block (fn_710019199c, fn_71001922b0 or fn_7100191d40); kind 4 also records its mode in the block.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkKeyRequest_b0197.h"
#include "game/UnkTU211.h"
#include "types.h"

struct UnkKeyPlayer_b0197;
struct UnkKeyTracks_b0197 {
    u8 pad_0x0[0x48];
    u8 field_0x48[0x20];
    u8 field_0x68[0x28];
    u8 field_0x90[0x28];
    u8 field_0xb8[0x28];
    u8 field_0xe0[0x28];
    u8 field_0x108[0x28];
    u8 field_0x130[0x28];
    u8 field_0x158[0x20];
    u8 field_0x178[0x20];
    u8 field_0x198[0x20];
    u8 field_0x1b8[0x20];
    u8 pad_0x1d8[0x348 - 0x1d8];
    u32 state_0x348;
};

u64 fn_71001922b0(UnkKeyPlayer_b0197* self, const UnkKeyRequest_b0197* request, void* track, void* owner);

u64 fn_7100190a8c(UnkKeyPlayer_b0197* self, const UnkKeyRequest_b0197* request, UnkKeyTracks_b0197* tracks) {
    switch (request->kind_0x0) {
    case 0:
        return fn_710019199c(self, request, tracks->field_0x48);
    case 1:
        return fn_71001922b0(self, request, tracks->field_0x68, nullptr);
    case 2:
        return fn_71001922b0(self, request, tracks->field_0x90, nullptr);
    case 3:
        return fn_71001922b0(self, request, tracks->field_0xb8, nullptr);
    case 4: {
        u64 r = fn_71001922b0(self, request, tracks->field_0xe0, nullptr);
        tracks->state_0x348 = request->mode_0x4 == 2 ? 2 : 1;
        return r;
    }
    case 5:
        return fn_71001922b0(self, request, tracks->field_0x108, tracks);
    case 6:
        return fn_71001922b0(self, request, tracks->field_0x130, nullptr);
    case 7:
        return fn_710019199c(self, request, tracks->field_0x158);
    case 8:
        return fn_7100191d40(self, request, tracks->field_0x178);
    case 9:
        return fn_710019199c(self, request, tracks->field_0x198);
    case 10:
        return fn_7100191d40(self, request, tracks->field_0x1b8);
    default:
        return 0;
    }
}
