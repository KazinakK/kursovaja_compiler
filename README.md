# Mini compiler: Rust-style syntax + ternary + MIPS

Учебный мини-компилятор для курсовой работы по лингвистическому обеспечению. Реализован минимальный набор возможностей: арифметика, логические операторы, `if-else`, `for`, `int`, `float`, функции, а также вариантная возможность **ternary**. Внешний синтаксис сделан Rust-style: `fn`, `let`, типы после двоеточия, возвращаемый тип после `->`, range-loop `for i in 0..arg` / `for i in 1..=arg`.

Компилятор проходит фазы:

1. Flex lexer.
2. GNU Bison parser.
3. AST.
4. Semantic analysis.
5. LLVM IR text generation.
6. MIPS object/assembly generation through clang/LLVM backend.
7. Linking with `demo_main.c` and запуск через `qemu-mipsel`.

## 1. Установка в WSL Ubuntu

Открой WSL Ubuntu в папке проекта и выполни:

```bash
bash scripts/setup_ubuntu_wsl.sh
```

Скрипт ставит:

- `build-essential`, `cmake`;
- `flex`, `bison`;
- `clang`, `llvm`;
- `gcc-mipsel-linux-gnu`, `binutils-mipsel-linux-gnu`;
- `qemu-user`.

Проверка инструментов:

```bash
flex --version
bison --version
clang --version
mipsel-linux-gnu-gcc --version
qemu-mipsel --version
```

## 2. Сборка компилятора

Из корня проекта:

```bash
cmake -S . -B build
cmake --build build -j
```

После сборки должен появиться файл:

```bash
build/mini_mips
```

## 3. Синтаксис языка

Пример программы:

```rust
fn compiled_fn(arg: int) -> int {
    let sum: int = 0;
    for i in 1..=arg {
        sum = sum + i;
    }
    return sum > 10 ? sum : 0;
}
```

Поддерживаемые конструкции:

- функции: `fn name(a: int, b: float) -> int { ... }`;
- переменные: `let x: int = 10;`, `let y: float = 1.5;`, `let ok: bool = true;`;
- операторы: `+`, `-`, `*`, `/`, `%`, `<`, `<=`, `>`, `>=`, `==`, `!=`, `&&`, `||`, `!`;
- присваивание: `x = x + 1;`;
- приведение типов: `arg as float`, `value as int`;
- условный оператор: `if condition { ... } else { ... }`;
- цикл: `for i in start..end { ... }` и `for i in start..=end { ... }`;
- тернарное выражение: `condition ? expr1 : expr2`;
- возврат: `return expression;`.

Точка входа для объектного файла обязательна:

```rust
fn compiled_fn(arg: int) -> int
```

Она компилируется в MIPS-символ `compiled_fn`, который вызывает C-обертка `runtime/demo_main.c`.

## 4. Ручной запуск одного примера

Скомпилировать программу в LLVM IR, MIPS assembly и MIPS object:

```bash
mkdir -p build/manual
./build/mini_mips tests/examples/03_for_sum.rsx \
  --ir build/manual/for_sum.ll \
  --asm build/manual/for_sum.mips.s \
  --obj build/manual/for_sum.mips.o \
  --trace
```

Проверить тип объектного файла и наличие символа:

```bash
file build/manual/for_sum.mips.o
mipsel-linux-gnu-nm -g build/manual/for_sum.mips.o | grep compiled_fn
```

Слинковать объектный файл с C-оберткой и запустить в эмуляторе:

```bash
mipsel-linux-gnu-gcc -static -DINPUT_VALUE=5 runtime/demo_main.c build/manual/for_sum.mips.o -o build/manual/for_sum.mipsel
qemu-mipsel build/manual/for_sum.mipsel
```

Ожидаемый вывод:

```text
15
```

## 5. Автоматический прогон всех тестов

```bash
bash tests/run_examples.sh
```

Ожидаемый вывод:

```text
PASS 01_arithmetic.rsx input=3 -> 11
PASS 02_if_else_ternary.rsx input=3 -> 7
PASS 03_for_sum.rsx input=5 -> 15
PASS 04_logic.rsx input=5 -> 1
PASS 05_float_cast.rsx input=4 -> 6
PASS 06_functions.rsx input=5 -> 11
PASS 07_nested_for_ternary.rsx input=6 -> 9
```

## 6. Где смотреть результаты

После `bash tests/run_examples.sh` результаты лежат в:

```text
build/test_runs/<имя_теста>/
```

В каждой папке будут:

- `.ll` — LLVM IR;
- `.mips.s` — MIPS assembly;
- `.mips.o` — MIPS object file;
- `.mipsel` — статически слинкованная программа для запуска через QEMU.

## 7. Типичные ошибки и исправления

### `Could NOT find BISON` или `Could NOT find FLEX`

Не установлены генераторы:

```bash
sudo apt install -y flex bison
```

### `mipsel-linux-gnu-gcc: command not found`

Не установлен MIPS cross-linker:

```bash
sudo apt install -y gcc-mipsel-linux-gnu binutils-mipsel-linux-gnu
```

### `qemu-mipsel: command not found`

Не установлен эмулятор:

```bash
sudo apt install -y qemu-user
```

### `clang failed while emitting object file`

Проверь, что установлен обычный Ubuntu `clang`, а не только clang из другого SDK:

```bash
sudo apt install -y clang llvm
clang -print-targets | grep -i mips
```

### Синтаксическая ошибка в программе

Проверь, что используется именно Rust-style форма:

```rust
fn compiled_fn(arg: int) -> int {
    let x: int = 1;
    return x;
}
```

Не используй C-style объявление `int compiled_fn(int arg) { ... }`.
