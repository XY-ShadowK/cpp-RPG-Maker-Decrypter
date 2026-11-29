# 选项详情:

## `--decrypt`

解密模式

当未设置`--with-key`选项时，尝试不使用密钥解密图片（仅png可用）。

请使用`--input-path`、`--output-path`选项设置扫描和输出路径。
请使用`--pattern`设置扫描通配符。

## `--encrypt`

加密模式

请使用`--input-path`、`--output-path`选项设置扫描和输出路径。
请使用`--pattern`设置扫描通配符。

## `--detect-key`

获取密钥模式

请使用`--file`选项指定`System.json`、`.png_`、`.rpgmvp`文件以获取密钥。

## `--file`

`--file [FILENAME]`
`[FILENAME]`为`System.json`或加密的png图片文件。
若文件不在当前目录下，请输入带路径的文件名。

## `--input-path`

`--input-path [DIRECTORY]`
`[DIRECTORY]`为待扫描文件目录。

## `--output-path`

`--output-path [DIRECTORY]`
`[DIRECTORY]`为输出文件目录，默认为`.`。

## `--pattern`

`--pattern [PATTERNS]`
`[PATTERNS]`为扫描文件名通配符的JSON格式数组，默认为`["*.rpgmvp", "*.rpgmvm", "*.rpgmvo", "*.png_", "*.m4a_", "*.ogg_"]`。

数组中双引号需用反斜杠转义，即`\"`。

## `--subdirectory`

`--subdirectory [BOOL]`
设置`false`以关闭子目录扫描，默认为`true`。

## `--with-key`

`--with-key [STRING]`
设置密钥。

## `--key-length`

`--key-length [NUM]`
`[NUM]`为自定义密钥长度（<=32），默认为32。

通常不需要设置，自动初始化为`--with-key`选项密钥长度。
在不使用密钥解密图片时，如果确定图片使用了长度不为32的密钥，设置自定义长度。

## `--check-fake-header`

检查伪装文件头，默认关闭。

仅在解密、获取密钥模式下会执行检查。

## `--custom-signature`

`--custom-signature [STRING]`
`[STRING]`为自定义伪装文件头签名部分。

## `--custom-version`

`--custom-version [STRING]`
`[STRING]`为自定义伪装文件头版本部分。

## `--custom-remain`

`--custom-remain [STRING]`
`[STRING]`为自定义伪装文件头保留部分。

## `--header-length`

`--header-length [NUM]`
`[NUM]`为自定义伪装文件头长度，默认为32。

通常不需要设置，自动初始化为`--custom-signature`、`--custom-version`、`--custom-remain`选项伪装文件头长度。
在解密、获取密钥模式下，如果确定文件使用的伪装文件头是从默认伪装文件头开头起截取的一部分，设置自定义长度。
在加密模式下，如果确定输出文件需要使用默认伪装文件头开头起截取部分作为伪装文件头，设置自定义长度。

## `--config`

`--config [CONFIG_FILE]`
`[CONFIG_NUM]`为自定义配置文件路径，默认为"config.json"。

## `--verbose`

开启详细信息显示。

## `-v, --version`

打印版本信息。

## `-h, --help`

打印帮助信息。
