// Metal renderer options Assassin's Creed II uses on every host.
#pragma once

#include <cstdlib>
#include <string>

namespace ac2 {

// Prebuild recorded pipelines in both modes. For unseen effects the default
// waits for an accurate draw. Background compilation may use a stand-in.
// Explicit developer options follow the saved preference.
inline constexpr bool kBackgroundByDefault = false;

inline void ConfigureShaders(bool background = kBackgroundByDefault) {
  std::string options = "--async_shader_compilation=";
  options += background ? "true" : "false";
  // Reusing visibility results makes the Abstergo corridor flash even at rest.
  options += " --metal_prebuild_stored_pipelines=true --occlusion_query=strict";
  if (const char* given = std::getenv("REX_METAL_OPTIONS"); given && *given) {
    options += std::string(" ") + given;
  }
  setenv("REX_METAL_OPTIONS", options.c_str(), 1);
}

}  // namespace ac2
