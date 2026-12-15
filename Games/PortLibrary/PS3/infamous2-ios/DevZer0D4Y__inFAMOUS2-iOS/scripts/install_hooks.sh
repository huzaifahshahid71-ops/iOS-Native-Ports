#!/bin/sh
# Installs scripts/check_private.sh as this repository's pre-commit hook.
set -e
root=$(git rev-parse --show-toplevel)
printf '#!/bin/sh\nexec "$(git rev-parse --show-toplevel)/scripts/check_private.sh"\n' > "$root/.git/hooks/pre-commit"
chmod +x "$root/.git/hooks/pre-commit" "$root/scripts/check_private.sh"
echo "pre-commit hook installed"
