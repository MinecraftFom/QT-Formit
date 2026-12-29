# FOrMit

> Don't sway alone in your notebook to figure out your plans

FOrMit 是一个用 C / C++（Qt6）写的 GitHub 项目管理助手：在软件内登录 GitHub（token 或浏览器 OAuth），列出你**拥有的以及有权限访问的**仓库，然后建仓库、邀请协作者、查看协作者权限。目标是把「开一个合作项目」变成填几张表单的事。

作者：[MinecraftFom (Fom477)](https://github.com/MinecraftFom)，2026-11 创建。现由作者与成员 [@zzy89216-gif](https://github.com/zzy89216-gif) **共同维护、协作开发**。

## 功能

### 已实现

- **软件内登录 GitHub**
  - Token 登录：粘贴 Personal Access Token，应用调用 `/user` 与 `/user/emails` 校验并取回用户信息
  - 浏览器 OAuth 登录：本地 `127.0.0.1:8080` 回调接码（需要编译进真实 OAuth App 凭据）
- **仓库列表**：读取 `GET /user/repos`，一次列出拥有的和作为协作者参与的仓库（前 100 个，按更新时间排序）
- **建仓库**：名称 + 描述 + 公开/私有
- **协作者管理**：邀请协作者（pull / triage / push / maintain / admin），列出选中仓库的协作者及其权限位；对**别人拥有的仓库**同样可用（owner 感知）
- **登录态持久化**：会话保存在本地 `$HOME/.formit`（目录权限 0700），下次启动自动恢复并重新验证；Logout 按钮一键清除
- 登录窗口与主窗口均为 Qt Widgets，网络请求全部在后台线程执行

### 规划中

- 浏览器 OAuth 的真实凭据接入
- 仓库的更多操作（改名、改描述、可见性、删除）
- 项目模板（`templates/`）与头像（`avatars/`）支持
- Stager 启动向导（首次使用的分步流程）

## 构建

依赖：CMake ≥ 3.28.3、支持 C23 的 C 编译器、C++20 编译器、Qt 6（Core / Gui / Widgets）、libcurl、json-c。

### Linux

```bash
sudo apt install build-essential cmake ninja-build \
     libcurl4-openssl-dev libjson-c-dev qt6-base-dev
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/FOrMit
```

### Android（APK）

改动涉及代码（`src/`、`includes/`、`cmake/`、`CMakeLists.txt`）后，GitHub Actions 的 **APK Build** 工作流会产出 5 个安装包：1 个**全架构通用版**（arm64-v8a / armeabi-v7a / x86_64 / x86 全打包）+ 4 个**按架构拆分版**，在 Actions 运行页面的 Artifacts 里下载 `FOrMit-android-apks`，传到手机上直接安装（需允许安装未知来源应用）。打包链路：Qt 6.4.2（四架构）+ NDK r25 + 现场交叉编译的 json-c / OpenSSL / curl 静态库 + Gradle。

> 注：多架构 APK 流水线已合并至 `master` 并在持续验证中（APK Build 可能仍有反复），进度与计划见 [issue #1](https://github.com/MinecraftFom/QT-Formit/issues/1)。

### 已知限制

- Android 端 HTTPS：交叉编译的 curl 在 Android 上没有系统 CA 证书可用，若登录请求报 TLS 错误，需要在应用侧为 curl 设置 `CURLOPT_CAINFO` 指向随包分发的证书文件（规划中的修复项）
- APK 目前是 debug 签名（Qt 模板默认），正式签名在后续版本处理
- 浏览器 OAuth 登录在 Android 上不可用（无 `xdg-open`），请用 token 登录

### 无头冒烟测试

```bash
QT_QPA_PLATFORM=offscreen ./build/FOrMit --smoke
```

## 云端工作流

| 工作流 | 触发 | 作用 |
| --- | --- | --- |
| CI | push / PR | Ubuntu 24.04 上 GCC + Clang Release 编译、冒烟测试、上传二进制 |
| APK Build | 代码 push / 手动 | 交叉编译依赖后产出 1 个通用 + 4 个分架构安卓安装包 |
| Code Review | 代码 push / PR | cppcheck 静态检查 + `-Wall -Wextra` 警告报告（不拦截） |
| Docs Review | markdown 变更 | markdownlint 检查文档规范 |
| Commit Check | push / PR | commitlint 校验本次新增的提交信息是否符合 Conventional Commits（不追历史） |
| Release | 推送 `v*` 标签 | 构建 Linux 压缩包 + 通用/分架构 APK，发布 GitHub 预发行版 |

## 隐私与安全

- 仓库内**不包含任何真实凭据**：`includes/git/_secret.h` 只有占位字符串，真实 OAuth App 凭据永远不入库
- Token 登录方式的凭据仅保存在内存里，**不写磁盘、不入库**
- 开发者本地如需真实凭据，放进 `includes/git/secret.local.h`（已被 `.gitignore` 排除）
- 详见 [docs/SECURITY.md](docs/SECURITY.md)

## 目录结构

```text
includes/          C 头文件（git API、存储、日志、舞台等）
src/git/           GitHub API 封装（登录、仓库、协作者）
src/gui/           Qt Widgets 界面（登录窗口、主窗口）
src/api/           网络与底层存储
src/boot/          Stager 启动向导框架（未完成）
src/serialize/     登录态 JSON 序列化
src/main.cpp       程序入口
.github/workflows/ 云端工作流
docs/              交接文档、更新日志、安全说明
```

## 许可证

暂未定。


## Contributors

<a href="https://github.com/MinecraftFom/QT-Formit/graphs/contributors">
  <img src="https://contrib.rocks/image?repo=MinecraftFom/QT-Formit" alt="Contributors" />
</a>

## Star History

<a href="https://www.star-history.com/?repos=MinecraftFom%2FQT-Formit&type=timeline&logscale=&releases=&legend=bottom-right">
 <picture>
   <source media="(prefers-color-scheme: dark)" srcset="https://api.star-history.com/chart?repos=MinecraftFom/QT-Formit&type=timeline&theme=dark&logscale&legend=bottom-right" />
   <source media="(prefers-color-scheme: light)" srcset="https://api.star-history.com/chart?repos=MinecraftFom/QT-Formit&type=timeline&logscale&legend=bottom-right" />
   <img alt="Star History Chart" src="https://api.star-history.com/chart?repos=MinecraftFom/QT-Formit&type=timeline&logscale&legend=bottom-right" />
 </picture>
</a>
