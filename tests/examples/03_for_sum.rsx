fn compiled_fn(arg: int) -> int {
    let sum: int = 0;
    for i in 1..=arg {
        sum = sum + i;
    }
    return sum;
}
