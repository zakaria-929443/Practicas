#!/bin/bash
# Banco de pruebas P4 (autocontenido). Uso: bash run_tests.sh [desde] [hasta]  (por defecto 0 50)
# Por tandas para no saturar:  bash run_tests.sh 0 10   luego  bash run_tests.sh 11 20 ...
set -u
cd "$(dirname "$0")"
desde="${1:-0}"; hasta="${2:-50}"
echo "Compilando (anuncio.cpp fecha.cpp practica4.cpp)..."
g++ -std=c++11 anuncio.cpp fecha.cpp practica4.cpp -o practica4 || { echo "ERROR DE COMPILACION"; exit 1; }
echo "Compila OK."
ok=0; ko=0; fallos=""
for num in $(seq "$desde" "$hasta"); do
  i=$(printf "%02d" "$num"); d="caso_$i"; [ -d "$d" ] || continue
  ( cd "$d" && ../practica4 )
  if diff <(tr -d '\r' < "$d/esperada.txt") <(tr -d '\r' < "$d/salida.txt") >/dev/null 2>&1; then
    echo "caso_$i: OK"; ok=$((ok+1))
  else
    echo "caso_$i: FALLA  v--- primeras diferencias ---v"
    diff <(tr -d '\r' < "$d/esperada.txt") <(tr -d '\r' < "$d/salida.txt") | head -12
    ko=$((ko+1)); fallos="$fallos $i"
  fi
done
echo "---------------------------------------------"
echo "RESULTADO ($desde..$hasta):  OK=$ok   FALLAN=$ko"
[ -n "$fallos" ] && echo "Casos que fallan:$fallos"
