// XAudio in default.xex, media 7A2F4667, version 0.0.0.7.
#include "ac2_pch.h"
#include <cstdlib>

REX_EXTERN(__imp__KeSetEvent);
REX_EXTERN(__imp__KeResetEvent);

namespace {
// XAudio reuses event storage. Guest stores initialize the dispatcher header
// without updating the runtime's existing event at the same guest address.
void SyncAudioEvent(PPCContext& ctx, u8* base, u32 event) {
  if (!event || std::getenv("AC2_DISABLE_AUDIO_SYNC")) return;
  const PPCContext saved = ctx;
  ctx.r3.u64 = event;
  if (REX_LOAD_U32(event + 4)) {
    ctx.r4.u64 = 0;
    ctx.r5.u64 = 0;
    __imp__KeSetEvent(ctx, base);
  } else {
    __imp__KeResetEvent(ctx, base);
  }
  ctx = saved;
}
}  // namespace

REX_EXTERN(__imp__sub_83212828);
REX_HOOK_RAW(sub_83212828) {
  __imp__sub_83212828(ctx, base);
  SyncAudioEvent(ctx, base, ctx.r3.u32);
}

// Shutdown signals the stop event, unregisters the audio client, then
// clears the event by writing zero directly to the header's signal state.
REX_EXTERN(__imp__sub_83212AB0);
REX_HOOK_RAW(sub_83212AB0) {
  const u32 client = ctx.r3.u32;
  __imp__sub_83212AB0(ctx, base);
  SyncAudioEvent(ctx, base, REX_LOAD_U32(client + 48));
}
