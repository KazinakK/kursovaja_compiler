fn compiled_fn(arg: int) -> int {
    let inside: bool = arg > 3 && arg < 10;
    let outside: bool = !inside;
    return outside ? 0 : 1;
}
