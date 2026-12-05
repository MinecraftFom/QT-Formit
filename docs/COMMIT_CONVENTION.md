# 提交信息规范（Conventional Commits）

面向 FOrMit 的所有新提交。机器校验由 `commitlint.config.js` + `.github/workflows/commit-check.yml` 执行，规则与本文一一对应。

## 适用范围：只管新提交

规范自 2026-12-05 起生效，**只约束生效之后产生的新提交**。仓库里已存在的散文式提交（如 `Clear all safely-fixable -Wall -Wextra warnings; add triage report`）**保留原样、不回改、不 rebase、不追责**——已推送的历史绝不能重写，CI 也永远不会因历史提交挂掉（证据见文末「存量验证记录」）。

## 格式总览

```text
<type>(<scope>): <subject>

<body>

<footer>
```

- `scope` 可省略：`fix: handle null token in GetUserProperty`
- header 整体 ≤100 字符（commitlint 强制），其中 subject ≤72 字符
- 一个逻辑改动一个 commit

## type 清单

| type | 用途 |
| --- | --- |
| `feat` | 新功能（如 PAT 登录、仓库列表） |
| `fix` | 修 bug |
| `docs` | 只改文档（`*.md`、`analysis/` 报告） |
| `chore` | 杂务：不改 src 也不改 CI 的维护性改动 |
| `ci` | `.github/` 下的工作流与脚本 |
| `refactor` | 重构：不改行为 |
| `test` | 补测试（当前仓库尚无测试目录，预留） |
| `build` | 构建系统：CMake、依赖、打包链路 |

此外也接受 Conventional Commits 标准的 `perf`（性能优化）、`revert`（回滚）、`style`（纯格式），commitlint 同样放行；日常以上表 8 个为主。

## scope 建议清单

scope 对应仓库模块（小写）：

| scope | 模块 | 位置 |
| --- | --- | --- |
| `git` | GitHub API：登录 / 仓库 / 协作者 | `src/git/` |
| `gui` | Qt 界面 | `src/gui/` |
| `api` | 网络与 socket 层 | `src/api/` |
| `storage` | fd 键值存储 + 应用数据 | `src/api/storage.c`、`appdata.c` |
| `serialize` | JSON 序列化 | `src/serialize/` |
| `boot` | 分阶段启动向导 | `src/boot/` |
| `logging` | 日志 | `src/logging/` |
| `ci` | GitHub Actions 工作流 | `.github/` |
| `docs` | 文档 | `*.md`、`analysis/` |

scope 清单是**建议而非硬约束**：commitlint 只给警告不报错；新增模块时把新 scope 同时加进 `commitlint.config.js` 的 `scope-enum` 和本表。

## subject 书写规则

- 用**英文**、**祈使句**：`add` / `fix`，不写 `added` / `fixes` / `adding`
- 结尾**不加句号**
- ≤72 字符
- 不用 `WIP`、`fix bug`、`update` 这类无信息量的词；说清「改了什么」
- 大小写不强制（`fix: handle null token` 与 `fix: Handle null token` 都能过），但禁止全大写和 PascalCase

## body 与 breaking change

- subject 后空一行再写 body；body 每行 ≤100 字符（建议 72）
- body 写 **why + what**：动机、副作用、取舍，不复述 diff
- 引用 issue 用 footer：`Closes #123`
- 破坏性变更两种写法（任选其一，机器均识别）：
  - type 后加 `!`：`feat(gui)!: replace Formit::Gui self-drawn components`
  - footer 里写 `BREAKING CHANGE: 说明影响与迁移方法`

## 中英文约定

- **commit 信息用英文**（机器校验不拦中文，但请自觉遵守，方便未来协作者）
- **文档用中文**（仓库面向当前维护者）
- **代码注释用英文**（跟原作者风格保持一致）

## merge 与 revert

- PR 合并产生的 `Merge pull request #...` 提交不做检查（commitlint 自动忽略）
- 手工回滚建议写成 `revert: <被回滚的原 header>`，不要用 git 默认的 `Revert "..."`

## 自动检查

`.github/workflows/commit-check.yml` 在 push 与 PR 时运行，**只校验本次事件新增的提交**：

| 事件 | 校验范围 |
| --- | --- |
| push（常规） | `github.event.before..github.sha`，即本次推送新增的提交 |
| push（新分支 / force push，before 全零或非祖先） | 兜底：webhook `commits` 列表，再兜底只查推送的 tip |
| PR synchronize | 本次推送到 PR head 新增的提交 |
| PR opened / reopened、workflow_dispatch | 不校验（push 已查过每个推送的提交；整段 PR 列表会把存量提交挂掉） |

merge commit 一律跳过。本地自检：

```bash
# 单条消息
echo "feat(gui): add repo pagination" | npx -y @commitlint/cli --config commitlint.config.js

# 一段区间（如最近 10 条）
npm install --no-save --no-audit --no-fund --no-package-lock \
  @commitlint/cli @commitlint/config-conventional
npx --no-install commitlint --config commitlint.config.js --from HEAD~10 --to HEAD
```

（本地跑完记得 `rm -rf node_modules package-lock.json`，`.gitignore` 未收录 node_modules。）

## 存量验证记录（2026-12-05）

对当时的最近 10 条历史提交逐条运行 `commitlint --config commitlint.config.js`（`git log -1 --format=%B <sha> | npx -y -p @commitlint/cli -p @commitlint/config-conventional commitlint --config commitlint.config.js`）：

| 提交 | 结果 | 命中的规则 |
| --- | --- | --- |
| `be5de94` fix(ci): put the preinstalled sdkmanager on PATH in the APK job | ✅ 过 | — |
| `ed7853c` build(ci): cross-compile native deps for the Android APK job | ✅ 过 | — |
| `a9ba7b9` Mark tag releases as pre-release (0.0.1-beta) | ❌ 不过 | type-empty、subject-empty |
| `0bed950` Fix ordered-list numbering in the handover doc | ❌ 不过 | type-empty、subject-empty |
| `4fd1392` Clear all safely-fixable -Wall -Wextra warnings; add triage report | ❌ 不过 | type-empty、subject-empty |
| `4bfffb0` Add Chinese docs: README, handover, changelog, security policy | ❌ 不过 | type-empty、subject-empty |
| `c813aa4` Add local session persistence, logout, and storage read-path fixes | ❌ 不过 | type-empty、subject-empty |
| `8ed5e71` Add APK build, code review, docs review and release workflows | ❌ 不过 | type-empty、subject-empty |
| `07430a8` Add Qt app: in-app GitHub login and repo/collaborator management | ❌ 不过 | type-empty、subject-empty |
| `ead2cf5` Fix GitHub API bugs and add token login + repo listing | ❌ 不过 | type-empty、subject-empty |

最近 10 条中 2 过 8 不过（更早的 `4835e45`、`a6be1c5`、`fb20a91` 同样不过）。这正是「存量不追责」的依据：这些提交保留原样，规范与 CI 只看新提交；`be5de94` / `ed7853c` 说明新格式写起来毫无负担。
