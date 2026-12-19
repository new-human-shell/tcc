# tcc

Keep `master` on `origin` (new-human-shell/tcc). TinyCC develops on
`upstream/mob`. For a new clone, set up the fetch remote with

    git remote add upstream https://github.com/TinyCC/tinycc.git
    git remote set-url --push upstream DISABLED

Try updates on a branch with `git fetch upstream` and
`git switch -c update/tinycc master && git rebase upstream/mob`.
Coordinate before rewriting published history. Keep ix revisions reachable
by tag. Preserve the `tcc` command and the libtcc interface.

Run `./configure && make`, `make tests2.161` and `make test`. Keep the VLA
case in the normal tests2 suite. When updating ix's fourth port in `logos`,
run `make tiny again` in ix and check `bug` in the guest. The teaching
patch in ix should reverse cleanly against the pinned compiler.

On x86-64 NixOS the system headers and loader live in the Nix store.
Use the host GCC's glibc paths when configuring a native test build.

    lib=$(dirname "$(gcc -print-file-name=crt1.o)")
    inc=$(gcc -E -Wp,-v -xc /dev/null 2>&1 | awk '/glibc.*-dev\/include$/ {print $1; exit}')
    ./configure --sysincludepaths="{B}/include:$inc" --libpaths="{B}:$lib" \
        --crtprefix="$lib" --elfinterp="$(gcc -print-file-name=ld-linux-x86-64.so.2)"
