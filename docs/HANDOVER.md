# 交接文档（Handover）

面向 FOrMit 的共同维护者（原作者 [MinecraftFom](https://github.com/MinecraftFom) 与成员 [@zzy89216-gif](https://github.com/zzy89216-gif) 协作开发）。读完这份文档，你应该能顺畅接上当前的开发节奏。

## 1. 项目背景

- 仓库：`MinecraftFom/QT-Formit`，CMake 工程名 `FOrMit`
- 原作者：MinecraftFom（自称 Fom477），仓库创建于 2026-11-21
- 仓库描述：*Don't sway alone in your notebook to figure out your plans*
- 定位：C 后端 + Qt6 界面的 GitHub 项目管理助手（登录、建仓库、协作者管理）
- 原始仓库只有一个 commit（`fb20a91`），共同维护阶段的改动经 `app-core-flow` 分支完成，2026-12-06 合并回 `master`（分支已删除，后续直接在 `master` 开发）

## 2. 当前状态（截至 2026-12-06）

- `master`：共同维护阶段的全部改动已合并（2026-12-06，CI / Code Review / Docs Review / Commit Check 全绿）；`app-core-flow` 分支已删除，后续直接在 `master` 开发
- 已落地：6 个 bug 修复、token 登录、仓库列表、协作者管理（owner 感知）、Qt 登录/主窗口、登录态持久化、提交规范工具链、六条工作流、中文文档
- 云端：CI / Code Review / Docs Review / Commit Check 全绿；**APK Build 仍在打通中**（已能实际产出 universal 与 arm64-v8a 两个 APK，残余问题与计划见 [#1](https://github.com/MinecraftFom/QT-Formit/issues/1)）；`v0.0.1-beta` 待 APK 全绿后发布

## 3. 架构说明

### 模块划分

| 模块 | 位置 | 说明 |
| --- | --- | --- |
| 登录 | `src/git/git_auth.c`、`src/git/git_socket.c` | 浏览器 OAuth（loopback 8080）+ PAT 登录（`AuthWithToken`） |
| 仓库 | `src/git/git_repo.c` | 建仓库（POST `/user/repos`）、列出可访问仓库（`GET /user/repos`） |
| 协作者 | `src/git/git_collaborator.c` | 邀请 / 列出协作者，owner 感知（`*On` 系列函数） |
| 网络 | `src/api/socket.c` | `PerformHttp` / `PerformCurl` / `StartBrowser`（fork + xdg-open） |
| 存储 | `src/api/storage.c`、`src/serialize/git.c`、`src/api/appdata.c` | 基于 fd 的 JSON 键值存储；登录态读写已接线（`$HOME/.formit`，目录 fd 由 `OpenAppDataDir` 提供） |
| 日志 | `src/logging/logging.c` | ANSI 彩色 Logger（未广泛使用） |
| 舞台 | `src/boot/stager.c` | 分阶段启动向导框架，`StageWork` / `StepWork` 是 TODO 空壳 |
| 界面 | `src/gui/` | 成员 @zzy89216-gif 新增的 Qt Widgets 界面（`Formit::QtUi` 命名空间） |

### 关键类型

- `GitUserAuth`（`includes/git.h`）：用户名 / 邮箱 / 显示名 / token，贯穿所有 API
- `GitRepoProperty`（`includes/git/repo.h`）：仓库名 / 描述 / 公开私有 / `OwnerName`（列表 API 填充）
- `GitCollaboratorList`（`includes/git/co.h`）：协作者数组 + 五个权限位
- `FormitData`（`includes/data.h`）：五个 fd（头像 / 配置 / 项目 / 存储 / 模板），设计意图尚未实现

### 界面层约定

- `src/gui/` 下的界面走标准 Qt Widgets，命名空间 `Formit::QtUi`，网络操作用 `std::thread` + `QMetaObject::invokeMethod` 回主线程
- 原作者的自绘界面方案（`includes/gui.h`，`Formit::Gui::GuiComponent`，onClick/OnDrag/OnDraw）**保留未动**，未来若采用自绘路线再迁移

## 4. 共同维护以来做的改动（成员 @zzy89216-gif）

### 修复的 bug

1. `CreateGitRepo` 用 GET 建仓库 → 改为 POST，`private` 从字符串改为真 JSON 布尔
2. `SerializeGitUserAuth` 的 mail / name 字段误存 display_name → 修正
3. `ExchangeToken` 在 `GetUserProperty` 返回 NULL 时直接解引用 → 加空指针检查；access_token 缺失也会显式报错
4. `ExtendCollaborator` realloc 丢失列表头导致内存损坏、首元素用未初始化 Size 索引 → 修正

### 新增功能

1. `AuthWithToken()`：PAT 登录入口
2. `GetAccessibleRepos()`：列出拥有 + 有权限访问的仓库（前 100 个，未做分页）
3. `AddCollaboratorOn()` / `GetCollaboratorsOn()`：owner 感知的协作者 API
4. Qt 界面：`LoginWindow`（token / 浏览器 OAuth）→ `MainWindow`（仓库列表 + 邀请 / 列出协作者）
5. 登录态持久化：`$HOME/.formit` 落盘 + 启动自动恢复 + Logout 清除；顺带修复存储层读路径的 double-free / 悬空返回（`GetDataString` 现在返回调用方持有的堆拷贝）
6. `--smoke` 无头自检参数（配合 CI 的 `QT_QPA_PLATFORM=offscreen`）
7. 五条新工作流：APK 构建、代码审核、文档审核、提交校验、发行版发布
8. 提交规范工具链：commitlint + `commit-check` 工作流（只校验新增提交）、`.editorconfig`、`.gitattributes`、[COMMIT_CONVENTION.md](COMMIT_CONVENTION.md)

### 云端工作流

见 README 的「云端工作流」表格。APK 链路：`qt_add_executable`（`CMakeLists.txt` 在 `ANDROID` 分支切换）+ Qt 6.4.2 四架构 + NDK r25 + 现场交叉编译的 json-c / OpenSSL / curl 静态库（`android-deps.sh`，按 ABI 隔离，经 `CMAKE_PROJECT_INCLUDE` hook 注入 `CMAKE_FIND_ROOT_PATH` 绕过 NDK 重根化）+ Gradle。多 ABI 机制：Qt 的子配置不继承自定义 `-D` 参数，per-ABI 依赖解析依赖 `FORMIT_DEPS` 环境变量（GITHUB_ENV 持久化），`QT_ANDROID_ABIS` 由 `FORMIT_QT_ABIS` 驱动。产物：1 个 universal + 4 个分架构 APK。

## 5. 已知问题与技术债

1. **OAuth App 凭据是占位符**：`../includes/git/_secret.h` 只有 `PLACEHOLDER_...`，浏览器登录按钮会失败。需要原作者提供真实凭据，或自己注册一个 GitHub OAuth App（回调地址 `http://127.0.0.1:8080`，scope 至少 `repo`），再替换本地文件（不要提交）
2. `GetAccessibleRepos` 只取前 100 个仓库，未做分页
3. `FormitData` 的五个 fd 仍未使用；登录态持久化走的是新增的 `$HOME/.formit` 目录（`OpenAppDataDir`），两者尚未统一
4. `StartBrowser` 在 Windows / macOS 分支是 TODO，Android 上无 `xdg-open`（浏览器登录在 APK 里不可用，token 登录可用）
5. 错误处理粗糙：大量 `printf` 调试输出、返回值语义不统一（有的返回 JSON 原文，有的返回结构体）
6. `Stager` 框架的 `StageWork` / `StepWork` 是空壳，`main` 未使用
7. 代码审核工作流只收集警告不拦截；`-Wall -Wextra` 下还剩 4 条警告，均为原作者刻意风格（trigraph 彩蛋、`volatile` 空声明、Stager TODO 空壳的未用参数），见 [analysis/warnings-triage.md](../analysis/warnings-triage.md)
8. 无单元测试
9. Android 端 HTTPS 缺 CA 证书：交叉编译的 curl 在 Android 上没有系统 CA 可用，应用侧需设 `CURLOPT_CAINFO`（随包分发证书），否则登录请求 TLS 会失败
10. APK 是 debug 签名（Qt 模板默认），正式签名待做
11. APK 多架构流水线当前阻塞在 curl 8.16 的 Libpsl 硬依赖（OpenSSL 交叉检测已通过），修复项与明日计划见 [#1](https://github.com/MinecraftFom/QT-Formit/issues/1)

## 6. 建议的下一步

1. 按 [#1](https://github.com/MinecraftFom/QT-Formit/issues/1) 收尾 APK 流水线（Libpsl / ext19 平台 / 执行位等已修，剩最后验证），全绿后打 `v0.0.1-beta` 标签发预发行版（Linux 包 + 通用/分架构 APK）
2. 处理 OAuth 凭据（找原作者或自建 App），把浏览器登录打通
3. Android TLS：随包分发 CA 证书并设 `CURLOPT_CAINFO`
4. 仓库列表分页 + 仓库操作扩展（改描述、可见性、删除，scope 已含 `delete_repo`）
5. 把 `printf` 调试输出收敛到 logging 模块
6. 首批单元测试建议从纯函数下手：`Decode`、`JsonStringDup`、serialize 往返

## 7. 协作约定

- 提交信息遵循 Conventional Commits：`<type>(<scope>): <subject>`。type 用 `feat` / `fix` / `docs` / `chore` / `ci` / `refactor` / `test` / `build`（另接受 `perf` / `revert` / `style`）；scope 是小写模块名（`git` / `gui` / `api` / `storage` / `serialize` / `boot` / `logging` / `ci` / `docs`），完整对照表与书写细则见 [COMMIT_CONVENTION.md](COMMIT_CONVENTION.md)
- subject 用英文祈使句、不加句号、≤72 字符；body 写动机与取舍；破坏性变更加 `!` 或写 `BREAKING CHANGE:` footer。commit 信息用英文，一个逻辑改动一个 commit
- 提交规范**只约束新提交**：已推送的存量散文式提交保留原样，不回改、不 rebase。CI 的 Commit Check 工作流只校验每次 push / PR 新增的提交（push 用 `before..after` 区间，新分支 / force push 走兜底逻辑），历史提交永远不会因此挂掉；本地可用 `npx -y @commitlint/cli --config commitlint.config.js` 自检
- 不在仓库里放任何真实凭据、隐私信息（见 [SECURITY.md](SECURITY.md)）
- 文档写中文（仓库面向当前维护者），代码注释跟原作者保持英文风格
- 改代码必须等 CI / APK 工作流绿了再合并；代码审核工作流不拦截，但报告需人工过一遍
