# 推箱子关卡 JSON 存储与读取

用**编辑器内 Python 脚本**把当前关卡里的墙壁、地板、箱子、踏板、传送阵、门、玩家出生点导出成 **JSON 文件**，并支持从 JSON **读回并重新生成**关卡。

---

## 一、前置条件

### 1. 启用插件

1. 菜单 **Edit → Plugins**
2. 在搜索框输入 **Python**，勾选 **Python Editor Script Plugin**
3. 再搜 **Editor Scripting Utilities**，勾选 **Editor Scripting Utilities**
4. 点 **Restart** 重启编辑器

### 2. 蓝图路径要和脚本一致

脚本里默认认为你的推箱子蓝图在：

- `/Game/Sokoban/Blueprints/BP_Wall`
- `/Game/Sokoban/Blueprints/BP_Floor`
- `/Game/Sokoban/Blueprints/BP_Box`
- `/Game/Sokoban/Blueprints/BP_PressurePlate`
- `/Game/Sokoban/Blueprints/BP_Teleporter`
- `/Game/Sokoban/Blueprints/BP_Door`

如果你的蓝图在别的目录（例如只在 `Content/Sokoban` 下、没有 `Blueprints` 子文件夹），需要改脚本开头的 **SOKOBAN_BP_PATHS**，把路径改成你实际的资产路径（在 Content 里右键资源 → **Copy Reference** 可得到路径，去掉末尾的 `.BP_Wall` 等，只保留 `/Game/.../BP_Wall`）。

---

## 二、脚本在哪、怎么用

- 脚本位置：项目根目录下 **`Scripts/sokoban_level_io.py`**
- 在编辑器里**不点运行游戏**，只是编辑关卡时使用。

### 方式 1：菜单执行（推荐先试）

1. 菜单 **Tools → Execute Python Script...**（或 **File → Execute Python Script**，视引擎版本而定）
2. 选中 **`Scripts/sokoban_level_io.py`**
3. 在脚本**最下面**选一种方式后保存脚本再执行：
   - **导出当前关卡**：取消注释 `run_save()` 那一行，执行一次，再注释回去
   - **从 JSON 读回并生成关卡**：取消注释 `run_load()` 那一行，执行一次，再注释回去

### 方式 2：在编辑器工具里用按钮调用（可选）

在 **Editor Utility Widget**（例如你的铺设工具面板）里：

1. 加两个按钮：“**导出关卡到 JSON**”“**从 JSON 读取关卡**”
2. 按钮的 **On Clicked** 里：
   - 用 **Execute Console Command** 执行：  
     `py "Scripts/sokoban_level_io.py"`  
     并**不行**，因为 `py` 一般用来执行一段代码，不是直接跑我们这种“带 run_save/run_load”的脚本。
   - 更稳妥的方式：用 **Editor Utility Subsystem** 的 **Run Python Script**（若你的版本有该节点），脚本路径填 `Scripts/sokoban_level_io.py`，并在脚本里固定写死 `run_save()` 或 `run_load()`；  
   - 或者一个按钮对应一个**小脚本**：  
     - `Scripts/sokoban_save.py` 里只写 `import sokoban_level_io; sokoban_level_io.run_save()`  
     - `Scripts/sokoban_load.py` 里只写 `import sokoban_level_io; sokoban_level_io.run_load()`  
     然后 Tools → Execute Python Script 选对应脚本。若你的 Widget 能调起“执行指定 Python 脚本”的接口，就指向这两个小脚本。

没有现成“执行脚本”节点时，策划用 **Tools → Execute Python Script** 手动选脚本并执行即可。

---

## 三、导出（存储）到 JSON

- **作用**：把当前关卡里所有“推箱子用到的物体”和玩家出生点，按约定格式写入一个 JSON 文件。
- **默认路径**：`<项目目录>/Saved/SokobanLevels/Level.json`  
  （第一次导出时会自动创建 `Saved/SokobanLevels` 文件夹）

导出内容包含：

