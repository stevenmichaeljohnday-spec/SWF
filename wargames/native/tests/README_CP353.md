# CP353 native crossing tests

With Clang in an environment with ASan/UBSan:

```sh
clang -std=c11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined -fno-omit-frame-pointer \
  -Iwargames/native -Iwargames \
  wargames/native/wg_crossring.c wargames/wargames_geometry.c \
  wargames/native/tests/test_crossring_policy.c -o /tmp/swf_wg_crossring_test
/tmp/swf_wg_crossring_test
```

These GitHub tests cover the pure geometry and stock pose selection. The integrated engine test, full rendering, Clang build and long CPU fixture are in the consolidated CP353 ZIP. No full engine claim is made for this standalone test.
