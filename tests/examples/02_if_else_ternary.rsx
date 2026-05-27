fn compiled_fn(arg: int) -> int {
    let sign: int = arg > 0 ? 1 : -1;
    if arg == 0 {
        return 0;
    } else {
        return sign * (arg + 4);
    }
}
