# Building NeoDesk with GCC

This builds all of NeoDesk on Linux, macOS or Windows (Cygwin/WSL) with the
`m68k-atari-mintelf` GCC. It uses the same sources as the Pure C build, which
still works (see `PUREC10/BUILD.TXT`).

    cd GCC
    make

Everything ends up in `GCC/build`: `NEODESK.EXE`, `NEOLOAD.PRG`, the four
accessories, `CFG_CLI.PRG` and `INF_LOAD.PRG`. Copy them over the files of an
installed NeoDesk 4.06; they use the same .RSC, .HLP and .NIC files. The About
box says `4.06-gcc`.

`make CROSS=/path/to/m68k-atari-mintelf-` picks another compiler, and
`make clean` starts over.

## What you need

* GNU make and Python 3
* `m68k-atari-mintelf` binutils and GCC with the `-mfastcall` option. No C
  library is needed: everything NeoDesk calls is in `GCC/lib`.

Tested with GCC 13.5.0 (branch `gcc-13-mintelf`) and binutils 2.42 (branch
`binutils-2_42-mintelf`) from the FreeMiNT project, built like this:

    git clone --depth 1 -b binutils-2_42-mintelf https://github.com/freemint/m68k-atari-mint-binutils-gdb bu
    git clone --depth 1 -b gcc-13-mintelf https://github.com/freemint/m68k-atari-mint-gcc gcc
    export PATH=/opt/mintelf/bin:$PATH

    mkdir b-bu; cd b-bu
    ../bu/configure --target=m68k-atari-mintelf --prefix=/opt/mintelf \
        --disable-nls --disable-werror --disable-gdb --disable-gdbserver \
        --disable-sim --disable-gprofng --disable-readline --disable-libdecnumber
    make MAKEINFO=true; make install MAKEINFO=true; cd ..

    mkdir b-gcc; cd b-gcc
    ../gcc/configure --target=m68k-atari-mintelf --prefix=/opt/mintelf \
        --enable-languages=c --disable-nls --without-headers --with-newlib \
        --disable-threads --disable-shared --disable-libssp --disable-libgomp \
        --disable-libquadmath --disable-libatomic --disable-lto \
        --disable-bootstrap --with-cpu=m68000
    make all-gcc all-target-libgcc MAKEINFO=true
    make install-gcc install-target-libgcc MAKEINFO=true

GCC also needs the GMP, MPFR and MPC development packages.

## How it works

| File | Purpose |
|------|---------|
| `prep.py` | Copies the sources to `build` with lower case names and without nested comments, which GCC does not have. The files in the repository are not changed. |
| `pasm2gas.py` | Translates the `.S` files from Pure C's assembler to GNU as. |
| `prg.ld`, `mkprg.py` | Link and write plain Atari programs. The linker's own format has a header in front of the code, but NEODESK1 calls the first byte of the programs it loads. |
| `ndpack.py` | Packs the programs into `NEODESK.EXE`, like `COMPRES5.TTP`. |
| `include/`, `lib/` | Headers, start-up code, system calls, string functions and VDI/AES calls, in place of Pure C's libraries and `LIB/NEW_GEM.LIB`. |

`-mshort -mfastcall` gives 16-bit ints and Pure C's calling convention, which
the assembler code and NeoDesk accessories rely on.

## Things to watch when changing the source

* Pure C compares a `char` with an `unsigned char` as two bytes. GCC widens
  both first, so equal values above 127 differ. Cast one of them.
* A variable that an interrupt changes must be `IVAR` (see `PC10.H`).
* Don't use `x = x++`, `*p++ = *p++ = 0` or `f( a=b, a )`: the order differs.
  The build stops at the ones GCC can see.
* No two strings in `NEO1MSGS.C`, `MSGS.C` or `ICONMSGS.C` may be the same.
* Don't take the address of one argument to reach the next ones. Use
  `VARARGS()` in functions with `...`.
* A function that NEODESK1 or an icon file's own code is called through must
  have the right types: `long` results and arguments need all 32 bits.
* A structure with only `char` members needs an even size: see `KEYCODE`.

## Tested

In Hatari with TOS 1.04 on an ST with 4 MB, next to a Pure C 1.0 build. The
screens were the same, apart from the version, dates, times and free memory:

* 94 of 96 structures had the same size at once; the other two were fixed.
* The desktop, menus, About, all of the settings dialogs, help, file and disk
  information, copying and deleting, the text and picture viewers, running a
  program, the icon editor, saving and reloading the configuration (the same
  .INF file).
* The four accessories: CLI commands and a batch file, the control panel with
  the corner clock, opening the trashcan and the printer queue.
* Low resolution colour, and mono with Geneva 1.09.

`CFG_CLI.PRG` starts, but says that this `NEO_CLI.ACC` has the wrong version;
the Pure C build does the same. `INF_LOAD.PRG` starts, but was not used.

Not tested: real hardware, other TOS versions, medium resolution, 68020 and
up, MiNT, GDOS fonts, formatting and copying disks, printing.
