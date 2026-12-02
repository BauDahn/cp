#!/usr/bin/env bash
# Uso: ./run.sh <test> [seed]
# Compila solución e interactor y las conecta con un coproc.
cd "$(dirname "$0")" || exit 2
test="${1:?uso: ./run.sh <test> [seed]}"
seed="${2:-1}"

g++ -O2 -std=c++17 -o sol main.cpp || exit 2
g++ -O2 -std=c++17 -o interactor interactor.cpp || exit 2

coproc SOL { ./sol; }
./interactor "$test" "$seed" <&"${SOL[0]}" >&"${SOL[1]}"
rc=$?
wait "$SOL_PID" 2>/dev/null
exit $rc
