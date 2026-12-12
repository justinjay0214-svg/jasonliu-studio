# 蝶梦之境 · The Butterfly Dream

**Jason Liu 创作与制作** · Blender 动画短片 · 33 秒 · 1080 × 1920 · 24 fps

[![线框城堡、白模、蝶翼和湖畔的晨光](previews/story.jpg)](https://raw.githubusercontent.com/justinjay0214-svg/jay-works/main/works/aurora-dawn/film/the-butterfly-dream.mp4)

[观看 33 秒预览](https://raw.githubusercontent.com/justinjay0214-svg/jay-works/main/works/aurora-dawn/film/the-butterfly-dream.mp4) · [下载 Blender 工程](https://github.com/justinjay0214-svg/jay-works/archive/refs/heads/butterfly-dream-source.zip) · [高清封面](previews/cover.jpg)

## 从一根线到一座城

开场的细线沿着钟楼、窗棂和拱廊展开。镜头向前，线框逐渐变成白模，晨光从画面左侧扫过石墙。花丛仍是灰白色时，蝴蝶的翅膀先变成蓝色。鼓点落下，整个世界恢复色彩。

![城堡扫屏、蓝色蝶翼和片尾署名](previews/reveal.jpg)

| 时间 | 镜头 |
|---|---|
| 0–3.17 秒 | 城堡线框与片名 |
| 3.17–9.29 秒 | 同机位白模与彩色渲染对比 |
| 9.29–11.17 秒 | 蝴蝶落向花朵，蝶翼率先上色 |
| 11.17–31.17 秒 | 连续 480 帧正片，从花丛飞向城堡 |
| 31.17–33 秒 | 片尾署名 |

## 打开模型

[下载三个源工程](https://github.com/justinjay0214-svg/jay-works/archive/refs/heads/butterfly-dream-source.zip) · [Windows、macOS 与 Linux 解压说明](https://github.com/justinjay0214-svg/jay-works/blob/butterfly-dream-source/README.md)

下载约 533 MiB，解压后约 2 GiB。先解压 ZIP，再按说明合并 67 个分卷并解压。用 Blender 4.5.3 LTS 打开 **AuroraFilm.blend**，让 `Aurora_Score.wav` 和三个场景保持在同一目录。

| 工程 | 内容 | 使用帧 |
|---|---|---|
| AuroraFilm.blend | 完整彩色场景、材质、灯光与相机动画 | 1–480 |
| AuroraClay.blend | 城堡白模 | 250–321 |
| AuroraStages.blend | 蝴蝶白模、线框过渡、城堡白模补帧 | 1–50、174–249、322–359 |

工程沿用原名《破晓》Aurora。三个文件分别保存不同的渲染状态。33 秒展示版由这些画面剪辑而成，独立配乐为 Terror Jr 的《3 Strikes》，工程内的 WAV 为原场景音轨。

## 制作信息

- 创作与制作 · Jason Liu
- 三维建模与动画 · GPT6.3 Astra（片中署名）
- 渲染 · Blender Cycles、OptiX、瑞云 Fox Renderfarm、NVIDIA GeForce RTX 5090

[渲染记录](docs/render-log.md) · [成片清单](film/) · [预览生成脚本](scripts/) · [返回作品集](../../)