- 所有在脚本 **SOKOBAN_CLASS_NAMES** 里的 Actor（BP_Wall、BP_Floor、BP_Box、BP_PressurePlate、BP_Teleporter、BP_Door）
- 每个物体的：**类名**、**资产路径**、**位置 (X,Y,Z)**、**旋转 (Pitch,Yaw,Roll)**
- 传送阵会多一个 **linked_index**：表示和数组中第几个传送阵配对（双向）
- 若关卡里有 **PlayerStart**，会单独记在 **player_start** 里（location + rotation）

自定义路径示例（在脚本里或自己写一行调用）：

```python
import sokoban_level_io
sokoban_level_io.export_level_to_json("Saved/SokobanLevels/Level01.json", grid_size=100)
```

---

## 四、从 JSON 读取并生成关卡

- **作用**：读一个之前导出的 JSON，在当前关卡里**生成**所有墙壁、地板、箱子、踏板、传送阵、门，以及（若有）PlayerStart；并恢复传送阵的**双向链接**。
- **默认读取路径**：`<项目目录>/Saved/SokobanLevels/Level.json`
- **是否先清空**：脚本里 `load_level_from_json(..., clear_existing=True)` 会先**删除**当前关卡里所有“推箱子类”Actor 和 PlayerStart，再按 JSON 重新生成，避免重复。若你希望“在现有关卡上追加”，可把 `clear_existing` 设为 `False`（需自己注意不要重复摆太多）。

自定义路径示例：

```python
import sokoban_level_io
sokoban_level_io.load_level_from_json("Saved/SokobanLevels/Level01.json", clear_existing=True)
```

---

## 五、JSON 长什么样（格式说明）

方便你排查或手改 JSON、或自己写工具读写。

```json
{
  "version": 1,
  "grid_size": 100,
  "actors": [
    {
      "class": "BP_Wall",
      "path": "/Game/Sokoban/Blueprints/BP_Wall",
      "location": [0, 0, 0],
      "rotation": [0, 0, 0]
    },
    {
      "class": "BP_Teleporter",
      "path": "/Game/Sokoban/Blueprints/BP_Teleporter",
      "location": [100, 200, 0],
      "rotation": [0, 0, 0],
      "linked_index": 1
    }
  ],
  "player_start": {
    "location": [300, 300, 0],
    "rotation": [0, 0, 90]
  }
}
```

- **version**：格式版本，目前为 1。
- **grid_size**：格子大小（单位），仅做记录，读取时可按需用。
- **actors**：数组，每个元素是一颗“推箱子物体”；**linked_index** 只出现在传送阵上，表示和 **actors** 里第几个传送阵（从 0 开始）配对。
- **player_start**：可选；有则读取时会生成一个 PlayerStart 在该位置/旋转。

这样你就可以：  
- 用脚本**存储**当前铺设的关卡为 JSON；  
- 用脚本**读取** JSON 再生成关卡；  
- 把 JSON 交给版本管理、或给其他工具做编辑。

---

## 六、常见问题

1. **提示找不到 Python 或 Execute Python Script**  
   - 确认已启用 **Python Editor Script Plugin** 并重启编辑器。

2. **导出/导入后关卡是空的或缺东西**  
   - 确认场景里的物体正是 BP_Wall、BP_Floor、BP_Box 等（类名和脚本里 SOKOBAN_CLASS_NAMES 一致）。  
   - 若蓝图路径不同，修改脚本里 **SOKOBAN_BP_PATHS** 和过滤逻辑。

3. **传送阵读档后不联动**  
   - 脚本会按 **linked_index** 给 BP_Teleporter 的 **LinkedTeleporter** 赋值；确保 BP_Teleporter 蓝图中有一个可编辑的 **LinkedTeleporter**（Object Reference）变量，且名字一致。

4. **想存到 Content 或别的位置**  
   - 传完整路径给 `export_level_to_json("D:/Levels/MyLevel.json")` 或 `load_level_from_json(...)` 即可。注意：Content 目录有些环境下可能不适合直接写文件，用 **Saved/SokobanLevels** 或项目外目录更稳妥。

按上述步骤即可实现：**把当前铺设的关卡存成 JSON，并从 JSON 重新读取生成关卡**。
