# 《红与绿：一个中国股民的一生》手绘动画短片

- **作品类型**：动画短片（观点类 / 解说）
- **创作日期**：2026-10-14
- **状态**：已完成（v1.0）
- **作品简介**：用一个普通股民从青年到老年的经历，谈对 A 股的理解——它不只是买卖公司的地方，更是两亿多人对“改变命运”的集体想象；K 线画的从来不是公司，是人心。
- **最终视频**：原始高清母版 [`../../videos/a-gu-yi-sheng.mp4`](../../videos/a-gu-yi-sheng.mp4)（Git LFS 存储），[直接下载](https://github.com/justinjay0214-svg/ai-video-archive/raw/main/videos/a-gu-yi-sheng.mp4)
  - 计划同步发布到 GitHub Releases（tag `a-gu-yi-sheng-v1.0`，需仓库所有者在网页上创建）
  - 101,994,712 bytes，SHA-256 `3b549ee05cab2e713f678bd93a97c6b8403d93023059001ced538b32030806be`，未经二次压缩
- **封面**：`../../thumbnails/a-gu-yi-sheng.jpg`

## 成片档案

见 [metadata.yaml](metadata.yaml)（时长、分辨率、大小、SHA-256、响度、同步校验结果）。

## 创作目标与风格

- **立意**：不讲“怎么炒股”，而是讲“人在市场里如何被放大”。前半段是一个股民的典型轨迹（入场、新手运气、加杠杆、崩盘、套牢、等待、回本离场、再次入场），后半段是作者自己的思考：股市成为普通人为数不多“看起来还能翻身”的门，门窄人多；市场是一面放大镜；长期属于企业，短期属于情绪；最难的是看清自己。
- **风格**：暖色纸面手绘，铅笔排线与“抖动”墨线；中国股市“红涨绿跌”的颜色体系贯穿全片。
- **字体**：标题马善政（Ma Shan Zheng），字幕霞鹜文楷（LXGW WenKai），均为 OFL。

分镜与旁白全文见 [prompts.md](prompts.md)。

## 工具链与流程

文字脚本 → 神经网络中文配音（edge-tts，zh-CN-YunxiNeural，带逐词时间戳）→ `score.js` 按旁白与 84 BPM 节拍排出全片时间轴 → `song.js` 用代码合成配乐与音效并混入旁白 → `film.js` 用 Canvas2D 逐帧绘制 → 无头 Chromium 并行渲染 → FFmpeg 合成 H.264 + AAC。

- 工程基于 Claude Code 的 animation-studio 技能（引擎随工程拷贝在 `a-gu-yi-sheng/engine/`）。
- **画面与音乐全部由代码生成**，没有使用任何图片、视频或音乐素材。
- 一切同步点（盖章、涨停、崩盘、心跳等）都只在 `score.js` 定义一次，音画同时读取，用 `render.js verify` 实测校验。

### 复现

```bash
cd a-gu-yi-sheng
python3 tools/tts.py zh-CN-YunxiNeural +8%   # 旁白（需要网络；输出 assets/vo/）
python3 tools/subset.py                       # 字体子集化（需要 assets/fonts/src/ 原始字体）
node song.js                                  # out/music.wav
node engine/render.js video && node engine/render.js mux   # out/a-gu-yi-sheng.mp4
node engine/render.js verify                  # 音画同步校验
```

无头 Chrome 以 root 运行时需加 `--no-sandbox`（用 `CHROME_PATH` 指向一个带该参数的包装脚本）。原始字体（`assets/fonts/src/`，约 25 MB）不入库，可从 Google Fonts 与 LXGW WenKai v1.330 Release 重新下载；入库的是子集化后的字体。

## 主要收获/问题

- 中文旁白：系统里没有中文 TTS，改用 edge-tts；需在 Python 中把 certifi 指向代理 CA 才能联网。
- 霞鹜文楷 TTF 的 cmap 子表无法通过 Chrome 校验，已在 `tools/subset.py` 中自动重建。
- 音频只经过测量（分段 RMS、LUFS、频谱图、同步点校验），**没有人耳试听**，欢迎反馈。

## 版权与素材授权

- 配乐与音效：代码实时合成，无第三方音乐。
- 旁白：Microsoft Edge 在线 TTS（edge-tts）生成。如需公开商业发布，请自行确认该语音服务的使用条款。
- 字体：Ma Shan Zheng、LXGW WenKai，SIL Open Font License 1.1（许可证文件位于 `a-gu-yi-sheng/assets/fonts/`）。
- 数据：上证指数关键点位为公开历史数据，图中其余部分为示意。
- 免责声明：本片仅为个人观点表达，不构成任何投资建议。
