# NV12 画面转换

Windows-use 的 Windows 客户端用这个 C++17 模块将解码后的 NV12 画面转换为 32 位 RGB 像素。它使用 BT.709 视频范围系数，按两行共用一组色度数据。每行通过 SSE2 一次处理 8 个像素，行末剩余像素走标量计算。

## 运行测试

在 x86-64 机器上进入本目录。使用 GCC 或 Clang 时执行

```sh
c++ -std=c++17 -O2 -msse2 yuv_test.cpp -o yuv_test
./yuv_test
```

使用 Visual Studio 的 x64 开发人员命令提示符时执行

```bat
cl /nologo /std:c++17 /EHsc /O2 yuv_test.cpp
yuv_test.exe
```

测试通过时程序无输出且退出码为 0。测试用固定种子生成数据，逐像素核对 5 种宽度下的转换结果，覆盖行尾处理和带填充的输入。测试依赖断言，编译时请保留断言。

## 调用约定

在调用 `convertNV12(dst, src, pitch, w, h)` 之前，由调用方检查尺寸和缓冲区长度。函数直接访问指针，不执行边界检查。

- `w` 和 `h` 为正偶数。客户端使用的上限为 3840 × 2160，输入行距 `pitch` 以字节计，范围为 `w` 至 8192。
- `src` 是连续的 Y 平面和交错 UV 平面，两者行距相同。UV 从 `pitch * h` 字节处开始。输入至少占 `pitch * h * 3 / 2` 字节。
- `dst` 和 `src` 不重叠。输出按行紧密排列，需要 `w * h` 个 `uint32_t`，数值格式为 `0x00RRGGBB`。最高字节为零，使用时请勿将它当作不透明的 Alpha 通道。

本目录采用 [MIT 许可](LICENSE)。使用测试无需安装 Windows-use，也无需网络或屏幕访问权限。
