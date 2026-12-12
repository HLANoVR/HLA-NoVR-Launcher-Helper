#!/bin/sh
set -eu
helper=$(realpath "$1")
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cp "$helper" "$work/helper"
helper="$work/helper"
cd "$work"
unset DISPLAY
app=HLA-NoVR-Launcher-Linux
printf 'original' > "$app"
status=0
timeout 3 "$helper" update || status=$?
test "$status" -eq 1
test "$(cat "$app")" = original
touch "$app.update"
status=0
timeout 3 "$helper" update || status=$?
test "$status" -eq 1
test "$(cat "$app")" = original
printf '#!/bin/sh\necho launched > marker\n' > "$app.update"
(cd / && timeout 3 "$helper" update)
test "$(cat marker)" = launched
test ! -e "$app.update"
