# Lab 6: Kernel Debugging, OOPS/BUG_ON Analysis and Sysfs Sections

Модифікація модулів `hello1` та `hello2` для архітектури ARMv7 (Завдання 1):
- `hello2` використовує `BUG_ON(count > HELLO_MAX_COUNT)` замість повернення `-EINVAL` при неприпустимому значенні параметра `count`.
- `hello1` імітує повернення `NULL` з `kmalloc()` на 3-му виклику `print_hello()` (`HELLO_FAIL_CALL`), викликаючи OOPS при розіменуванні нульового вказівника.
- `Kbuild` та `Makefile` збирають модулі з `-g`, зберігають нестрипані копії (`*.ko.unstripped`) і виконують `strip -g` для робочих `*.ko`.

## Збирання
```bash
export ARCH=arm
export PATH=/opt/gcc-arm-8.3-2019.03-x86_64-arm-linux-gnueabihf/bin:$PATH
export CROSS_COMPILE="arm-linux-gnueabihf-"
export KDIR="$HOME/repos/linux-stable"
make

