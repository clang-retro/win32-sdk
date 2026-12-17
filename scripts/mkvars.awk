# Part of clang-retro win32-sdk.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#
# Used by build-nt-risc-sysroot.sh with: awk -v want=NAME -f mkvars.awk Makefile.am
# Print the expanded value of the Makefile.am variable WANT, one word per
# line. Automake conditionals are ignored: every assignment is read.
function expand(name,   v, n, i, w, out, sub_) {
  if (name in seen) return ""
  seen[name] = 1
  v = vars[name]; out = ""
  n = split(v, w, /[ \t]+/)
  for (i = 1; i <= n; i++) {
    if (w[i] == "") continue
    if (w[i] ~ /^\$\([A-Za-z0-9_]+\)$/) {
      sub_ = substr(w[i], 3, length(w[i]) - 3)
      out = out " " expand(sub_)
    } else out = out " " w[i]
  }
  delete seen[name]
  return out
}
{
  line = $0
  while (line ~ /\\$/ && (getline nxt) > 0) { sub(/\\$/, " ", line); line = line nxt }
  if (match(line, /^[A-Za-z0-9_]+[ \t]*\+?=/)) {
    name = line; sub(/[ \t]*\+?=.*/, "", name)
    val = line; sub(/^[A-Za-z0-9_]+[ \t]*\+?=/, "", val)
    if (line ~ /^[A-Za-z0-9_]+[ \t]*\+=/) vars[name] = vars[name] " " val
    else if (!(name in vars)) vars[name] = val
  }
}
END { n = split(expand(want), r, /[ \t]+/); for (i = 1; i <= n; i++) if (r[i] != "") print r[i] }
