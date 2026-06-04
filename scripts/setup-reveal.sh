#!/usr/bin/env bash
# Installe Reveal.js via npm et crée le lien ./reveal.js → node_modules/reveal.js
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "${ROOT}"

if [[ -s "${HOME}/.nvm/nvm.sh" ]]; then
  # shellcheck source=/dev/null
  . "${HOME}/.nvm/nvm.sh"
fi

npm install
echo "OK — thème dracula : reveal.js/dist/theme/dracula.css"
