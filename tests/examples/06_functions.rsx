fn add_twice(x: int, y: int) -> int {
    return x + y + y;
}

fn compiled_fn(arg: int) -> int {
    return add_twice(arg, 3);
}
