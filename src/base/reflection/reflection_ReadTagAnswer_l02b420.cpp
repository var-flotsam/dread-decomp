// Unit 36 of tools/tu_map.py (the NFP worker): the state handler that reads a tag's answer once the
// worker's answer event fired, then stores the outcome and moves the machine to state 8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include <nn/os.h>

#include "../../base/UnkUnit36/UnkUnit36_Nfp.h"
#include "game/UnkTU36.h"
#include "types.h"

struct UnkUnit36Table;
bool fn_710002d328(UnkUnit36Table* self, f32* out, u32 skip);

// The tag info block the worker fills in and the machine keeps a copy of.
struct UnkUnit36TagInfo {
    u8 unk_0x0[4];
    u16 type;  // 0x4
    u8 unk_0x6[0x3a];
};

// The words of the request block g_unk_7101d4f508 this handler uses.
struct UnkUnit36TagRequest {
    u8 event[0x28];  // nn::os::EventType
    s32 state;  // 0x28
    s32 status;  // 0x2c
    u8 unk_0x30[8];
    u32 result;  // 0x38
    u8 unk_0x3c[0xec];
    UnkUnit36TagInfo info;  // 0x128
};

// The words of the state machine g_unk_7101a19948 this handler uses.
struct UnkUnit36TagMachine {
    s32 state;
    u8 unk_0x4[4];
    u32 result;  // 0x8
    u8 unk_0xc[0x34];
    u8 field_0x40[0x58];
    UnkUnit36TagInfo info;  // 0x98
    u8 field_0xd8[0x140];
    u64 field_0x218;
    void* field_0x220[27];
    u32 kind;  // 0x2f8
};
static_assert(__builtin_offsetof(UnkUnit36TagMachine, kind) == 0x2f8, "");

// The worker's last result (an nn::Result) as a plain struct.
struct UnkUnit36Result {
    u32 value;
};

static inline UnkUnit36Result LastResult(UnkUnit36Static* worker) {
    return reinterpret_cast<UnkUnit36Result (*)(UnkUnit36Static*)>(fn_710002d320)(worker);
}

void fn_710002b420() {
    UnkUnit36TagRequest& request = reinterpret_cast<UnkUnit36TagRequest&>(g_unk_7101d4f508);
    if (!nn::os::TryWaitEvent(UnkUnit36RequestEvent(g_unk_7101d4f508)))
        return;
    UnkUnit36Static* worker = fn_710002cc34();
    UnkUnit36Result result = LastResult(worker);
    UnkUnit36TagMachine& machine = reinterpret_cast<UnkUnit36TagMachine&>(g_unk_7101a19948);
    memset(machine.field_0x40, 0, sizeof(machine.field_0x40));

    alignas(8) u32 code;
    u32 kind;
    bool valid;
    if (fn_710002d328(reinterpret_cast<UnkUnit36Table*>(worker), reinterpret_cast<f32*>(&code), 0x12) &&
        (code == 0 || (code & 0x3ffe00) == 0x12000)) {
        machine.info = request.info;
        valid = true;
        kind = 0xffff;
        switch (machine.info.type) {
        case 6:
            kind = 0;
            break;
        case 0x1d:
            kind = 1;
            break;
        case 0x365:
            kind = 2;
            break;
        case 0x366:
            kind = 3;
            break;
        case 0x37f:
            kind = 4;
            break;
        case 0x380:
            kind = 5;
            break;
        case 0x412:
            kind = 6;
            break;
        case 0x413:
            kind = 7;
            break;
        }
    } else {
        valid = false;
        kind = 0xffff;
        machine.info = UnkUnit36TagInfo();
    }
    machine.kind = kind;
    for (u32 i = 0; i < 27; ++i)
        machine.field_0x220[i] = nullptr;
    memset(machine.field_0xd8, 0, sizeof(machine.field_0xd8));

    s32 status;
    if (valid && kind == 0xffff) {
        request.state = machine.state;
        result = UnkUnit36Result{0x17073};
        status = 0x14;
    } else if (result.value == 0) {
        request.state = machine.state;
        status = 0xe;
    } else {
        const u64 error = result.value;
        switch (error & 0x3fffff) {
        case 0xf073:
            request.state = machine.state;
            status = 0x12;
            break;
        case 0x10073:
            request.state = machine.state;
            status = 0xf;
            break;
        case 0x11073:
            request.state = machine.state;
            status = 0x10;
            break;
        case 0x12073:
            request.state = machine.state;
            status = 0x11;
            break;
        default:
            request.state = machine.state;
            status = (error & 0x3fffff) == 0x13073 ? 0x13 : 0x17;
            break;
        }
    }
    request.status = status;
    request.result = result.value;
    machine.result = result.value;
    machine.state = 8;
    machine.field_0x218 = 0;
}
