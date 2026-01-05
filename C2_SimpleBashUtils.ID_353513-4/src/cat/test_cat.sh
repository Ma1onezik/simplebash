#!/bin/bash

echo "=== Creating test files ==="
echo -e "Line 1\nLine 2\n\nLine 4" > test1.txt
echo -e "Tab\there\nLine with\t\ttabs" > test2.txt
echo -e "\n\nMultiple empty\n\n\nlines" > test3.txt
echo -e "Line1\n\nLine3\n\n\nLine6\nTest\x01\x02\x7F" > test4.txt
echo

echo "=== Testing basic functionality ==="
echo
./s21_cat test1.txt
echo

echo "=== Testing -n (number lines) ==="
echo
./s21_cat -n test1.txt
echo

echo "=== Testing -b (number non-blank) ==="
echo
./s21_cat -b test1.txt
echo

echo "=== Testing -s (squeeze blank) ==="
echo
echo "Before squeeze:"
cat test3.txt
echo
echo "After squeeze:"
./s21_cat -s test3.txt
echo

echo "=== Testing -E (show ends) ==="
echo
./s21_cat -E test1.txt
echo

echo "=== Testing -T (show tabs) ==="
echo
./s21_cat -T test2.txt
echo

echo "=== Testing -e (show ends + nonprinting) ==="
echo
./s21_cat -e test2.txt
echo

echo "=== Testing -t (show tabs + nonprinting) ==="
echo
./s21_cat -t test2.txt
echo

echo "=== Testing -v (show nonprinting) ==="
echo
./s21_cat -v test4.txt
echo

echo "=== Testing multiple files ==="
echo
./s21_cat test1.txt test2.txt
echo

echo "=== Testing combination flags -s -n ==="
./s21_cat -s -n test4.txt
echo
echo "cat test"
cat -s -n test4.txt
echo

echo "=== Testing non-existent file ==="
./s21_cat nonexistent.txt
echo

echo "=== COMPARISON WITH SYSTEM CAT ==="
echo "Original cat test1.txt:"
cat test1.txt
echo
echo "s21_cat test1.txt:"
./s21_cat test1.txt
echo

echo "Original cat -n test1.txt:"
cat -n test1.txt
echo
echo "s21_cat -n test1.txt:"
./s21_cat -n test1.txt
echo

echo "Original cat -b test1.txt:"
cat -b test1.txt
echo
echo "s21_cat -b test1.txt:"
./s21_cat -b test1.txt
echo

echo "=== Testing edge cases ==="
echo "Empty file:"
touch empty.txt
./s21_cat empty.txt
echo
echo "File with only newlines:"
echo -e "\n\n\n" > newlines.txt
echo
./s21_cat newlines.txt
echo

rm -f test1.txt test2.txt test3.txt test4.txt empty.txt newlines.txt
echo
echo "All tests completed!"

#!/bin/bash

echo "=== Creating test files ==="
echo -e "Line 1\nLine 2\n\nLine 4" > test1.txt
echo -e "Tab\there\nLine with\t\ttabs" > test2.txt
echo -e "\n\nMultiple empty\n\n\nlines" > test3.txt
echo -e "Line1\n\nLine3\n\n\nLine6\nTest\x01\x02\x7F" > test4.txt
echo

echo "=== Testing basic functionality ==="
echo
./s21_cat test1.txt
echo

echo "=== Testing -n (number lines) ==="
echo
./s21_cat -n test1.txt
echo

echo "=== Testing -b (number non-blank) ==="
echo
./s21_cat -b test1.txt
echo

echo "=== Testing -s (squeeze blank) ==="
echo
echo "Before squeeze:"
cat test3.txt
echo
echo "After squeeze:"
./s21_cat -s test3.txt
echo

echo "=== Testing -E (show ends) ==="
echo
./s21_cat -E test1.txt
echo

echo "=== Testing -T (show tabs) ==="
echo
./s21_cat -T test2.txt
echo

echo "=== Testing -e (show ends + nonprinting) ==="
echo
./s21_cat -e test2.txt
echo

echo "=== Testing -t (show tabs + nonprinting) ==="
echo
./s21_cat -t test2.txt
echo

echo "=== Testing -v (show nonprinting) ==="
echo
./s21_cat -v test4.txt
echo

echo "=== Testing multiple files ==="
echo
./s21_cat test1.txt test2.txt
echo

echo "=== Testing combination flags -s -n ==="
./s21_cat -s -n test4.txt
echo
echo "cat test"
cat -s -n test4.txt
echo

echo "=== Testing non-existent file ==="
./s21_cat nonexistent.txt
echo

echo "=== COMPARISON WITH SYSTEM CAT ==="
echo "Original cat test1.txt:"
cat test1.txt
echo
echo "s21_cat test1.txt:"
./s21_cat test1.txt
echo

echo "Original cat -n test1.txt:"
cat -n test1.txt
echo
echo "s21_cat -n test1.txt:"
./s21_cat -n test1.txt
echo

echo "Original cat -b test1.txt:"
cat -b test1.txt
echo
echo "s21_cat -b test1.txt:"
./s21_cat -b test1.txt
echo

echo "=== Testing edge cases ==="
echo "Empty file:"
touch empty.txt
./s21_cat empty.txt
echo
echo "File with only newlines:"
echo -e "\n\n\n" > newlines.txt
echo
./s21_cat newlines.txt
echo

rm -f test1.txt test2.txt test3.txt test4.txt empty.txt newlines.txt
echo
echo "All tests completed!"



