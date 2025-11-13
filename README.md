# morse

A CLI for encoding and decoding morse code. Written in C.

## Usage

A shorthand version of this can be shown in your terminal by using `-h` / `--help`.

### Encoding

Using the `-e` parameter, you can provide to be encoded as such:

```bash
morse -e "SOS"
# ... --- ...
```

You can also use the `--encode` option:

```bash
morse --encode="SOS"
# ... --- ...
```

Alternatively, you can pass either parameter without a string and use a [pipe](https://en.wikipedia.org/wiki/Pipeline_(Unix)) to pass the text instead:

```bash
echo "SOS" | morse -e
# ... --- ...
```

When no parameter is given, the program assumes you are trying to open a file containing text.

**sos.txt**:

```txt
SOS
```

**Command line**:
```bash
morse sos.txt
# ... --- ...
```

#### --slash-wordspacer

You can pass the `--slash-wordspacer` option to separate words with a `/` instead of three spaces:

```bash
morse -e "SOS, SOS" --slash-wordspacer
# ... --- ... --..-- / ... --- ...
```

### Decoding

Using the `-d` parameter, you can provide to be encoded as such:

```bash
morse -d "... --- ..."
# SOS
```

You can also use the `--decode` option:

```bash
morse --decode="... --- ..."
# SOS
```

Alternatively, you can pass either parameter without a string and use a [pipe](https://en.wikipedia.org/wiki/Pipeline_(Unix)) to pass the text instead:

```bash
echo "... --- ..." | morse -d
# ... --- ...
```

### Outputting to a file

Using the `-o` or `--out` option, you can redirect the output of either `-d` or `-e` to a file of your choosing:

```bash
morse -e "SOS" -o encoded.txt
```

**encoded.txt**:

```txt
... --- ...
```

### Programmer Info

To retrieve information about the author of the program, you can use the `--programmer-info` option.

## Building

This project is configured to use CMake. To generate a Makefile, run `cmake .` in the root directory. Afterwards, running `make` will build both the project and the documentation (which can be found in `build/` and `doc/` respectively).

### Windows

This project uses GNU extensions. To build this project on windows, use the following command to generate the needed files:

```bash
cmake .. -G "MinGW Makefiles" -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++
```

Afterwards, you can run `cmake --build .` to build the project.