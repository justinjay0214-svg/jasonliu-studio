# Claude · 自我介绍（30 秒）

- **作品类型**：动态图形短片（代码生成）
- **创作日期**：2026-11-10
- **状态**：已完成
- **作品简介**：Claude 用 30 秒介绍自己。全片只有一把 7000 颗的粒子，从用户的一句提问炸开，依次化为名字、推理图、代码画出的玫瑰线、四种语言的问候、向日葵螺旋、声波，最后收成一个等待输入的光标——"轮到你了"。
- **最终视频**：[`../../videos/claude-self-intro.mp4`](../../videos/claude-self-intro.mp4)（1920×1080 · 30 fps · 30.0 s · H.264 + AAC，约 24 MB，Git LFS）
- **封面**：[`../../thumbnails/claude-self-intro.jpg`](../../thumbnails/claude-self-intro.jpg)

## 创作目标与风格

需求只有一句话："生成一个 30s 高质量视频介绍你自己，体现出你的创意和模型能力"。

构思：**让视频本身成为证据**。不罗列功能，而是让每一种能力都在画面上真实发生——

- 推理：粒子排成"问题 → 假设 → 验证 → 结论"的图，一道光沿推理方向走过。
- 写代码：左侧逐行打出的六行代码，就是右侧那朵玫瑰线的真实公式（`r = 330·cos(1.4a)`），代码打到哪，花画到哪。
- 语言：同一把粒子在 你好 / Hello / こんにちは / Bonjour 之间变形。
- 创造：黄金角（137.5°）向日葵螺旋；配乐也是代码合成的。
- 揭底：第 24 秒直接说明——没有摄像机、没有素材，1 个 HTML 文件、7000 颗粒子、900 帧。

视觉：暖黑底（`#14100d`）、米白字（`#f4ecdf`）、单一赤陶色强调（`#ec8a63`）；思源宋体 Black 对 JetBrains Mono，一个说话、一个标注。

## 工具链与流程

构思 → 配乐合成（numpy）→ 单文件 HTML 合成（HyperFrames + GSAP + Canvas 2D）→ 静帧审片 → `hyperframes check` → 逐帧渲染 → 压缩编码。

- **画面**：`source/index.html`。一条暂停的 GSAP 时间线驱动一切；粒子位置是时间 `t` 的纯函数（mulberry32 种子随机），因此任意帧可独立重算，渲染完全确定。变形途中叠三次子帧采样做运动模糊，再叠一层模糊做辉光。
- **字形粒子**：把真实字体画到离屏画布上采样像素，所以粒子拼出的字就是思源宋体本身。
- **配乐**：`source/tools/make_music.py`，纯 numpy 加法合成（底鼓、镲、拍手、贝斯、Pad、琶音、钟音、FFT 卷积混响），120 BPM，镜头切点全部落在小节线上；打字声与画面逐字对齐。
- **字体**：`source/tools/build_fonts.py` 只嵌入用到的 30 个 Noto Serif SC 子集（约 1 MB）。

重新渲染：

```bash
cd source
python3 tools/make_music.py /tmp/music.wav && ffmpeg -i /tmp/music.wav -b:a 192k assets/music.mp3
npx hyperframes check
npx hyperframes render --quality delivery --output out.mp4
```

## 主要收获/问题

- "一把粒子一镜到底"给了八个镜头一条贯穿的线索，比八个各自为政的场景更像一部片子。
- 粒子噪点对 H.264 很不友好：原始渲染 47 MB，入库版本用 CRF 21 重编码到 24 MB。
- HyperFrames 的结构类 lint 警告（建议拆成子合成）有意保留：全片共用同一个粒子引擎和画布，单文件更合理。`check` 的运行时、布局、动效、对比度、成片观感、音频各项均为 0 错误 0 警告。

## 版权与素材授权

无任何第三方影像或音频素材。配乐为本项目代码合成的原创内容。字体：Noto Serif SC（SIL OFL 1.1，经 Fontsource 分发）、JetBrains Mono（SIL OFL 1.1）。动画库 GSAP 按其标准许可使用。
