# 旧 AI 视频仓迁移清单

来源：`justinjay0214-svg/ai-video-archive`。此页记录已核对的项目与分支，不等于旧仓已完成迁移；旧仓还保留。新作品继续以本仓 `works/` 为入口。

## 项目归档索引

| 项目 | 旧仓入口 | 后续归档 |
| --- | --- | --- |
| 红与绿：一个中国股民的一生 | [main](https://github.com/justinjay0214-svg/ai-video-archive/blob/472a5c8d85385f0a9cc96d2b0ae221c3a99a6f1f/projects/2026-10-14-a-share-life/README.md) | `works/2026-10-14-a-share-life/` |
| 第 8741 天（两个版本） | [main](https://github.com/justinjay0214-svg/ai-video-archive/blob/472a5c8d85385f0a9cc96d2b0ae221c3a99a6f1f/projects/2026-10-14-day-8741/README.md) | `works/2026-10-14-day-8741/` |
| 武家坡 2021 | [main](https://github.com/justinjay0214-svg/ai-video-archive/blob/472a5c8d85385f0a9cc96d2b0ae221c3a99a6f1f/projects/2026-10-14-wujiapo-2021-mv/README.md) | `works/2026-10-14-wujiapo-2021-mv/` |
| 一点点 | [main](https://github.com/justinjay0214-svg/ai-video-archive/blob/472a5c8d85385f0a9cc96d2b0ae221c3a99a6f1f/projects/2026-10-14-yidiandian-mv/README.md) | `works/2026-10-14-yidiandian-mv/` |
| 颠倒（v1 / v2） | [main](https://github.com/justinjay0214-svg/ai-video-archive/blob/472a5c8d85385f0a9cc96d2b0ae221c3a99a6f1f/projects/2026-10-15-diandao/README.md) | `works/2026-10-15-diandao/` |
| 新能源卡车装配动画 | [video/byd-truck-assembly](https://github.com/justinjay0214-svg/ai-video-archive/blob/05995c8f9f3ce209ae1c0583c12e7036dae33fdd/projects/2026-10-14-byd-truck-assembly/README.md) | `works/2026-10-14-byd-truck-assembly/` |
| Roadster C Ramp | [video/roadster-c-ramp](https://github.com/justinjay0214-svg/ai-video-archive/blob/f1b3fb1ab674a8cbc449ddd719c59bcb688becaa/projects/2026-10-20-roadster-c-ramp/README.md) | `works/2026-10-20-roadster-c-ramp/` |
| 去年夏天 | [claude/summer-song-mv-creation-227qpz](https://github.com/justinjay0214-svg/ai-video-archive/blob/20b28d3f5c8e0800fd5606e951b996cc2b0701be/projects/2026-10-15-qunian-xiatian/README.md) | `works/2026-10-15-qunian-xiatian/` |
| Claude 自我介绍 | [claude/30s-intro-video-j7i1up](https://github.com/justinjay0214-svg/ai-video-archive/blob/61893d9f4a6347b1ec195f4632ba171d02636241/projects/2026-11-10-claude-self-intro/README.md) | `works/2026-11-10-claude-self-intro/` |

《武家坡2021》《一点点》《颠倒》涉及已有歌曲或外部音乐；保留于私有仓，若未来再次公开，需先单独核对素材许可。第三方工具及许可证随原始历史保留，不当作个人作品发布。

## 已复制的项目制作说明

以下为 9 份旧仓制作 README 文本备份，保留原文。里面的相对链接仍指原工程位置，关联文件、模型、视频和 Git 历史尚未完整迁入。

- [2026-10-14-a-share-life](legacy-project-notes/2026-10-14-a-share-life.md)
- [2026-10-14-day-8741](legacy-project-notes/2026-10-14-day-8741.md)
- [2026-10-14-wujiapo-2021-mv](legacy-project-notes/2026-10-14-wujiapo-2021-mv.md)
- [2026-10-14-yidiandian-mv](legacy-project-notes/2026-10-14-yidiandian-mv.md)
- [2026-10-15-diandao](legacy-project-notes/2026-10-15-diandao.md)
- [2026-10-14-byd-truck-assembly](legacy-project-notes/2026-10-14-byd-truck-assembly.md)
- [2026-10-20-roadster-c-ramp](legacy-project-notes/2026-10-20-roadster-c-ramp.md)
- [2026-10-15-qunian-xiatian](legacy-project-notes/2026-10-15-qunian-xiatian.md)
- [2026-11-10-claude-self-intro](legacy-project-notes/2026-11-10-claude-self-intro.md)

## 保留清单

- 原默认分支上有 1483 个文件；包括作品、源工程、工具、缩略图和制作文档。
- 原仓有 12 个分支（下表）。建议把分支保存在 `legacy/ai-video/*` 命名空间，避免覆盖本仓现有分支。
- 原仓有 6 条 PR，其中 2 条开放。Git 分支不包含 GitHub PR 讨论；删除前应单独归档。
- 已核对 8 个不同 Git LFS 指针版本。当前清单列出的对象合计 2,245,559,191 字节（不是全部历史版本总量）。指针不是原片；必须在目标仓重新拉取并逐个核对 SHA-256。

| 分支 | 来源提交 |
| --- | --- |
| `archive/wujiapo-2021-mv` | `96cdbfc527678053ec13461e945a3c9e26247857` |
| `claude/add-video-skills` | `f9840a5a55d82e8c1f78f4ccb7c04196bd0c4489` |
| `claude/diandao-mv` | `a748cf67648e4255e86e1a1ea90a205dc4f46e12` |
| `claude/diandao-v2` | `08209c736304048484aad6fc4925898a5d437181` |
| `claude/render-frames-failfast` | `172887f7da5405d6695ac3bd14394796d72795a5` |
| `claude/summer-song-mv-creation-227qpz` | `20b28d3f5c8e0800fd5606e951b996cc2b0701be` |
| `claude/threejs-shaders-vfx` | `c5b6ea9e7a2499b72d4178fcbb899929122d9354` |
| `claude/30s-intro-video-j7i1up` | `61893d9f4a6347b1ec195f4632ba171d02636241` |
| `main` | `472a5c8d85385f0a9cc96d2b0ae221c3a99a6f1f` |
| `video/a-gu-yi-sheng` | `f665ad2870f2ffa3431f2edabb29f02352554fc6` |
| `video/byd-truck-assembly` | `05995c8f9f3ce209ae1c0583c12e7036dae33fdd` |
| `video/roadster-c-ramp` | `f1b3fb1ab674a8cbc449ddd719c59bcb688becaa` |

### 已核对的成片指针

| 文件 | 来源分支（示例） | 字节数 | SHA-256 |
| --- | --- | ---: | --- |
| `videos/a-gu-yi-sheng.mp4` | `video/roadster-c-ramp` | 101994712 | `3b549ee05cab2e713f678bd93a97c6b8403d93023059001ced538b32030806be` |
| `videos/day-8741-v2.mp4` | `video/roadster-c-ramp` | 245181157 | `a504928ab8790adbaded755964defd941cb4ffc79ad98d9dd7ceebfdda2b4ec5` |
| `videos/day-8741.mp4` | `video/roadster-c-ramp` | 134843329 | `a195413354ec97c7f5375bc8c1c65e08a2bdb84692bf44748a6e8fcd43ed455c` |
| `videos/diandao.mp4` | `video/roadster-c-ramp` | 24825452 | `d90787d0f43c5c450b2106ca0492ed77850ec16b3df49838694278e996d6a96b` |
| `videos/diandao-v2.mp4` | `video/roadster-c-ramp` | 24640396 | `cb0bb622e5fd963e5aec31d4e34713ffb39280e44e25083b4176df8fb4c98496` |
| `videos/claude-self-intro.mp4` | `claude/30s-intro-video-j7i1up` | 24212448 | `47e59af4d9777fe7d8f0792f81c1d2fd3b48a6c36551a40ac059a0c7658502c3` |
| `videos/byd-truck-assembly.mp4` | `video/byd-truck-assembly` | 1624329233 | `71cc5fba5aa27a51fa1f3e9509f042ef1db0ea4ec1ac183de12cda778d0763d1` |
| `videos/roadster-c-ramp.mp4` | `video/roadster-c-ramp` | 65532464 | `122790e147ed0b0275785cf25fa4d7508ac80799445c468b1afd0c8ad6847d07` |

### 旧 PR 索引

[6 条 PR 的文字快照](legacy-pull-requests.json)已备份在本仓，包括标题、状态、说明、分支和提交编号。查询时的评论和评审列表为空。原 GitHub PR 不会因备份被重新创建；快照里的外链及附件仅为引用，不代表文件已迁入。

- [#6 video: Claude 自我介绍 v1.0（30 秒粒子动态图形）](https://github.com/justinjay0214-svg/ai-video-archive/pull/6) · open
- [#5 video: 颠倒 · DIAN DAO v1 + v2（v2 定稿，Three.js 三维电影感）](https://github.com/justinjay0214-svg/ai-video-archive/pull/5) · closed
- [#4 feat(skills): 自写 threejs-shaders-vfx（着色器、后期特效、确定性视频渲染）](https://github.com/justinjay0214-svg/ai-video-archive/pull/4) · closed
- [#3 chore: 项目级视频/动画/特效/审美 skills（55 个，固定版本）](https://github.com/justinjay0214-svg/ai-video-archive/pull/3) · closed
- [#2 video: add BYD EV light-truck assembly 3D film project (source, docs)](https://github.com/justinjay0214-svg/ai-video-archive/pull/2) · open
- [#1 归档：武家坡2021 · 皮影 × 霓虹 歌词 MV](https://github.com/justinjay0214-svg/ai-video-archive/pull/1) · closed

## 验收后才能退役

保留本仓 `main`、已发布原件和《蝶梦之境》源工程分支。验证全部旧分支、LFS 实体和 PR 记录后，再处理旧仓；不要用镜像推送覆盖现有作品集。
