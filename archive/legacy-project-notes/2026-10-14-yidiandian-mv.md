# 《一点点（为什么晚上总是有星星）》水彩动画 MV

**制作日期**：2026-10-14  
**原曲演唱**：董唧唧、芊芊龍  
**类型**：音乐视频（AI 辅助动画制作）  
**视频状态**：成片已生成并校验，**尚未上传到此 GitHub 仓库**。

## 成片档案

- **文件名**：`yidiandian-mv.mp4`
- **计划存储位置**：[`../../videos/yidiandian-mv.mp4`](../../videos/)（待上传）
- **视频大小**：31,097,756 bytes（约 31.1 MB）
- **时长**：177.902 秒（约 2 分 58 秒）
- **画面**：1280×720，24 fps，H.264
- **音频**：AAC，双声道，48 kHz；原歌曲从用户提供的 FLAC 转码保留全曲
- **SHA-256**：`c872caf2ca13d59827d2ac0f61d836726df0ed0bc18ff3ad01ac31b5dce8b011`

另有手机播放版本 `yidiandian-mobile.mp4`（12,054,199 bytes）和源项目压缩包 `yidiandian-mv-source.zip`（21,666,849 bytes）；这两个文件**目前也未上传**到仓库。

## 视觉与故事

手绘水彩背景、柔和纸张纹理、带墨线轮廓的方块角色。橙色角色戴米白/藏蓝色反戴帽，蓝绿色角色戴浅色小花；海边、星空、汽水和小礼物构成重复的情感意象。

主线：**海边初识 → 屋顶星空 → 冰可乐 → 滑板街头 → 粉色落日 → 星海小船 → 手作星星 → 海边重逢。**

分镜详见 [storyboard.md](storyboard.md)。制作思路和参数见 [prompts.md](prompts.md) 与 [metadata.yaml](metadata.yaml)。

## 实现流程

1. 从提供的 FLAC/LRC 音频和歌词构建完整的时间轴。
2. 用 Canvas2D 动画生成角色、镜头、道具与动态字幕。
3. 预渲染水彩背景，并按时间确定性渲染帧序列。
4. 使用 Node.js/Chromium 与 FFmpeg 输出 24 fps 视频，合成保留全曲的 AAC 音轨。

工程基于 painted-animation / ClaudeAnimationBase 的角色动画系统，并结合 p5.brush 水彩背景技术。字幕为行级时间同步及近似渐进高亮，**不是逐字强制对齐**。

## 参考与许可

- [opus-video-skills](https://github.com/tuzhechen2005/opus-video-skills)
- [ClaudeAnimationBase](https://github.com/JohnHeibel/ClaudeAnimationBase)
- 动画模板相关代码 MIT 许可（详见原始源包）。
- 使用 Google Fonts 的马善政字体，原始源包附 OFL 声明。
- **歌曲与歌词不属于动画代码许可证授权范围**；本仓库仅作为私有归档，不代表取得对音乐的公开传播或商业授权。
