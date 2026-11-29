# cpp-RPG-Maker-Decrypter

English | [简体中文](README-zh_CN.md)

Decrypt RPG-Maker MV/MZ resource files, or encrypt raw resource files into RPG-Maker resource files.
Get the key from System.json or RPG-Maker MV/MZ image files.

## Note

This project references [Java-RPG-Maker-MV-Decrypter](https://gitlab.com/Petschko/Java-RPG-Maker-MV-Decrypter) , but does not use any of its source code.

## How to build?

Run command in the root dir:

```Shell
mkdir build
cmake -B build -DJSONCPP_DIST="{your jsoncpp dist dir}"
cmake --build ./build
```

The jsoncpp dist directory requires running the amalgamation script (amalgamate.py) provided by the jsoncpp library. This project currently does not support using the jsoncpp library with dispersed header files.

For MSVC, change `cmake --build ./build` to `cmake --build ./build --config release`.

If your system does not have windowsRub, cxxopts installed, change `cmake -B build` line to below.

**POWERSHELL**

```PowerShell
cmake -B build `
    -DJSONCPP_DIST="{your jsoncpp dist dir}" `
    -DWINDOWS_RUB_INCLUDE="{your windowsRub include dir}" `
    -DCXXOPTS_ROOT="{your cxxopts root dir}"
```

**SHELL**

```Shell
cmake -B build \
    -DJSONCPP_DIST="{your jsoncpp dist dir}" \
    -DWINDOWS_RUB_INCLUDE="{your windowsRub include dir}" \
    -DCXXOPTS_ROOT="{your cxxopts root dir}"
```

## How to use?

1. Open shell/cmd/...
2. Change dir to executable file in
3. Run `decrypter -h(or --help)` to get help information

### Example

**Get-Key**

```Shell
# If the file path contains spaces, please enclose it in "double quotes".
decrypter --detect-key --file {your System.json or encrypted image file}
```

**Decrypt-Mode**

```Shell
# It will only match RPG-Maker image files.
decrypter --decrypt --input-path {your resource dir} --pattern [\"*.png_\", \"*.rpgmvp\"]
```

**Encrypt-Mode**

```Shell
decrypter --encrypt --input-path {dir your raw resource files in} --with-key {your key}
```

### Default Behavior

* When the `--with-key` option is not set in Decrypt Mode, it tries to decrypt the image without key (only available for PNG).
* All relative paths use the current path provided by the operating system as the starting point by default.
* The output file directory defaults to the current path.
* Scanning subdirectories is enabled by default.
* When both `--with-key` and `--key-length` are set at the same time, the length of key will be overridden by `--key-length`.
* Do not check fake header by default
* When any custom fake file header option is set at the same time as `--header-length`, the length of fake file header will be overridden by `--header-length`.

## Option List:

* [`--decrypt`](OPTIONS.md##--decrypt) : Use Deccrypt Mode
* [`--encrypt`](OPTIONS.md##--encrypt) : Use Encrypt Mode
* [`--detect-key`](OPTIONS.md##--detect-key) : Use Get-Key Mode
* [`--file`](OPTIONS.md##--file) : Set the filename of the file to get key from
* [`--input-path`](OPTIONS.md##--input-path) : Set the directory for scanning
* [`--output-path`](OPTIONS.md##--output-path) : Set the directory for output
* [`--pattern`](OPTIONS.md##--pattern) : Set wildcard pattern array for scanning files
* [`--subdirectory`](OPTIONS.md##--subdirectory) : Set whether to scan subdirectories
* [`--with-key`](OPTIONS.md##--with-key) : Set key
* [`--key-length`](OPTIONS.md##--key-length) : Set custom length of key
* [`--check-fake-header`](OPTIONS.md##--check-fake-header) : Set whether to check fake file header
* [`--custom-signature`](OPTIONS.md##--custom-signature) : Set the custom fake file header signature part
* [`--custom-version`](OPTIONS.md##--custom-version) : Set the custom fake file header version part
* [`--custom-remain`](OPTIONS.md##--custom-remain) : Set the custom fake file header remain part
* [`--header-length`](OPTIONS.md##--header-length) : Set custom length of the fake file header
* [`--config`](OPTIONS.md##--config) : Set custom path of configuration file
* [`--verbose`](OPTIONS.md##--verbose) : Enable print details
* [`-v, -version`](OPTIONS.md##-v,---version) : Print version information
* [`-h, --help`](OPTIONS.md##-h,---help) : Print help information
