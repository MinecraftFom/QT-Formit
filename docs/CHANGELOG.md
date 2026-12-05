# 更新日志（Changelog）

格式参考 [Keep a Changelog](https://keepachangelog.com/zh-CN/1.1.0/)，版本号遵循语义化版本。

## [Unreleased] - app-core-flow 分支，2026-12-05

接手开发后的第一批改动，尚未合并回 `master`。

### Added

- PAT 登录：`AuthWithToken()`，粘贴 Personal Access Token 即可软件内登录
- 仓库列表：`GetAccessibleRepos()`，一次列出拥有的与有权限访问的仓库
- owner 感知的协作者 API：`AddCollaboratorOn()` / `GetCollaboratorsOn()`，别人的仓库也能管理
- Qt 界面：`LoginWindow`（token / 浏览器 OAuth）与 `MainWindow`（仓库列表、邀请协作者、列出协作者）
- 登录态本地持久化：会话存于 `$HOME/.formit`（目录 0700），下次启动自动恢复并验证；主窗口新增 Logout 按钮清除本地会话
- `--smoke` 无头自检参数，CI 用 `QT_QPA_PLATFORM=offscreen` 运行
- 云端工作流：APK 构建（arm64）、代码审核（cppcheck + 编译警告报告）、文档审核（markdownlint）、发行版发布（`v*` 标签自动发 Release）
- 文档：README、交接文档、更新日志、安全说明

### Changed

- `CMakeLists.txt` 在 Android 平台改用 `qt_add_executable`（APK 打包前提）
- `GitRepoProperty` 新增 `OwnerName` 字段（列表 API 填充，本地构造默认 NULL）

### Fixed

- `CreateGitRepo`：HTTP 方法从 GET 改为 POST；`private` 从 JSON 字符串改为真布尔
- `ExchangeToken`：access_token 缺失与 `GetUserProperty` 返回 NULL 时不再崩溃，显式报错
- `SerializeGitUserAuth`：mail 与 name 字段此前误存 display_name，已修正
- `ExtendCollaborator`：realloc 丢失列表头导致的内存损坏；首元素用未初始化 Size 索引的问题
- 存储层读路径：`STOP_READING` 对借用的 JSON 子对象二次释放；`GetDataString` 返回悬空字符串。现在只释放根对象，字符串读返回调用方持有的堆拷贝（`DeserializeGitUserAuth` 相应适配）
- `includes/storage/git.h`：声明补上 `extern "C"`，修复 C++ 侧链接失败

### Security

- 确认仓库与全部提交历史不含真实凭据与个人隐私信息
- `includes/git/secret.h` 保持占位状态，真实 OAuth App 凭据永不入库
- 删除调试日志中打印 access token 的两处输出，改为只记录字节数

## [原始仓库] - 2026-11-21

- 原作者 MinecraftFom 的初始代码：GitHub API 封装（登录 / 建仓库 / 协作者）、Stager 框架骨架、存储与日志模块、Qt 自绘界面头文件
