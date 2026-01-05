#!/bin/bash

echo "=== Creating test files ==="
echo -e "apple fruit\nbanana yellow\ncherry red\nApple computer\npineapple sweet" > test1.txt
echo -e "grape fruit\nmelon green\nberry blue\nhello world\ntest pattern" > test2.txt
echo -e "apple\nbanana\nhello\npattern" > patterns.txt

echo "=== Testing all flags ==="

echo "1. -i (ignore case)"
./s21_grep -i apple test1.txt
echo

echo "2. -v (invert match)"
./s21_grep -v apple test1.txt
echo

echo "3. -c (count)"
./s21_grep -c apple test1.txt
echo

echo "4. -l (files with match)"
./s21_grep -l apple test1.txt test2.txt
echo

echo "5. -n (line number)"
./s21_grep -n banana test1.txt
echo

echo "6. -h (no filename)"
./s21_grep -h apple test1.txt test2.txt
echo

echo "7. -s (no messages)"
./s21_grep -s -e "searchterm" nonexistent.txt
echo

echo "8. -o (only matching)"
./s21_grep -o app test1.txt
echo

echo "9. -e (pattern)"
./s21_grep -e apple -e berry test1.txt test2.txt
echo

echo "10. -f (file patterns)"
./s21_grep -f patterns.txt test1.txt
echo

echo "11. Multiple flags"
./s21_grep -i -n -c apple test1.txt
echo

echo "12. Stdin"
echo -e "hello world\ngoodbye world\nanother line" | ./s21_grep world
echo

# rm -f test1.txt test2.txt patterns.txt
echo "All tests completed!"