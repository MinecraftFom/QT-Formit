# 安全与隐私约定

## 铁律

1. **任何真实凭据不入库**：GitHub token、OAuth App Client Secret、密码、SSH 私钥，一律不进 git（包括提交历史、issue、PR 描述）
2. **个人隐私信息不入库**：手机号、邮箱（GitHub 官方 noreply 邮箱的提交署名除外）、设备信息、真实姓名
3. 怀疑泄露立即作废凭据（GitHub → Settings → Developer settings → 撤销 token），而不是删除文件——git 历史里删文件不等于删除

## 现状

- `../includes/git/_secret.h` 是**占位文件**，只有 `PLACEHOLDER_...` 字符串。真实 OAuth App 凭据由开发者本地持有
- 本地开发需要真实凭据时：把内容写进 `includes/git/secret.local.h` 并在本地 include，该文件已被 `.gitignore` 排除
- 应用内的登录态会持久化到**用户本地** `$HOME/.formit`（目录权限 0700），方便下次启动自动恢复；该文件属于用户本地数据，**不入库**。Logout 按钮可随时清除

## Token 权限建议

- 日常开发测试：classic token 勾 `repo` 即可（建仓库、邀请协作者、列仓库）
- 需要删除仓库：另勾 `delete_repo`（谨慎，建议用完撤销）
- fine-grained token：只勾需要的仓库与权限，有效期设短

## 发现漏洞

通过 GitHub issue 或私下联系维护者报告，不要在公开 issue 里贴 token 或复现凭据。
