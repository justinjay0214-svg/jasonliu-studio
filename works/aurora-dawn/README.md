# 《破晓》Aurora

Blender 山湖城堡动画短片：20 秒、1080×1920 竖屏、24fps、480 帧。
Cycles GPU (OptiX) 渲染，瑞云 Fox Renderfarm RTX 5090 云渲染完成。

## 成果

- **正片**：1080p MP4（77MB）+ ProRes 422 HQ 母版（439MB），大文件存于 Google Drive / 服务器文件站
- **白模转彩色版**：Reveal.mp4；33 秒制作展示版制作中
- **渲染记录**：见 [docs/render-log.md](docs/render-log.md)

## 制作流程

1. Blender 建模：城堡、山湖、植被、蝴蝶、鸟群、雾效
2. 白模（Clay）渲染展示建模细节
3. Cycles 彩色渲染：32 次自适应采样、OptiX 降噪
4. 云渲染：瑞云 GPU 3 区 RTX 5090
5. ffmpeg 合成：配乐、色彩管理（ACES → BT.709）
