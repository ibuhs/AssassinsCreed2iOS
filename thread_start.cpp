// Assassin's Creed II GOTY, media 7A2F4667. ReXGlue 0.13.1 sets the
// initial host thread name before entering XAPI. A debug rename sent
// by the creator before then can race that same std::string assignment.
#include "ac2_pch.h"
#include <mutex>
#include <unordered_set>

namespace {
std::mutex lock;
std::unordered_set<u32> started;
}

REX_EXTERN(__imp__sub_82EB6900);
REX_HOOK_RAW(sub_82EB6900) {
  const u32 kthread = REX_LOAD_U32(ctx.r13.u32 + 256);
  const u32 id = REX_LOAD_U32(kthread + 332);
  {
    std::lock_guard guard(lock);
    started.insert(id);
  }
  __imp__sub_82EB6900(ctx, base);
}

REX_EXTERN(__imp__sub_82F05698);
REX_HOOK_RAW(sub_82F05698) {
  // Ignore only early debugger labels. Never block the creator of a
  // suspended thread. Self-renames and other exceptions pass through.
  if (ctx.r3.u32 == 0x406D1388 && ctx.r5.u32 == 4 && ctx.r6.u32 &&
      REX_LOAD_U32(ctx.r6.u32) == 0x1000) {
    const u32 target = REX_LOAD_U32(ctx.r6.u32 + 8);
    if (target != ~u32{0}) {
      std::lock_guard guard(lock);
      if (!started.contains(target)) return;
    }
  }
  __imp__sub_82F05698(ctx, base);
}
