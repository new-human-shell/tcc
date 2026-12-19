# tcc

[New Human Shell](https://github.com/new-human-shell)'s fork of
[TinyCC](https://github.com/TinyCC/tinycc) for [ix](https://github.com/new-human-shell/ix).
The compiler is still called `tcc` so existing build scripts work.

    ./configure
    make
    make tests2.161
    make test

## What does &a point to?

Try this with `./tcc -B. -run example.c` after saving it as `example.c`.

```c
#include <stdio.h>
int main(int argc, char **argv) {
  char a[argc+40];
  printf("a = %p, &a = %p\n", (void *)a, (void *)&a);
  return (void *)a != (void *)&a;
}
```

Both addresses should match. The difference is in the next step.
`a + 1` advances one byte. `&a + 1` advances by the size of the whole array.

For a local variable-length array, TinyCC saves the array's address in a
stack slot. Unary `&` used to give the caller the address of that slot.
In Toybox 0.8.15, the shell saved its context with `memcpy(&temp, ...)`
and wrote into the wrong part of the stack.

In [tccgen.c](tccgen.c), follow `gen_vla_sp_save(addr)` to see where the
pointer is saved. In `unary` under `case '&'`, `gv(RC_INT)` loads that pointer
before `mk_pointer` wraps the array type. Expressions such as `*p` that
already have the array address need no extra load.

[The regression test](tests/tests2/161_vla_address.c) checks the addresses,
the runtime strides and a copy. In ix, run `bug` to compare both compilers
and `bootstrap` to rebuild the compiler and shell.

See the [upstream README](README) for build options and [AGENTS.md](AGENTS.md)
for updating the fork.
