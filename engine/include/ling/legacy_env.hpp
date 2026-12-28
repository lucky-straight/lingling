// legacy_env.hpp — refuse to start with settings from before the rename.
//
// Until 2026-12 the engine read AGA_* environment variables; it now reads
// LING_*. A leftover AGA_ variable would be ignored without a word, which can
// drop a setting or start the server without its API token, so the binaries
// stop instead and name the variable to rename. Values are never printed.
#pragma once

#include <cstdio>
#include <cstring>

extern char** environ;

namespace ling {

// Returns true (after printing one line per variable) if any AGA_* is set.
inline bool reject_legacy_env(const char* prog) {
  bool found = false;
  for (char** e = environ; e && *e; ++e) {
    if (std::strncmp(*e, "AGA_", 4) != 0) continue;
    const char* eq = std::strchr(*e, '=');
    const int n = eq ? int(eq - *e) : int(std::strlen(*e));
    std::fprintf(stderr, "%s: %.*s is no longer read; rename it to LING_%.*s\n",
                 prog, n, *e, n - 4, *e + 4);
    found = true;
  }
  return found;
}

}  // namespace ling
