fn compiled_fn(arg: int) -> int {
    let acc: int = 0;
    for i in 0..arg {
        let add: int = i % 2 == 0 ? i : 1;
        acc = acc + add;
    }
    return acc;
}
