# Java Branch Build and Release Workflow

## 概述 (Overview)

此工作流为 `java` 分支自动构建 JAR 文件并发布 Release。
This workflow automatically builds a JAR file and publishes a release for the `java` branch.

## 触发条件 (Triggers)

- **自动触发**: 当代码推送到 `java` 分支时
- **手动触发**: 通过 GitHub Actions 界面的 "workflow_dispatch"
  
- **Automatic**: When code is pushed to the `java` branch
- **Manual**: Via "workflow_dispatch" in GitHub Actions interface

## 工作流程 (Workflow Steps)

1. **检出代码** - 获取仓库最新代码
2. **配置 JDK 17** - 设置 Java 开发环境
3. **创建输出目录** - 准备编译所需目录
4. **编译 Java 源码** - 使用 `javac` 编译所有 `.java` 文件
5. **创建 JAR 文件** - 打包编译后的类文件为 JAR
6. **生成发布标签** - 使用时间戳创建唯一标签 (格式: `java-v20240101-120000`)
7. **创建 Release** - 在 GitHub 上创建新的发布版本
8. **上传 JAR 文件** - 将 JAR 文件作为 Release 资产上传

## 输出文件 (Output)

- **JAR 文件名**: `SCE-Universe.jar`
- **入口类**: `cn.oraclestar.sce.App.App`
- **Release 标签格式**: `java-v{YYYYMMDD}-{HHMMSS}`

## 使用方法 (Usage)

### 自动发布 (Automatic Release)

只需将代码推送到 `java` 分支：
Simply push your code to the `java` branch:

```bash
git checkout java
git add .
git commit -m "你的提交信息 / Your commit message"
git push origin java
```

工作流将自动运行并创建新的 Release。
The workflow will automatically run and create a new release.

### 手动触发 (Manual Trigger)

1. 访问仓库的 Actions 标签页
2. 选择 "Java Build and Release" 工作流
3. 点击 "Run workflow" 按钮
4. 选择 `java` 分支并确认

1. Go to the repository's Actions tab
2. Select "Java Build and Release" workflow
3. Click "Run workflow" button
4. Select `java` branch and confirm

## 注意事项 (Notes)

- 确保 `java` 分支中有 `src` 目录及 Java 源码
- 主类必须是 `cn.oraclestar.sce.App.App`
- 每次推送都会创建新的 Release
- Release 标签使用时间戳保证唯一性

- Ensure `src` directory with Java source code exists in `java` branch
- Main class must be `cn.oraclestar.sce.App.App`
- Every push creates a new Release
- Release tags use timestamps to ensure uniqueness

## 要求 (Requirements)

- Java 源码位于: `src/cn/oraclestar/sce/`
- 编译使用 UTF-8 编码
- JDK 版本: 17

- Java source code location: `src/cn/oraclestar/sce/`
- Compilation uses UTF-8 encoding
- JDK version: 17
