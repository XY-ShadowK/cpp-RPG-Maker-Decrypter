# Option Details:

## `--decrypt`

Decrypt Mode

When the `--with-key` option is not set, it tries to decrypt the image without key (only available for PNG).

Please use the `--input-path` and `--output-path` options to set the scan and output paths.
Please use `--pattern` to set the scan wildcard.

## `--encrypt`

Encrypt Mode

Please use the `--input-path` and `--output-path` options to set the scan and output paths.
Please use `--pattern` to set the scan wildcard.

## `--detect-key`

Get-Key Mode

Please use the `--file` option to specify `System.json` , `.png_` , `.rpgmvp` files to get key.

## `--file`

`--file [FILENAME]`
`[FILENAME]` is `System.json` or a encrypted PNG image file.
If the file is not in current directory, please set filename with path.

## `--input-path`

`--input-path [DIRECTORY]`
`[DIRECTORY]` is the directory to be scanned.

## `--output-path`

`--output-path [DIRECTORY]`
`[DIRECTORY]` is the output directory, defaulting to `.` .

## `--pattern`

`--pattern [PATTERNS]`
`[PATTERNS]` is a JSON format array of wildcards for scanning files, defaulting to `["*.rpgmvp", "*.rpgmvm", "*.rpgmvo", "*.png_", "*.m4a_", "*.ogg_"]` .

Double quotes in the array need to be escaped with a backslash, like `\"` .

## `--subdirectory`

`--subdirectory [BOOL]`
Set `false` to disable subdirectory scanning, defaulting to `true` .

## `--with-key`

`--with-key [STRING]`
Set key.

## `--key-length`

`--key-length [NUM]`
`[NUM]` is the custom length of key (<=32), defaulting to 32.

Usually, there is no need to set it. It automatically initializes to length of the key specified by the `--with-key` option.
When decrypting images without using a key, if the images are confirmed to have used a key length other than 32, set a custom length.

## `--check-fake-header`

Check for fake file header, disabled by default.

Checks are only performed in Decrypt / Get-Key Mode.

## `--custom-signature`

`--custom-signature [STRING]`
`[STRING]` is the custom fake file header signature part.

## `--custom-version`

`--custom-version [STRING]`
`[STRING]` is the custom fake file header version part.

## `--custom-remain`

`--custom-remain [STRING]`
`[STRING]` is the custom fake file header remain part.

## `--header-length`

`--header-length [NUM]`
`[NUM]` is the length of custom fake header, defaulting to 32.

Usually, there is no need to set it. It automatically initializes to length of the fake header specified by `--custom-signature` , `--custom-version` , `--custom-remain` options.
In Decrypt / Get-Key Mode, if it is confirmed that files' fake header is a part cut from the beginning of the default fake header, set a custom length.
In Encrypt Mode, if it is confirmed that output files need to use the part cut from the beginning of the default fake header as the fake file header, set a custom length.

## `--config`

`--config [CONFIG_FILE]`
`[CONFIG_NUM]` is custom configuration file path, defaulting to "config.json".

## `--verbose`

Enable print details.

## `-v, --version`

Print Version information.

## `-h, --help`

Print help information.
