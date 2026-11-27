# Lab 5: Modular Kernel (`hello1` and `hello2`)

Два зв'язані модулі ядра Linux для архітектури ARMv7:
- `hello1` — веде список подій, вимірює час до та після друку (`ktime_t`), виводить тривалість кожного друку в наносекундах при вивантаженні та експортує `print_hello()`.
- `hello2` — містить параметр `count` (`uint`, за замовчуванням `1`) з валідацією значень та викликає `print_hello()`.
- Спільний заголовок `hello1.h` розміщений у `inc/` і підключений через `ccflags-y`.

## Збирання
```bash
export ARCH=arm
export PATH=/opt/gcc-arm-8.3-2019.03-x86_64-arm-linux-gnueabihf/bin:$PATH
export CROSS_COMPILE="arm-linux-gnueabihf-"
export KDIR="$HOME/repos/linux-stable"
make
