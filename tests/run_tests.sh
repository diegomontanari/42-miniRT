#!/bin/bash
# Run from anywhere:  ./tests/run_tests.sh
# Builds the project, then runs every automatic check.

cd "$(dirname "$0")/.." || exit 1
FAIL=0
ok() { printf '  \033[32mOK\033[0m    %s\n' "$1"; }
ko() { printf '  \033[31mFAIL\033[0m  %s\n' "$1"; FAIL=$((FAIL + 1)); }

echo "== 1. Build (-Wall -Wextra -Werror)"
if make > /tmp/minirt_build.log 2>&1 && [ -x ./miniRT ]; then
	ok "make"
else
	ko "make: see /tmp/minirt_build.log"
	grep -E "error" /tmp/minirt_build.log | grep -v "mlx-test" | head -5
	exit 1
fi

echo "== 2. Unit tests (tests/test_*.c)"
OBJS=$(find objs -name '*.o' ! -name main.o)
for t in tests/test_*.c; do
	name=$(basename "$t" .c)
	if ! cc -std=gnu17 -Wall -Wextra -Werror -Iincludes -Ilibft/INC "$t" \
		$OBJS libft/libft.a minilibx-linux/libmlx.a -lXext -lX11 -lm \
		-o "/tmp/$name" 2> "/tmp/$name.log"; then
		ko "$name does not compile (see /tmp/$name.log)"
		continue
	fi
	if "/tmp/$name" > "/tmp/$name.out" 2>&1 && ! grep -q FAIL "/tmp/$name.out"; then
		ok "$name"
	else
		ko "$name"
		grep FAIL "/tmp/$name.out" | sed 's/^/          /'
	fi
done

echo "== 3. Wrong scenes must be rejected with 'Error' (exit != 0)"
for f in scenes/errors/*.rt; do
	out=$(./miniRT "$f" 2>&1 > /dev/null); r=$?
	if [ $r -ne 0 ] && [[ $out == Error* ]]; then ok "$f"; else ko "$f (exit=$r)"; fi
done

echo "== 4. Wrong command lines"
check_bad() {
	out=$("$@" 2>&1 > /dev/null); r=$?
	if [ $r -ne 0 ] && [[ $out == Error* ]]; then ok "$LABEL"; else ko "$LABEL (exit=$r)"; fi
}
LABEL="no argument";         check_bad ./miniRT
LABEL="two arguments";       check_bad ./miniRT scenes/test.rt scenes/subject.rt
LABEL="file does not exist"; check_bad ./miniRT scenes/does_not_exist.rt
LABEL="wrong extension";     check_bad ./miniRT Makefile

echo "== 5. Valid scenes open the window (closed by timeout after 1 s)"
if [ -z "$DISPLAY" ]; then
	echo "  (skipped: no DISPLAY, the window cannot open here)"
else
	for f in scenes/test.rt scenes/subject.rt scenes/subject_crlf.rt; do
		[ -f "$f" ] || continue
		timeout 1 ./miniRT "$f" > /dev/null 2>&1; r=$?
		if [ $r -eq 124 ]; then ok "$f"; else ko "$f (exit=$r)"; fi
	done
fi

echo "== 6. Leaks on the error paths (valgrind)"
if ! command -v valgrind > /dev/null; then
	echo "  (skipped: valgrind is not installed)"
else
	for f in scenes/errors/*.rt; do
		if valgrind -q --leak-check=full --errors-for-leak-kinds=definite \
			--error-exitcode=42 ./miniRT "$f" > /dev/null 2>&1; [ $? -eq 42 ]; then
			ko "$f leaks"
		else
			ok "$f"
		fi
	done
fi

echo
if [ $FAIL -eq 0 ]; then
	printf '\033[32mAll checks passed.\033[0m\n'
else
	printf '\033[31m%d check(s) failed.\033[0m\n' "$FAIL"
fi
exit $((FAIL != 0))