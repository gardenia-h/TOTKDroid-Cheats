# TOTKDroid 内置实时金手指版 · 编译与使用指南

本仓库在官方 `mamcjr/TOTKDroid`（v0.5.5-beta）的基础上，新增了**内置实时金手指引擎（Atmosphère 格式虚拟机 + ARM64 代码段热补丁）**与 **游戏内「金手指（Cheats）」菜单页**。

## 一、 核心特性
1. **游戏运行时一键开关、实时生效、关闭自动还原**：
   - 无需修改原版 `exefs/main`，游戏运行中按出暂停菜单 → 切换到 **「金手指（Cheats）」** → 开启立即生效，关闭自动按逆序还原原版指令。
2. **自定义文件位置导入（直接支持 `.txt` 或 `.zip`）**：
   - 菜单内点击 **「导入金手指 (.txt / .zip)」**，直接选择手机任意目录里的 `1.4.3金手指.zip` 或 `277178B7DBA1B6D4.txt`，无需手动解压、无需手动访问 `Android/data`。
3. **自动索引多目录**：
   - 也会自动扫描以下路径的 `277178b7dba1b6d4.txt`（不区分大小写）：
     - `<应用数据目录>/cheats/`
     - `/sdcard/TOTKDroid/cheats/`
     - `/sdcard/Download/cheats/`
     - `/sdcard/Download/`
     - `/sdcard/Download/0100F2C0115B6000/cheats/`
4. **全面兼容动/静态金手指 + 171 钩子冲突保护**：
   - 支持纯静态代码/数据段改写（无限生命、无限体力、无限耐久、地图全显等），也支持**按住月跳、按住滑翔加速、时间倒转/快进、任务计时器 +60 秒**等动态指针与按键触发条目。
   - 自动拦截与 TOTKDroid 原生 171 个钩子地址冲突的写入，防止误改崩溃。

---

## 二、 使用 GitHub Actions 云端免费编译 APK
本电脑无需安装 Android Studio / NDK，直接用 GitHub 云端自动打包即可：

1. 在 GitHub 上新建一个仓库（例如 `TOTKDroid-Cheats`）。
2. 将本目录 `d:\AGY\PROJECT1\TOTKDroid-Cheats` 推送到你的 GitHub 仓库：
   ```bash
   cd d:\AGY\PROJECT1\TOTKDroid-Cheats
   git remote set-url origin https://github.com/<你的用户名>/TOTKDroid-Cheats.git
   git push -u origin main
   ```
3. 打开 GitHub 仓库页面的 **Actions** 标签页 → 选择 **Build TOTKDroid Cheats APK**（首次推送会自动触发；也可点右上角 **Run workflow** 手动触发）。
4. 等待编译完成（首次约 15~25 分钟，之后有缓存约 3~5 分钟），在页面底部的 **Artifacts** 下载 **`TOTKDroid-Cheats-APK`**，解压出 `app-release.apk` 安装到手机即可。

---

## 三、 手机端导入金手指步骤
1. 打开安装好的 TOTKDroid，点右上角设置（或进入游戏后按出暂停菜单）。
2. 切换到 **「金手指（Cheats）」** 标签页。
3. 点击 **「导入金手指 (.txt / .zip)」**，直接选中你的 `1.4.3金手指.zip`（或解压后的 `277178B7DBA1B6D4.txt`）。
4. 导入后列表会自动刷新，直接勾选开关即可实时生效！
