# 蝶梦之境 · Blender 源工程

Jason Liu · Blender 4.5.3 LTS · 1080 × 1920 · 24 fps

[完整工程下载](https://github.com/justinjay0214-svg/jay-works/archive/refs/heads/butterfly-dream-source.zip) · [回到作品集](https://github.com/justinjay0214-svg/jay-works/tree/main/works/aurora-dawn)

下载此分支的 ZIP，完整解压。在解压后的目录中操作，保留 `parts` 下全部 67 个分卷。建议预留 5 GB 可用空间。

### Windows

在解压目录的地址栏输入 `cmd` 并回车，执行以下命令。

```bat
copy /b parts\The-Butterfly-Dream.tar.zst.* The-Butterfly-Dream.tar.zst
certutil -hashfile The-Butterfly-Dream.tar.zst SHA256
```

对照下方校验值。用新版 [7-Zip](https://www.7-zip.org/) 先解压 .zst，再解压里面的 .tar。

### macOS 与 Linux

在解压后的目录打开终端。需要安装 Zstandard 命令行工具，macOS 上可用 `brew install zstd`。

```sh
cat parts/The-Butterfly-Dream.tar.zst.??? > The-Butterfly-Dream.tar.zst
shasum -a 256 The-Butterfly-Dream.tar.zst
zstd --long=30 -dc The-Butterfly-Dream.tar.zst | tar xf -
```

合并后的压缩包 SHA-256 为 `e5e415ff9d47910aa7d68923ab89c5ea552accc19e0bb244bd5d20ddb8d86ed5`。分卷校验值见 [SHA256SUMS](SHA256SUMS)。

### 场景

打开 The-Butterfly-Dream 文件夹中的 **AuroraFilm.blend**，切换到相机视图，按空格预览完整动画。工程保留早期文件名 Aurora。

| 工程 | 用途 |
|---|---|
| AuroraFilm.blend | 彩色场景与完整 480 帧相机动画 |
| AuroraClay.blend | 城堡白模 |
| AuroraStages.blend | 线框与蝴蝶白模 |
| Aurora_Score.wav | 三个场景通过相对路径引用的原始音轨，请保留在同一目录 |

已用 Blender 4.5.3 解压复检三个工程，外部依赖无缺失。33 秒展示版的商业歌曲未单独打包。
