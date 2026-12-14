# R10 后期源码选段

四个 C++17 模块来自影片后期。每个模块独立编译。完整场景、摄影机缓存、纹理图集与第三方资产未随代码分发。

| 模块 | 作用 |
| --- | --- |
| [race10.cpp](race10.cpp) | 用投影几何和车辆表面信息处理车身高光 |
| [facade.cpp](facade.cpp) | 按距离、墙面朝向和纹理层级采样立面 |
| [lock.cpp](lock.cpp) | 用七帧相机投影稳定楼宇窗光，并排除被遮挡区域 |
| [release.cpp](release.cpp) | 按片中时段调整色彩、高光和边缘亮度 |

## 试用调色模块

在本目录使用 Linux、g++、FFmpeg 和 Python 3。演示读取片尾剧照，调用影片第 1800 帧的调色参数，输出到当前目录。剧照已经调过色，再次处理只用于观察算法。

```sh
g++ -std=c++17 -O2 -fPIC -shared release.cpp -o release.so
python3 demo.py
```

前三个模块依赖原工程的几何数据。可单独检查语法。

```sh
g++ -std=c++17 -fsyntax-only race10.cpp facade.cpp lock.cpp
```
