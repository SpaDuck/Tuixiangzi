# Editor Clipboard Helper 使用说明

在 **Editor Utility Widget** 中调用引擎的「复制选中 Actor」和「从剪贴板粘贴 Actor」，用于推箱子铺设工具等编辑器工具。

---

## 一、为什么用插件 + 蓝图库这种方式

1. **引擎 API 未对蓝图开放**  
   `CopySelectedActorsToClipboard` 和 `PasteSelectedActorsFromClipboard` 是 C++ 编辑器 API（在 `UEditorEngine` / `UUnrealEdEngine` 中），引擎没有提供 Blueprint 节点，所以不能直接在 Utility Widget 里用。

2. **用 C++ 做一层薄封装最合适**  
   - 在**编辑器专用插件**里写一个 **Blueprint Function Library**，用 C++ 调用上述两个引擎函数。  
   - 在 **Editor Utility Widget** 里只做 UI 和流程，通过蓝图节点调用这两个库函数。  
   - 这样：引擎升级时只需改插件里的 C++，Widget 蓝图不用动；逻辑清晰，也符合 UE 的「编辑器功能用编辑器模块」的做法。

3. **不污染主工程**  
   插件是独立模块，只在编辑器中加载，不会打进游戏包，主工程可以继续是纯蓝图项目（只要勾选插件即可）。

---

## 二、插件内容与编译

- 插件路径：**`Plugins/EditorClipboardHelper`**
- 提供的蓝图节点（在 **Editor | Clipboard** 分类下）：
  - **Copy Selected Actors To Clipboard**：把当前关卡里选中的 Actor 复制/剪切到编辑器剪贴板。  
    对应：`UEditorEngine::CopySelectedActorsToClipboard`。
  - **Paste Actors From Clipboard**：从剪贴板粘贴 Actor 到当前关卡。  
    对应：`UUnrealEdEngine::PasteSelectedActorsFromClipboard`。

**编译：**

1. 在编辑器中 **Edit → Plugins**，找到 **Editor Clipboard Helper**，勾选启用，重启。  
2. 若插件是首次加入，需要生成/编译 C++：**Tools → Refresh Visual Studio Project** 或 **Generate Visual Studio project files**，然后用 Visual Studio 打开 .sln，编译 **Development Editor**。  
3. 若编译报错找不到 `EPasteTo` 或 `PasteSelectedActorsFromClipboard`：  
   不同引擎版本里，这些可能在不同头文件。打开 **EditorClipboardHelperBPLibrary.cpp**，按你当前引擎的源码调整 `#include`（例如把 `LevelEditorViewport.h` 换成实际声明了 `EPasteTo` 的头文件），并确认调用的是 `GEditor` 还是 `GUnrealEd` 的哪个函数，再重新编译。

---

## 三、在 Editor Utility Widget 里怎么用

### 1. 复制（Copy）

- 在关卡中**先选中**要复制的 Actor。
- 在 Widget 的按钮（或其它事件）里：
  - **World Context**：传 **Get Editor World**（若你的 Utility Widget 有「Editor World」上下文），或从 **Editor Utility Subsystem** 等拿到当前编辑的 World 再传进去。
  - 调用 **Copy Selected Actors To Clipboard**：
    - **World Context Object**：上一步的 World（或能解析出 Editor World 的 Object）。
    - **b Should Cut**：`false` = 复制，`true` = 剪切（复制后删除选中）。
    - **b Is Move**：一般用 `false`；若你在做「先剪切再粘贴」的移动，可设为 `true`。
    - **b Warn About References**：是否在引用可能断裂时弹窗，一般 `true`。

### 2. 粘贴（Paste）

- 在「粘贴」按钮事件里调用 **Paste Actors From Clipboard**：
  - **World Context Object**：同上，当前编辑的 World。
  - **Trans Description**：给这次粘贴起的名字（会用在撤销/重做里），例如 **From String** `"Paste"` 或留空。
  - **Paste To**：  
    - **0** = 粘贴到世界默认位置（与编辑器菜单 Paste 行为一致）。  
    - **1** = 粘贴到「这里」（例如当前视口/光标相关位置，具体以引擎 EPasteTo 为准）。

### 3. 示例流程（复制 → 粘贴）

1. 用户选中若干 Actor，点你的「复制」按钮 → 调用 **Copy Selected Actors To Clipboard**（b Should Cut = false）。  
2. 用户点「粘贴」按钮 → 调用 **Paste Actors From Clipboard**（Paste To = 0 或 1）。  
3. 若要做「剪切」：复制时 b Should Cut = true，再粘贴即可。

---

## 四、为什么这样设计是合理的

| 点 | 说明 |
|----|------|
| **最小暴露** | 只暴露你需要的两个操作，参数在蓝图中可调，和引擎菜单的 Copy/Paste 行为一致。 |
| **Editor-only** | 插件是 Editor 模块，不会打进 Shipping 包，也不影响纯蓝图项目结构。 |
| **可维护** | 引擎 API 若在 5.5.4 后续版本中改名或改签名，只需改插件 C++ 和（若需要）一处 include，Widget 蓝图可保持不变。 |
| **符合 UE 习惯** | 编辑器功能放在编辑器模块、用 Blueprint Function Library 暴露给蓝图，是 UE 推荐做法。 |

按上述步骤启用插件、编译通过后，即可在 Utility Widget 中通过这两个节点完成「复制选中 Actor 到剪贴板」和「从剪贴板粘贴 Actor」的 JSON 铺设工具或其它编辑器流程。
