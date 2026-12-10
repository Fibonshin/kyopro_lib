DIR=debug
N="${3:-1000}"
INPUT_DIR="${DIR}/inputs"

if [[ -z "$1" || -z "$2" ]]; then
    echo "Usage: $0 <main> <naive> [N]"
    exit 1
fi

mkdir -p "$DIR"
rm -rf "$INPUT_DIR"
mkdir -p "$INPUT_DIR"

g++-15 -std=gnu++23 -O2 "$1".cpp -o "$DIR/main"
g++-15 -std=gnu++23 -O2 "$2".cpp -o "$DIR/naive"

python3 "$DIR/generate_batch.py" "$N" "$INPUT_DIR" || exit 1
echo "[First Input]"
cat "$INPUT_DIR/1.in"
echo

ok=true

for ((i=1; i<=N; i++)); do
    echo -ne "\rRunning test $i/$N..."

    input="$INPUT_DIR/$i.in"

    ./"$DIR/main" < "$input" > "$DIR/wa.txt"
    ./"$DIR/naive" < "$input" > "$DIR/ac.txt"

    if ! diff -q "$DIR/wa.txt" "$DIR/ac.txt" > /dev/null; then
        echo
        echo "Found at test #$i"
        echo
        echo "[Input]"
        cat "$input"
        echo
        echo -e "\033[31m[WA]\033[0m"
        cat "$DIR/wa.txt"
        echo
        echo -e "\033[32m[AC]\033[0m"
        cat "$DIR/ac.txt"
        echo

        ok=false
        break
    fi
done

if $ok; then
    echo "All $N tests passed!"
fi

rm -f "$DIR/main" "$DIR/naive"
rm -rf "$INPUT_DIR"
