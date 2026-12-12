# 生成作品集预览

在安装了 Python 3 和 FFmpeg 的电脑上，从本目录执行以下命令。将路径替换为 33 秒高清成片的位置。

```sh
python3 preview.py "/path/to/The-Butterfly-Dream-Jason-Liu.mp4"
```

脚本从成片中提取片头、分镜和片尾，并覆盖 previews 下的三张 JPG 和 film 下的预览视频。使用 24 fps 的最终版可以保持选帧位置一致。
