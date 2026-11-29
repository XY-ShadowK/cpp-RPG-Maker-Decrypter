# cpp-RPG-Maker-Decrypter

[English](README.md) | 简体中文

对 RPG-Maker MV/MZ 资源文件进行解密，或将原始资源文件加密为 RPG-Maker MV/MZ 资源文件。
从 System.json 或 RPG-Maker MV/MZ 图片文件获取密钥。

## 注意

本项目参考了 [Java-RPG-Maker-MV-Decrypter](https://gitlab.com/Petschko/Java-RPG-Maker-MV-Decrypter) ，但没有使用其任何源码。

## 如何构建？

在根目录运行命令：

```Shell
mkdir build
cmake -B build -DJSONCPP_DIST="{你的 jsoncpp dist 目录}"
cmake --build ./build
```

jsoncpp dist目录需要对jsoncpp库进行单头文件构建，本项目暂不支持使用分散头文件的jsoncpp库。

对于MSVC编译器，将 `cmake --build ./build` 改为 `cmake --build ./build --config release`。

如果你的系统没有安装windowsRub、cxxopts等库，将 `cmake -B build` 行改为如下

**POWERSHELL（Windows终端 非CMD）**

```PowerShell
cmake -B build `
    -DJSONCPP_DIST="{你的 jsoncpp dist 目录}" `
    -DWINDOWS_RUB_INCLUDE="{你的 windowsRub include 目录}" `
    -DCXXOPTS_ROOT="{你的 cxxopts 根目录}"
```

**SHELL(LINUX终端)**

```Shell
cmake -B build \
    -DJSONCPP_DIST="{你的 jsoncpp dist 目录}" \
    -DWINDOWS_RUB_INCLUDE="{你的 windowsRub include 目录}" \
    -DCXXOPTS_ROOT="{你的 cxxopts 根目录}"
```

## 如何使用？

1. 打开一个终端或命令行
2. cd到可执行文件（widnows下为.exe linux下无后缀）所在的目录
3. 运行 `decrypter -h(或 --help)` 来得到帮助信息

### 示例

**获取密钥**

```Shell
# 文件路径中含有空格请用"半角双引号"括起。
decrypter --detect-key --file {你的System.json或加密后的图片文件}
```

**解密模式**

```Shell
# 只匹配 RPG-Maker 图片文件。
decrypter --decrypt --input-path {你的资源文件目录} --pattern [\"*.png_\", \"*.rpgmvp\"]
```

**加密模式**

```Shell
decrypter --encrypt --input-path {你的原始资源文件目录} --with-key {你的密钥}
```

### 默认行为

* 解密模式下如果未设置`--with-key`选项，会尝试不使用密钥解密图片（仅png可用）。
* 所有相对路径默认使用操作系统提供的当前路径为起始路径。
* 输出文件目录默认为当前路径。
* 扫描子目录默认开启。
* 同时设置`--with-key`和`--key-length`时，密钥长度会被后者覆盖。
* 默认不检查伪装文件头
* 同时设置自定义伪装文件头选项中任意一个和`--header-length`时，伪装文件头长度会被后者覆盖。

## 选项列表：

* [`--decrypt`](OPTIONS-zh_CN.md##--decrypt) : 使用解密模式
* [`--encrypt`](OPTIONS-zh_CN.md##--encrypt) : 使用加密模式
* [`--detect-key`](OPTIONS-zh_CN.md##--detect-key) : 使用获取密钥模式
* [`--file`](OPTIONS-zh_CN.md##--file) : 设置获取密钥的来源文件
* [`--input-path`](OPTIONS-zh_CN.md##--input-path) : 设置待扫描文件目录
* [`--output-path`](OPTIONS-zh_CN.md##--output-path) : 设置输出文件目录
* [`--pattern`](OPTIONS-zh_CN.md##--pattern) : 设置扫描文件名通配符数组
* [`--subdirectory`](OPTIONS-zh_CN.md##--subdirectory) : 设置是否扫描子目录
* [`--with-key`](OPTIONS-zh_CN.md##--with-key) : 设置密钥
* [`--key-length`](OPTIONS-zh_CN.md##--key-length) : 设置自定义密钥长度
* [`--check-fake-header`](OPTIONS-zh_CN.md##--check-fake-header) : 设置是否检查伪装文件头
* [`--custom-signature`](OPTIONS-zh_CN.md##--custom-signature) : 设置自定义伪装文件头签名部分
* [`--custom-version`](OPTIONS-zh_CN.md##--custom-version) : 设置自定义伪装文件头版本部分
* [`--custom-remain`](OPTIONS-zh_CN.md##--custom-remain) : 设置自定义伪装文件头保留部分
* [`--header-length`](OPTIONS-zh_CN.md##--header-length) : 设置自定义的伪装文件头长度
* [`--config`](OPTIONS-zh_CN.md##--config) : 设置自定义的配置文件路径
* [`--verbose`](OPTIONS-zh_CN.md##--verbose) : 开启详细信息显示
* [`-v, --version`](OPTIONS-zh_CN.md##-v,---version) : 打印版本信息
* [`-h, --help`](OPTIONS-zh_CN.md##-h,---help) : 打印帮助信息